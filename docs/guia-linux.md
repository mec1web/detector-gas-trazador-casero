# Guía paso a paso en Linux

Así lo hice en mi computadora con Linux Mint (basado en Ubuntu), sin Arduino IDE y casi sin Windows. Cada paso dice
qué se hace y por qué.
Si prefieres Arduino IDE, también existe para Linux y los pasos son los de la [guía de Windows](guia-windows.md).

## 1. Hablar con la ESP32 y con la pantalla por USB

1. Conecta la ESP32 por el USB de la propia placa, con un cable **de datos** (muchos cables solo cargan), y **con
   las baterías desconectadas**.
2. Linux la muestra como `/dev/ttyUSB0` (chip CP2102; el controlador ya viene en Linux). Para que tu usuario la
   pueda usar:
   - para siempre (vale después de cerrar sesión y volver a entrar):

     ```bash
     sudo usermod -aG dialout $USER
     ```

   - solo hasta que quites el cable:

     ```bash
     sudo chmod a+rw /dev/ttyUSB0
     ```

3. La pantalla Nextion se conecta a la computadora con un adaptador USB a serie (CP2102), con los datos cruzados:
   **rojo → +5V, negro → GND, azul (TX de la pantalla) → RXD, amarillo (RX de la pantalla) → TXD**.
4. Cambia los cables con el adaptador desconectado del USB: si lo conectas en caliente, el adaptador se puede trabar
   («Input/output error»).
5. Prueba rápida del adaptador: un puente entre su TXD y su RXD; lo que envías tiene que volver.

## 2. Compilar y cargar el programa sin Arduino IDE

1. Instala `arduino-cli`, la versión de línea de comandos oficial de Arduino:
   <https://docs.arduino.cc/arduino-cli/installation/> (por ejemplo, el paquete
   <https://downloads.arduino.cc/arduino-cli/arduino-cli_latest_Linux_64bit.tar.gz>).
2. Agrega el soporte de la ESP32 (la dirección oficial de Espressif) e instálalo. Ocupa unos 9 GB:

   ```bash
   arduino-cli config init
   arduino-cli config add board_manager.additional_urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
   arduino-cli core update-index
   arduino-cli core install esp32:esp32
   ```

3. La librería de la pantalla, **ITEADLIB_Arduino_Nextion v0.7.0**: baja el ZIP y descomprímelo en la carpeta
   `libraries` de tu sketchbook (por defecto `~/Arduino/libraries`):

   ```bash
   mkdir -p ~/Arduino/libraries && cd ~/Arduino/libraries
   curl -LO https://github.com/itead/ITEADLIB_Arduino_Nextion/archive/refs/tags/v0.7.0.zip
   unzip v0.7.0.zip && rm v0.7.0.zip
   ```

   No hay que cambiar nada: su `NexConfig.h` ya usa `Serial2` para la pantalla.
4. Desde la carpeta de este repositorio, compila y carga:

   ```bash
   arduino-cli compile --fqbn esp32:esp32:esp32 codigo/detector
   arduino-cli upload -p /dev/ttyUSB0 --fqbn esp32:esp32:esp32 codigo/detector
   ```

   Si conectaste el sensor como en mi prototipo (pin 13, sin divisor), antes cambia en
   `codigo/detector/detector.ino` la línea `SENSOR_PIN = 34` por `SENSOR_PIN = 13`.
5. Para ver los números, el monitor serie **a 9600** (la librería de la pantalla deja el puerto a esa velocidad):

   ```bash
   arduino-cli monitor -p /dev/ttyUSB0 -c baudrate=9600
   ```

   Vas a ver líneas como `raw=… mv=… zero=… index=…`. Las líneas `recvRetCommandFinished err` son de la librería
   cuando la pantalla no le contesta: si aparecen sin parar, revisa los cables de la pantalla.

## 3. Diseñar la pantalla: el Nextion Editor solo existe para Windows

Para **cargar** los diseños de este repositorio no necesitas Windows (ver el paso 4). Solo lo necesitas si quieres
**cambiar** el diseño.

- Cuando lo investigué, en diciembre de 2026, no encontré reportes recientes de que el editor funcione en Wine (el
  programa que corre aplicaciones de Windows en Linux): hay reportes de que se cierra al arrancar.
- Lo que usé: una **máquina virtual** con QEMU/KVM y **Windows 11 Enterprise de evaluación** (90 días, gratis):
  <https://www.microsoft.com/es-mx/evalcenter/download-windows-11-enterprise>.
  - Windows 11 pide un chip TPM: se simula con `sudo apt install swtpm swtpm-tools`.
  - Pon el disco de la máquina virtual en un SSD interno: en un disco externo se vuelve lentísimo.
  - La evaluación se tiene que activar por internet una vez.
  - El Nextion Editor pide .NET 3.5 y Visual C++ 2015 (x86) de Microsoft.
- Nextion Editor: <https://nextion.tech/nextion-editor/> (yo usé la 1.68.2).
- Un detalle del editor: en el panel de imágenes (*Picture*), el ícono de las flechas en círculo **sustituye** una
  imagen; el de al lado **inserta** una nueva y cambia el número de todas las demás.

## 4. Cargar la pantalla por cable, desde Linux

El programa [`herramientas/nextion_enviar.py`](../herramientas/nextion_enviar.py) envía el `.tft` por el adaptador
USB a serie. Usa solo Python, sin nada que instalar. Antes de enviar le pregunta a la pantalla qué modelo es: si no
coincide, no envía nada. No muestra el número de serie de la pantalla.

1. Los 4 hilos de la pantalla en el adaptador CP2102, como en el paso 1. **Sin tarjeta microSD en la pantalla.**
2. Permiso para el puerto (`sudo chmod a+rw /dev/ttyUSB0`).
3. Comprueba que la pantalla contesta:

   ```bash
   python3 herramientas/nextion_enviar.py /dev/ttyUSB0 --verificar
   ```

   Tiene que decir el modelo, por ejemplo `NX4832K035_011R`.
4. Envía el diseño:

   ```bash
   python3 herramientas/nextion_enviar.py /dev/ttyUSB0 nextion/detector35_sin_logo.tft --modelo NX4832K035
   ```

   En mi pantalla tardó unos 100 segundos hasta el 100 %. Después se reinicia sola con el diseño nuevo.
5. Vuelve a conectar la pantalla a la ESP32 (azul a RX2, amarillo a TX2).
