# Lista de materiales

Son las piezas que te recomiendo (en mi prototipo, la batería es una placa de una sola pila; para el tuyo, mejor la
doble). Búscalas en la tienda de electrónica que prefieras: lo importante es el modelo, no la
tienda. Antes de comprar, lee en cada pieza lo que dice «Revisa antes de comprar».

## Resumen

| # | Pieza | Modelo | Cantidad |
|---|---|---|---|
| 1 | Placa de desarrollo | ESP32 DevKit V1, 30 pines | 1 |
| 2 | Sensor de hidrógeno | Módulo MQ-8 (4 pines) | 1 |
| 3 | Pantalla táctil | Nextion NX4832K035 (3,5", Enhanced) | 1 |
| 4 | Caja de la pantalla | Caja acrílica para Nextion de 3,5" | 1 |
| 5 | Adaptador USB a serie | CP2102, 6 pines | 1 |
| 6 | Tarjeta microSD *(opcional)* | 32 GB o menos | 1 |
| 7 | Bomba de aire | Mini bomba de 5 V, motor 370 | 1 |
| 8 | Manguera y sonda | Manguera de PVC o PU (no de silicona) + tubo de PVC de 20 mm + una botella de plástico | según tu sonda |
| 9 | Resistencias y condensadores *(para la versión recomendada, sensor a 5 V)* | 100 kΩ y 150 kΩ, 1/4 W + 100 nF cerámicos y 10 µF electrolítico | 1 de cada + 2–3 + 1 |
| 10 | Batería | Placa doble 18650 con protección (V8, USB-C) + 2 baterías 18650 iguales | 1 + 2 |
| 11 | Interruptor | De balancín, 2 pines, 1 A o más, en la pared de la caja | 1 (+1 si quieres apagar la bomba aparte) |
| 12 | Caja del aparato | Caja de plástico para proyectos | 1 |
| 13 | Cables | Dupont + cable de 22 AWG rojo y negro | 1 juego |
| 14 | Zumbador *(opcional)* | Zumbador pasivo + resistencia de 100 Ω | 1 + 1 |
| 15 | Ventilador *(opcional)* | 25 × 25 mm, 5 V, sin escobillas, 2 cables | 1 |
| 16 | Herramientas | Ver la lista al final | — |

## 1. ESP32 DevKit V1 (30 pines)

- **Modelo:** ESP32 DevKit V1 (DOIT), módulo ESP32-WROOM-32, **30 pines**, con chip USB **CP2102**.
- **Cantidad:** 1.
- **Para qué sirve:** es el cerebro: lee el sensor, calcula el índice y lo manda a la pantalla.
- **Revisa antes de comprar:**
  - que sea la versión de **30 pines** (hay de 38: los pines están en otro orden y el diagrama no coincide);
  - que sea la **placa** y no una «placa de expansión» o «base» para el ESP32: en las tiendas salen mezcladas;
  - qué chip USB trae (CP2102 o CH340): las dos sirven, pero el controlador que instalas en la PC es distinto;
  - qué conector USB tiene (micro-USB o USB-C), para tener el cable de datos correcto.

## 2. Módulo sensor de hidrógeno MQ-8

- **Modelo:** módulo **MQ-8** (hidrógeno, H2) en placa con 4 pines: VCC, GND, DO y **AO**.
- **Cantidad:** 1.
- **Para qué sirve:** detecta el hidrógeno de la mezcla de gas trazador 95/5; su salida analógica (AO) va al ESP32.
- **Revisa antes de comprar:**
  - que diga **MQ-8**, no MQ-2 ni otro: muchos anuncios venden la serie MQ completa y eliges el modelo en una
    lista;
  - que el módulo tenga el pin **AO** (salida analógica): el programa usa ese. El DO no se conecta al ESP32;
  - al recibirlo, que el sensor tenga impreso «MQ-8».
- **Antes del primer uso:** si el sensor es nuevo, déjalo **48 h encendido**. El fabricante pide ese
  precalentamiento; después, en cada arranque bastan unos minutos antes de poner el cero.

## 3. Pantalla Nextion de 3,5" (NX4832K035)

- **Modelo:** **NX4832K035**, serie **Enhanced**, 3,5", 480 × 320, táctil resistiva (la mía es la
  NX4832K035_011R).
