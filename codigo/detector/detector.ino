/*
  Detector casero de gas trazador (hidrógeno) — versión 3 (diciembre de 2026)
  Basado en mi programa «gas y press v2.0» (17/01/2023), que está en codigo/original-2023/.

  Proyecto casero, para aprender y divertirse. No es un equipo profesional ni un detector de seguridad.
  Lee el aviso: DISCLAIMER.md.

  Probado en mi detector con el sensor en el GPIO 13 (así está mi prototipo).
  Esta copia usa el GPIO 34, la forma recomendada: si conectas el sensor como yo, cambia SENSOR_PIN a 13.

  Hardware:
    - ESP32 DevKit V1 (30 pines)
    - Módulo MQ-8 (hidrógeno): salida analógica AO -> GPIO 34 (ADC1), con el divisor 100k/150k + 100 nF
      (el módulo va a 5 V). En mi prototipo usé el GPIO 13, sin divisor (módulo a 3,3 V).
      La pata DO no se conecta.
    - Pantalla Nextion NX4832K035 (3,5"): RX de la pantalla -> GPIO 17 (TX2), TX de la pantalla -> GPIO 16 (RX2)
      (la librería ITEADLIB_Arduino_Nextion v0.7.0 usa Serial2 a 9600, ver su NexConfig.h)
    - Bomba de aire de 5 V que aspira por la sonda y lleva el aire al sensor (no la controla el programa)
    - Dos baterías 18650 en una placa con protección y salida de 5 V
    - Opcional: zumbador pasivo: el + al GPIO 25, con una resistencia de 100 Ω en el medio; el - a GND
    - Botón BOOT de la placa (GPIO 0) para volver a poner el cero en aire limpio

  Qué cambia respecto a la v2.0:
    1. Precalentamiento: el MQ-8 necesita calentarse; la pantalla lo dice y cuenta los segundos.
    2. Cero automático: al terminar el precalentamiento mide el aire limpio y lo toma como cero.
       Con el botón BOOT se puede rehacer el cero en cualquier momento.
    3. Promedio de 16 lecturas: el número tiembla menos.
    4. Sube rápido cuando aparece el gas y baja un poco más despacio al alejarse
       (en la v2.0 el número seguía la señal tal cual, con todo su ruido).
    5. Sonido: pitidos que se aceleran y suben de tono cuando la lectura sube, como un contador Geiger.
    6. Lectura más frecuente: 10 veces por segundo en vez de una (la pantalla se refresca 5 veces).
    7. Con el núcleo ESP32 3.x o más nuevo, Serial2 ya no usa los pines 16/17 por defecto:
       el programa los abre a mano.

  Monitor serie: 9600 baudios (la librería de la pantalla lo deja a esa velocidad).

  Lo que la lectura NO es: no son ppm calibradas. Es un índice de 0 a 999 relativo al aire limpio.
  FULL_SCALE_RAW ajusta la escala: más grande = sube menos; más pequeño = sube más.
*/

#include "Nextion.h"

// ---- Pins ----
const int SENSOR_PIN = 34;   // MQ-8 analog output, ADC1 (GPIO13 is ADC2 and stops reading if WiFi/ESP-NOW is on)
const int BUZZER_PIN = 25;   // passive buzzer
const int ZERO_BUTTON_PIN = 0;  // BOOT button on the DevKit
const int NEXTION_RX_PIN = 16;  // ESP32 RX2 <- screen TX (blue)
const int NEXTION_TX_PIN = 17;  // ESP32 TX2 -> screen RX (yellow)

// ---- Nextion components (same ids as v2.0, so the existing screen file still works) ----
NexText gasText = NexText(0, 1, "t1");
NexProgressBar gasBar = NexProgressBar(0, 2, "j0");

