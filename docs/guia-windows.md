# Guía paso a paso en Windows

Cómo cargar el programa en la ESP32 con Arduino IDE y el diseño en la pantalla Nextion con el Nextion Editor.
Todos los programas son gratis. Los enlaces son los de las páginas oficiales (revisados en diciembre de 2026).

Los nombres de los menús van como aparecen en Arduino IDE en español; si lo tienes en inglés, van entre paréntesis.

## 1. Instalar Arduino IDE

1. Entra a la página oficial: <https://www.arduino.cc/en/software>.
2. Baja **Arduino IDE** para Windows e instálalo como cualquier programa.

## 2. Agregar el soporte de la ESP32

1. Abre las preferencias: el primer menú de arriba y luego **Preferencias…** (*File › Preferences…*).
2. En **URLs adicionales de gestor de placas** (*Additional boards manager URLs*) pega esta dirección:

   ```
   https://espressif.github.io/arduino-esp32/package_esp32_index.json
   ```

   Es la dirección oficial de Espressif, el fabricante de la ESP32
   ([su guía](https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html)).
3. Acepta y abre **Herramientas › Placa › Gestor de placas** (*Tools › Board › Boards Manager*).
4. Busca `esp32` e instala **esp32** de **Espressif Systems**. Tarda un rato: es grande.

## 3. Agregar la librería de la pantalla

El programa usa la librería **ITEADLIB_Arduino_Nextion, versión 0.7.0**, de ITEAD (el fabricante de las pantallas
Nextion). Esa versión es la que funciona con este proyecto.

1. Baja el ZIP de la versión 0.7.0 desde el GitHub de ITEAD:
   <https://github.com/itead/ITEADLIB_Arduino_Nextion/archive/refs/tags/v0.7.0.zip>
2. **No lo descomprimas.** En Arduino IDE: **Sketch › Incluir biblioteca › Añadir biblioteca .ZIP...**
   (*Sketch › Include Library › Add .ZIP Library...*) y eliges el archivo que bajaste.

No hay que cambiar nada dentro de la librería: su archivo `NexConfig.h` ya usa `Serial2`, que es el puerto de la
pantalla en la ESP32.

## 4. Cargar el programa en la ESP32

1. Abre `codigo/detector/detector.ino` (del ZIP de este repositorio, descomprimido).
2. Elige la placa: **Herramientas › Placa › esp32 › ESP32 Dev Module**.
3. Conecta la ESP32 a la computadora con un cable USB **de datos**, **con las baterías desconectadas**. Muchos
   cables solo cargan y no pasan datos: si la computadora no reconoce la placa, prueba otro cable.
4. Si con un buen cable sigue sin aparecer, falta el controlador del chip USB de tu placa:
   - chip **CP2102** (el de mi placa): controlador **CP210x** de Silicon Labs,
     <https://www.silabs.com/software-and-tools/usb-to-uart-bridge-vcp-drivers> (pestaña de descargas, el de
     Windows);
   - chip **CH340**: controlador de WCH, el fabricante del chip,
     <https://www.wch-ic.com/downloads/CH341SER_EXE.html>.

   El chip viene escrito en la placa, cerca del conector USB.
5. Elige el puerto: **Herramientas › Puerto** (*Tools › Port*) y el **COM** que aparece al conectar la placa.
6. Dale a **Cargar** (la flecha →, *Upload*). Cuando abajo dice **Carga completada.** (*Done uploading.*), la
   placa ya tiene el programa.

**Si conectaste el sensor como en mi prototipo** (pin 13, sin divisor), antes de cargar cambia en el programa
`SENSOR_PIN = 34` por `SENSOR_PIN = 13`.

**Para ver los números en la computadora:** **Herramientas › Monitor Serie** (*Serial Monitor*) a **9600** baudios.
Vas a ver líneas como `raw=… mv=… zero=… index=…`. A otra velocidad no se ve nada.

Si te sale un error rojo, cópialo entero y pégaselo a tu asistente de inteligencia artificial. Casi siempre es una
librería que falta o una placa mal elegida.

## 5. Cargar la pantalla

Necesitas el **Nextion Editor** (gratis, solo para Windows): <https://nextion.tech/nextion-editor/>. Yo usé la
versión 1.68.2.

### Por cable (lo que me funcionó)

1. Desconecta de la ESP32 los 4 hilos de la pantalla y conéctalos al adaptador USB a serie (CP2102):
   **rojo a +5V, negro a GND, azul a RXD, amarillo a TXD**. Los datos se cruzan.
2. Quita la tarjeta microSD de la pantalla, si tiene: con tarjeta, al encender intenta actualizarse desde ella.
3. Conecta el adaptador a la computadora. Si Windows no lo reconoce, instala el controlador CP210x (paso 4 de la
   sección anterior).
4. En el Nextion Editor abre `nextion/detector35_sin_logo.HMI`, compílalo (**Compile**) y usa **Upload**: eliges el
   puerto **COM** del adaptador y empiezas el envío. Espera a que la barra llegue al 100 %.
5. Vuelve a conectar la pantalla a la ESP32 (azul a RX2, amarillo a TX2).

### Por tarjeta microSD

1. Una tarjeta de **32 GB o menos**, formateada en **FAT32**.
2. Copia **solo** `nextion/detector35_sin_logo.tft`, sin ningún otro archivo.
3. Con la pantalla apagada, mete la tarjeta y enciéndela. Espera a que termine, apágala, saca la tarjeta y vuelve a
   encenderla.

A mí la tarjeta no me funcionó (la pantalla se quedó en «SD Card Update»); por cable entró a la primera.

**El modelo cuenta:** estos diseños son para la **NX4832K035** (3,5", Enhanced). En otro modelo no entran.