- **Cantidad:** 1. Trae el cable de 4 hilos.
- **Para qué sirve:** muestra el índice de gas en grande y la barra.
- **Revisa antes de comprar:**
  - que el modelo sea exactamente **NX4832K035**. La letra cuenta: **K** = Enhanced. Una T (Basic), una F
    (Discovery) o una P (Intelligent) son otras pantallas, y el archivo de pantalla de este proyecto no se
    carga en ellas;
  - que sea de **3,5"** (480 × 320), no de 2,8" ni de 4,3".

## 4. Caja acrílica para la pantalla

- **Modelo:** caja (marco) acrílica transparente para Nextion de **3,5"**. La mía es de DIYmall.
- **Cantidad:** 1.
- **Para qué sirve:** sujeta y protege la pantalla en la tapa de la caja.
- **Revisa antes de comprar:** muchas dicen «versión básica» (para la NX4832T035). Confirma con el vendedor que
  sirve para la **Enhanced NX4832K035**.

## 5. Adaptador USB a serie CP2102

- **Modelo:** adaptador USB a TTL con chip **CP2102** y 6 pines: DTR, RXD, TXD, +5V, GND, 3V3.
- **Cantidad:** 1.
- **Para qué sirve:** cargar el archivo de la pantalla desde la PC. Conexiones: rojo a +5V, negro a GND, azul a
  RXD y amarillo a TXD.
- **Revisa antes de comprar:** que tenga el pin **+5V** (la pantalla se alimenta de ahí mientras la programas).

## 6. Tarjeta microSD *(opcional)*

- **Modelo:** microSD de **32 GB o menos**, formateada en FAT32.
- **Cantidad:** 1.
- **Para qué sirve:** otra forma de cargar el archivo de la pantalla, sin PC conectada.
- **Revisa antes de comprar:** de marca conocida, en una tienda de confianza. Ojo: en mi pantalla la carga por
  microSD no funcionó y por el adaptador CP2102 sí. Por eso el adaptador va en la lista principal y la tarjeta
  es opcional.

## 7. Mini bomba de aire de 5 V

- **Modelo:** mini bomba de aire de diafragma, **motor 370**, de **5 V** (muchas dicen 3–6 V).
- **Cantidad:** 1.
- **Para qué sirve:** aspira el aire por la sonda y lo lleva a la cámara del sensor.
- **Revisa antes de comprar:**
  - que funcione a **5 V**: las de 12 V no sirven con esta batería;
  - que tenga **boquilla de aspiración** (entrada), además de la de salida: la bomba tiene que **aspirar** por la
    sonda. Busca «vacuum» o «de vacío» en el anuncio;
  - el consumo: las fichas de estas bombas dan hasta unos 500 mA a 5 V. La batería de la lista los aguanta.
- **En la mía,** la entrada está al costado y la salida, al frente: de la salida, un tramo corto de manguera va a la
  cámara del sensor. Así está en los dibujos [09](esquemas/09-montaje-en-la-caja.png) y
  [10](esquemas/10-camino-del-aire.png).

## 8. Manguera y tubo de la sonda

- **Modelo:** manguera flexible de **PVC** o de **poliuretano (PU)**, un **tubo de PVC de 20 mm** (de los de
  instalación) y la parte de arriba de una **botella de plástico**.
- **Cantidad:** el largo de manguera que quieras para tu sonda, más un tramo corto de la bomba al sensor. El tubo,
  del largo de un bastón.
- **Para qué sirve:** llevar el aire desde la punta de la sonda hasta la bomba y la cámara del sensor.
- **Así la hice yo:** la manguera pasa por dentro del tubo, que se usa como un bastón. En la punta va el pico de la
  botella, encajado en el tubo y sujeto con cinta: queda como una campana. La manguera llega hasta la boca de la
  botella y aspira el aire de adentro, sin tocar el suelo. Entre el aparato y el tubo dejas un tramo de manguera
  suelto, para moverte cómodo: con una mano llevas el detector y con la otra el tubo. Dibujo:
  [15-sonda](esquemas/15-sonda.png).
- **Revisa antes de comprar:** **mide la boquilla de tu bomba**: el diámetro interior de la manguera tiene que
  abrazarla sin fugas.
- **Ojo:** **que no sea de silicona.** La silicona puede dañar el sensor (lo dice el fabricante del MQ-8), y el aire
  pasa por la manguera antes de llegar a él.

## 9. Resistencias y condensadores

