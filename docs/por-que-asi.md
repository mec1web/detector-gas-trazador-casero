# Por qué se recomienda cada cosa

Las recomendaciones de este proyecto, con la fuente de cada una. Las fichas y documentos se leyeron en diciembre de
2026. Donde algo no se pudo confirmar, se dice.

## Lo que está confirmado

| # | Recomendación | Por qué | Fuente |
|---|---|---|---|
| 1 | **El MQ-8 a 5 V** | El calentador del sensor está hecho para 5,0 V ± 0,1 V. A 3,3 V recibe cerca del 44 % de la potencia (cálculo con la resistencia del calentador). Ninguna ficha dice cuánta sensibilidad se pierde: solo que está fuera de lo que pide el fabricante. | Ficha Winsen MQ-8 v1.4 («VH 5.0V±0.1V», «RH 29Ω±3Ω»); ficha Hanwei MQ-8 («VH 5V±0.1») |
| 2 | **Divisor en la salida AO** | Con el módulo a 5 V, la salida puede llegar casi a 5 V, y la ESP32 aguanta como máximo unos 3,6 V en sus pines (3,3 V + 0,3 V). | Ficha de la ESP32 de Espressif (v5.3, tablas 5-1 y 5-3); FAQ de Espressif (entrada del ADC de 0 a 3,3 V) |
| 3 | **100 kΩ + 150 kΩ + 100 nF** | 5 V × 150 ÷ 250 = 3,0 V como máximo. Valores altos para no cargar la resistencia de carga del módulo (en estos módulos suele ser de 1 kΩ); con 10 kΩ/15 kΩ la lectura podía bajar hasta un 29 %. El condensador de 100 nF quita ruido a la lectura. | Guía de diseño de hardware de Espressif («add a 0.1 μF filter capacitor… when using the ADC»); valores de la resistencia de carga de varios fabricantes de módulos |
| 4 | **Pin GPIO34** (no el GPIO13) | El 34 es del ADC1. El 13 es del ADC2, que deja de leer cuando el Wi-Fi (o ESP-NOW) está encendido. Mi prototipo funciona en el 13 porque el programa no usa el Wi-Fi. | Guía de diseño de hardware de Espressif («ADC1 is recommended over ADC2»); documentación de ESP-IDF; reportes en el repositorio de arduino-esp32 (#953, #1152) |
| 5 | Rango útil de la lectura | A la atenuación máxima, la ESP32 lee bien entre unos 0,15 V y 2,45–3,1 V; por debajo de ~0,15 V lee 0. Por eso en aire limpio el número es casi cero. | Ficha de la ESP32 (v5.3); documentación de arduino-esp32 |
| 6 | **Energía en estrella** desde la placa de baterías | Si la placa de baterías alimenta la ESP32 por el USB y la pantalla y la bomba salen del pin VIN (como en mi prototipo), toda la corriente pasa por un diodo pequeño de la placa (SS14, 1 A, cae hasta 0,5 V). El voltaje queda en unos 4,5 V, por debajo del mínimo de la pantalla (4,75 V) y del sensor (4,9 V). | Esquema de la DevKit V1 (rediseño de Amperka); ficha Vishay SS12–SS16; ficha Nextion NX4832K035 |
| 7 | **USB a la computadora solo para programar**, con las baterías desconectadas | Las placas «DevKit» de distintos fabricantes no son iguales: algunas tienen el diodo y otras no. | Esquema de Amperka; Espressif DevKitC («one and only one of the options») |
| 8 | Pantalla de 3,5" | 5 V, fuente de 500 mA o más; consume unos **145 mA** con el brillo al 100 %. Sus pines TX/RX son de 3,3 V: van directo a la ESP32. GND común. | Ficha Nextion NX4832K035 («Power supply recommend: 5V, 500mA», «TTL 3.3V») |
| 9 | **100 nF en la bomba y 10 µF en la entrada de 5 V** | El motor hace ruido eléctrico. El condensador va en sus bornes, con los cables cortos, trenzados y lejos del cable del sensor. | Pololu, «Dealing with motor noise»; Espressif («10 μF at the main power entrance») |
| 10 | **Sensor nuevo: 48 horas encendido** antes del primer uso | Lo pide el fabricante (más si estuvo meses guardado). En cada arranque, unos minutos antes del cero. | Winsen («Preheat time Over 48 hours»); Hanwei («Over 24 hour») |
| 11 | Límites del sensor | También reacciona al alcohol, al gas LP, al CO y al metano; cambia con la temperatura y la humedad. No lo pongas en el chorro de gas puro (necesita oxígeno). Nada de silicona en la caja. Protégelo del agua y de la condensación. | Hanwei (curvas; oxígeno mínimo); Winsen (silicona y agua) |
| 12 | **El gas trazador 95/5 no es inflamable** | La mezcla de 95 % nitrógeno y 5 % hidrógeno queda por debajo del límite de inflamabilidad. | ISO 10156:2017 (tabla 2); hoja de seguridad de Linde de la mezcla H2 5 % / N2 95 % (rev. 29/08/2022: «This product is not flammable») |
| 13 | **Nunca con gas de cocina ni gases inflamables** | El motor de la bomba tiene escobillas y hace chispas; el aparato no está hecho para atmósferas explosivas. | Directiva 2014/34/UE (equipos para atmósferas explosivas), art. 2 y anexo II 1.3.1 |
| 14 | **No probar con gas de encendedor** | Es inflamable junto a un motor que hace chispas, y el fabricante dice que daña el sensor. | Winsen («If lighter gas sprays the sensor, it will cause extremely damage»); ISO 10156 (límite del butano) |

## Trampas

- La pata DO del módulo puede dar 5 V: **no la conectes a la ESP32**.
- Si cambias el divisor, el índice sigue funcionando (es relativo al cero), pero la escala `FULL_SCALE_RAW` hay que
  ajustarla de nuevo con gas.
- En un aparato para fugas de agua, la condensación dentro de la cámara del sensor baja la lectura.
- Con el soporte de la ESP32 3.x o más nuevo, `Serial2` abre por defecto en los pines 4 y 25, no en el 16 y el 17.
  La librería de la pantalla no dice los pines, así que el programa los abre a mano (lo vi en `HardwareSerial.h` del
  soporte 4.0.0).
- El monitor serie va a 9600: la librería de la pantalla vuelve a abrir `Serial` a esa velocidad.

## Lo que no se pudo confirmar

- El sentido del diodo de la DevKit V1 se vio solo en el rediseño de Amperka, no en un esquema original del
  fabricante de la placa.
- El circuito interno de la pata DO del módulo.
- Cuánta sensibilidad pierde el MQ-8 a 3,3 V: ninguna ficha lo dice.
- La forma recomendada (sensor a 5 V con el divisor en el pin 34 y la energía en estrella) todavía no la monté en mi
  detector: mi prototipo está como en los dibujos «Así lo hice yo».