// ---- Settings ----
const unsigned long WARMUP_SECONDS = 60;     // MQ sensors need warm-up; raise it if the zero drifts
const unsigned long SAMPLE_INTERVAL_MS = 100;
const unsigned long SCREEN_INTERVAL_MS = 200;
const int SAMPLES_PER_READING = 16;          // average to reduce ADC noise
const float SMOOTHING_UP = 0.6;              // 0..1, higher = follows faster when the reading rises
const float SMOOTHING_DOWN = 0.4;            // 0..1, higher = falls faster when moving away from the leak
const int FULL_SCALE_RAW = 2500;             // raw ADC counts above zero shown as 999 (adjust with gas)
const int BEEP_THRESHOLD = 20;               // index below this stays silent

// ---- State ----
float zeroRaw = 0;
float smoothed = 0;
unsigned long lastSample = 0;
unsigned long lastScreen = 0;
unsigned long lastBeep = 0;

int readRawAverage() {
  long sum = 0;
  for (int i = 0; i < SAMPLES_PER_READING; i++) {
    sum += analogRead(SENSOR_PIN);
  }
  return sum / SAMPLES_PER_READING;
}

void showText(const char *text) {
  gasText.setText(text);
}

void setZero() {
  showText("CERO...");
  float sum = 0;
  for (int i = 0; i < 20; i++) {
    sum += readRawAverage();
    delay(50);
  }
  zeroRaw = sum / 20;
  smoothed = 0;
  tone(BUZZER_PIN, 2000, 80);
}

void warmUp() {
  char buffer[12];
  for (unsigned long s = WARMUP_SECONDS; s > 0; s--) {
    snprintf(buffer, sizeof(buffer), "CAL %lu", s);
    showText(buffer);
    gasBar.setValue(0);
    delay(1000);
  }
}

// Index 0..999 relative to the clean-air zero
int toIndex(float raw) {
  float above = raw - zeroRaw;
  if (above < 0) above = 0;
  int index = (int)(above * 999.0 / FULL_SCALE_RAW);
  return index > 999 ? 999 : index;
}

// Geiger-like sound: more gas = faster and higher beeps
void updateBeep(int index, unsigned long now) {
  if (index < BEEP_THRESHOLD) return;
  unsigned long gap = map(index, BEEP_THRESHOLD, 999, 800, 60);
  if (now - lastBeep >= gap) {
    int pitch = map(index, BEEP_THRESHOLD, 999, 900, 3500);
    tone(BUZZER_PIN, pitch, 25);
    lastBeep = now;
  }
}

void setup() {
  Serial.begin(115200);
  nexInit();  // starts Serial2 for the Nextion and reopens Serial at 9600
  // Since ESP32 core 3.x, Serial2 defaults to GPIO 4/25, not 16/17: reopen it on the wired pins
  Serial2.begin(9600, SERIAL_8N1, NEXTION_RX_PIN, NEXTION_TX_PIN);
  sendCommand("");
  sendCommand("bkcmd=1");
  recvRetCommandFinished();
  sendCommand("page 0");
  recvRetCommandFinished();
  pinMode(ZERO_BUTTON_PIN, INPUT_PULLUP);
  analogReadResolution(12);
  warmUp();
  setZero();
}

void loop() {
  unsigned long now = millis();

  if (digitalRead(ZERO_BUTTON_PIN) == LOW) {
    setZero();
    while (digitalRead(ZERO_BUTTON_PIN) == LOW) delay(10);
  }

  if (now - lastSample >= SAMPLE_INTERVAL_MS) {
    lastSample = now;
    float raw = readRawAverage();
    float target = raw - zeroRaw;
    if (target < 0) target = 0;
    float factor = target > smoothed ? SMOOTHING_UP : SMOOTHING_DOWN;
    smoothed += factor * (target - smoothed);
    Serial.printf("raw=%.0f mv=%d zero=%.0f index=%d\n", raw, analogReadMilliVolts(SENSOR_PIN), zeroRaw, toIndex(zeroRaw + smoothed));
  }

  int index = toIndex(zeroRaw + smoothed);
  updateBeep(index, now);

  if (now - lastScreen >= SCREEN_INTERVAL_MS) {
    lastScreen = now;
    char buffer[8];
    snprintf(buffer, sizeof(buffer), "%d", index);
    showText(buffer);
    gasBar.setValue(index / 10);  // progress bar is 0..100
  }
}