**Resistencias de 100 kΩ y 150 kΩ** *(para la versión recomendada: sensor a 5 V)*

En mi aparato el sensor va a los 3,3 V del ESP32, sin divisor, y funciona. En el video muestro las dos maneras.
Estas resistencias solo hacen falta si armas la versión recomendada, con el sensor a 5 V.

- **Modelo:** resistencias de **100 kΩ** y **150 kΩ**, 1/4 W (un surtido trae las dos).
- **Cantidad:** 1 de cada.
- **Para qué sirven:** con el sensor a 5 V, hacen un divisor de tensión entre la salida AO del sensor y el ESP32.
  El módulo, a 5 V, puede dar hasta 5 V, y la entrada del ESP32 aguanta 3,3 V. Con el divisor, el máximo queda en
  unos 3,0 V. Conexión: AO → 100 kΩ → pin del ESP32, y 150 kΩ del pin a GND. Valores altos, para no cargar la
  salida del módulo.
- **Revisa antes de comprar:** los valores con el código de colores o con el multímetro.

**Condensadores**

- **Modelo:** condensadores **cerámicos de 100 nF** (marcados «104») y un **electrolítico de 10 µF o más**, de
  10 V o más.
- **Cantidad:** 2 o 3 de 100 nF y 1 electrolítico.
- **Para qué sirven:** quitan ruido. Uno de 100 nF va del pin del sensor a GND, para que la lectura tiemble menos;
  uno o dos de 100 nF van en los terminales del motor de la bomba; el electrolítico va en la entrada de 5 V.
- **Revisa antes de comprar:** el electrolítico tiene polaridad: la pata marcada «−» va a GND.

## 10. Batería: placa doble 18650 con protección y 2 baterías 18650

> ⚠️ Lee la parte de las baterías en [DISCLAIMER.md](DISCLAIMER.md) antes de comprar y de armar.

**Placa:**
- **Modelo:** placa (shield) para **2 baterías 18650**, «V8», con entrada **USB-C**, salida de 5 V y
  **protección** de la batería (sobrecarga, descarga profunda y cortocircuito).
- **Cantidad:** 1.
- **Para qué sirve:** carga las baterías y da 5 V al ESP32 (VIN), a la pantalla y a la bomba; en la versión
  recomendada, también al sensor.
- **Revisa antes de comprar:**
  - que diga **2 × 18650** y **USB-C** (hay lotes solo con micro-USB, y placas de una sola batería);
  - **pide al vendedor una foto nítida del chip**. Estas placas vienen de varios fabricantes, con chips
    distintos. La versión con el chip **TP5602B** trae la protección en el chip, según su hoja de datos. Si el
    vendedor no sabe decirte el chip, no sabes qué protección tiene;
  - usa los **pines de 5 V** de la placa, no los de 3 V.

**Baterías:**
- **Modelo:** 2 baterías de litio **18650 iguales**: el mismo modelo y el mismo lote, de un fabricante conocido
  (por ejemplo Samsung, LG, Molicel o EVE), de **3000 a 3500 mAh**.
- **Cantidad:** 2.
- **Para qué sirven:** la energía del aparato. Con dos, dura más que con una (unas horas: el número exacto depende
  del consumo de tu bomba).
- **Revisa antes de comprar:**
  - **desconfía de las de 3800 mAh o más**: las 18650 de fabricantes conocidos llegan a unos 3500 mAh según sus
    hojas de datos;
  - cómpralas nuevas, juntas, en una tienda seria; nunca baterías sacadas de laptops viejas;
  - de tope plano: las que traen protección propia son unos 4 mm más largas y muchas veces no caben en la placa;
  - antes de ponerlas, mide las dos con el multímetro: tienen que tener la misma tensión.

## 11. Interruptor

- **Modelo:** interruptor de balancín (o de palanca) de **2 pines**, encendido/apagado. Va en la pared de la caja,
  en el cable de 5 V, a la salida de la placa de la batería (dibujos [04-energia](esquemas/04-energia.png) y
  [16-interruptor-cual-es-cual](esquemas/16-interruptor-cual-es-cual.png)). Es el que prende y apaga el aparato.
- **Encender y cargar son dos cosas distintas:** para cargar, el conector USB-C de la placa, por un agujero de la
  caja. Aunque la placa traiga su propio botón o interruptor, ese queda dentro de la caja.
- **Cantidad:** 1. Pon otro si quieres apagar la bomba sin apagar el sensor (el sensor tarda minutos en
  calentarse).
- **Revisa antes de comprar:** que aguante **1 A o más** en corriente directa (los de «3 A 250 V» sobran).

## 12. Caja

- **Modelo:** caja de plástico (ABS) para proyectos electrónicos.
- **Cantidad:** 1.
- **Para qué sirve:** guarda todo. La mía tiene dos compartimentos: uno para la electrónica y otro para la cámara
  del sensor, adonde la bomba lleva el aire.
- **Revisa antes de comprar:** las medidas interiores. La mía mide 15 × 10 × 6 cm por fuera y entra todo, pero
  justo. Si compras una, **mejor de unos 16 × 11 cm**, sobre todo si por dentro tiene columnitas para los tornillos
  en las esquinas: en la de 15 × 10, chocan unos 4 mm con las piezas de las esquinas. La altura no es problema: lo
  más alto suma unos 48 mm de los 60. La simulación, a escala: [14-caja-15x10](esquemas/14-caja-15x10.png). Las
  medidas de cada pieza están en el dibujo [09-montaje-en-la-caja](esquemas/09-montaje-en-la-caja.png).
  Tienen que caber la placa de la batería con las dos 18650,
  el ESP32, la bomba y el sensor, y la tapa tiene que recibir la pantalla con su caja acrílica.
- **Ojo:** **nada de silicona dentro de la caja: daña el sensor.** Fija las piezas con tornillos y separadores, cinta doble
  cara o cola caliente (no silicona).

## 13. Cables

- **Modelo:** cables **dupont** de 20 cm (hembra-hembra y macho-hembra) y cable de **22 AWG** rojo y negro.
- **Cantidad:** 1 juego de dupont y un par de metros de cable.
- **Para qué sirven:** los dupont, para las señales (pantalla, sensor y zumbador). El cable de 22 AWG, para el 5 V
  y el GND principales, que llevan casi 1 A y no deben ir por dupont.
- **Revisa antes de comprar:** que el juego traiga hembra-hembra: los pines del ESP32 y del sensor son machos.

## 14. Zumbador pasivo *(opcional)*

- **Modelo:** zumbador **pasivo** (buzzer pasivo), suelto o en módulo, de 3,3–5 V.
- **Cantidad:** 1.
- **Para qué sirve:** pita más rápido y más agudo cuando sube la lectura. Va al GPIO25 y a GND.
- **Con una resistencia de 100 Ω** (1/4 W) entre el GPIO25 y el + del zumbador: protege el pin. Si es de módulo
  de 3 pines, la señal va al GPIO25, el − a GND y, si tiene VCC, a 3,3 V (dibujo
  [17-zumbador](esquemas/17-zumbador.png)).
- **Revisa antes de comprar:** que sea **pasivo**: el programa cambia el tono, y un zumbador activo suena siempre
  igual. Hay anuncios que venden los dos: elige «pasivo» («passive»).

## 15. Ventilador *(opcional)*

- **Modelo:** ventilador de **25 × 25 mm**, **5 V**, **sin escobillas** (*brushless*), de 2 cables.
- **Cantidad:** 1.
- **Para qué sirve:** saca el aire caliente de la caja. Va por dentro, en la fila de agujeros de arriba, soplando
  hacia afuera. El rojo a los 5 V, después del interruptor, y el negro a GND: así se prende y se apaga con el
  aparato (dibujo [18-ventilacion](esquemas/18-ventilacion.png)).
- **Revisa antes de comprar:** que sea de **5 V**: los de esta medida también se venden de 12 V.

## 16. Herramientas

- Cautín (soldador) y soldadura de estaño.
- Multímetro: para medir las baterías, la salida de 5 V y, en la versión recomendada, el divisor de tensión.
- Pinzas de corte y pelacables.
- Tubo termorretráctil y encendedor o pistola de calor: las uniones van soldadas y cubiertas, no con cinta.
- Cola caliente (no silicona), tornillos y separadores, o cinta doble cara, para fijar las piezas en la caja.
- Cúter o taladro, para abrir en la caja los huecos de la pantalla y del interruptor.
- Un cable USB **de datos** (no solo de carga) para el ESP32.
- Una PC con el Arduino IDE (para el ESP32) y el Nextion Editor (para la pantalla).
