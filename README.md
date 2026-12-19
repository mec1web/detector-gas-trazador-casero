# Detector casero de gas trazador para fugas de agua

Un detector que armé yo, en mi taller, para buscar fugas de agua con gas trazador. Usa una placa ESP32, un sensor
de hidrógeno MQ-8, una pantalla táctil Nextion y una pequeña bomba de aire. Aquí está todo para que armes el tuyo,
paso a paso: la lista de materiales, los dibujos de cada conexión, el programa de la placa y el diseño de la
pantalla.

**▶️ El video, paso a paso (30 min):** <https://youtu.be/zCXiJtlc1yE>. Cómo lo hice yo y cómo te recomiendo
hacerlo a ti.

**El gas trazador en una línea:** se mete en la tubería una mezcla de nitrógeno con un poco de hidrógeno; por donde
el tubo está roto, el gas sale y sube a través del piso, y arriba el detector lo «huele».

> ⚠️ **Aviso importante — léelo antes de construirlo**
>
> Este detector es un proyecto personal que hice en casa en 2023, **para diversión y aprendizaje**.
> Aquí muestro cómo lo hice, para que aprendas a hacer este tipo de aparatos. Es para tu banco de trabajo,
> no para usarlo en campo.
> **No es un equipo profesional ni un detector de seguridad.** No sirve para detectar fugas de gas
> en tu casa (gas LP o gas natural) ni para proteger a personas o bienes. Nunca lo vendí y no está a la venta.
>
> - No está certificado ni probado con ninguna norma. Sus lecturas son aproximadas: no confirman ni descartan una fuga.
> - Úsalo solo con la mezcla de gas trazador 95/5 (95 % nitrógeno, 5 % hidrógeno) de un proveedor de gases.
>   **Nunca con hidrógeno puro ni con otra mezcla. Nunca con gas de cocina:** la bomba hace chispas.
> - Las baterías de litio 18650 pueden calentarse o incendiarse si se dañan, se ponen en corto o se cargan mal.
>   Cárgalas solo por el conector USB de su placa y nunca las dejes cargando sin vigilancia.
> - Si lo construyes, lo usas o lo modificas, es bajo tu propia responsabilidad.
>   Se comparte gratis, tal como está, sin garantía de ningún tipo.
>
> Lee el aviso completo en [DISCLAIMER.md](DISCLAIMER.md) y las licencias en [LICENSE](LICENSE).
> Las mejoras de la comunidad son bienvenidas: abre un *issue* o un *pull request*.

---

## Índice

1. [Cómo funciona](#cómo-funciona)
2. [Materiales](#materiales)
3. [Herramientas](#herramientas)
4. [Conexiones](#conexiones)
5. [Montaje en la caja](#montaje-en-la-caja)
6. [Qué hay en este repositorio](#qué-hay-en-este-repositorio)
7. [El programa de la placa](#el-programa-de-la-placa)
8. [La pantalla](#la-pantalla)
9. [Encender y calibrar](#encender-y-calibrar)
10. [La prueba y la seguridad](#la-prueba-y-la-seguridad)
11. [Límites](#límites)
12. [Créditos](#créditos)

## Cómo funciona

La caja tiene dos partes: en una va la electrónica y en la otra una pequeña cámara con el sensor. La bomba aspira
el aire por la sonda y lo lleva a esa cámara. El sensor nota el gas, la placa lo lee y la pantalla muestra un
número de 0 a 999 y una barra.

**Ojo: el número es un índice, no una medida en ppm.** Sirve para comparar: más número, más gas. Donde el número
sube, ahí abajo está la fuga.

![Vista general](esquemas/01-vista-general.png)

**No necesitas saber electrónica ni programar.** Si te atoras, pídele ayuda a un asistente de inteligencia
artificial: dile qué tienes («tengo una ESP32 de 30 pines y un sensor MQ-8, y soy principiante»), si te sale un
error cópialo entero y pégalo, y mándale una foto de tus cables junto al dibujo que estás siguiendo. La IA también
se equivoca: si algo no coincide con los dibujos de aquí, confía en los dibujos y pregunta de nuevo.

## Materiales

Son las piezas que te recomiendo. En mi prototipo, la batería es una placa de una sola pila; para el tuyo, mejor
la doble, como en la lista. No pongo dónde comprarlas: búscalas en la tienda de electrónica que prefieras. Lo
importante es el modelo. **La lista completa, con lo que debes revisar antes de comprar cada pieza, está en
[materiales.md](materiales.md).**

| Pieza | Modelo | Cantidad |
|---|---|---|
| Placa de desarrollo | ESP32 DevKit V1, 30 pines | 1 |
| Sensor de hidrógeno | Módulo MQ-8 (4 pines: VCC, GND, DO, AO). Ojo: MQ-8, no MQ-2 | 1 |
| Pantalla táctil | Nextion NX4832K035 (3,5", serie Enhanced). La K cuenta | 1 |
| Caja de la pantalla | Caja acrílica para Nextion de 3,5" (que sirva para la K035) | 1 |
| Adaptador USB a serie | CP2102, 6 pines, con pin de +5V | 1 |
| Bomba de aire | Mini bomba de 5 V, motor 370, que aspire | 1 |
| Manguera y sonda | Manguera de PVC o PU (**no de silicona**) + tubo de PVC de 20 mm + una botella de plástico | según tu sonda |
| Resistencias | 100 kΩ y 150 kΩ, 1/4 W | 1 de cada |
| Condensadores | 100 nF cerámicos + 10 µF electrolítico | 2–3 + 1 |
| Batería | Placa para 2 baterías 18650 con protección + 2 baterías 18650 iguales | 1 + 2 |
| Interruptor | De balancín, 2 pines, 1 A o más, en la pared de la caja | 1 |
| Caja del aparato | Caja de plástico para proyectos: mejor unos 16 × 11 cm (en 15 × 10 × 6 entra, justo) | 1 |
| Ventilador *(opcional)* | 25 mm, 5 V | 1 |
| Cables | Dupont + cable de 22 AWG rojo y negro | 1 juego |
| Zumbador *(opcional)* | Zumbador pasivo + resistencia de 100 Ω | 1 + 1 |
| Tarjeta microSD *(opcional)* | 32 GB o menos | 1 |

**Un consejo:** cuando te llegue el sensor, déjalo encendido 48 horas antes de usarlo por primera vez (lo pide el
fabricante). Mientras tanto, vas armando lo demás.

## Herramientas

- Cautín (soldador) y soldadura de estaño.
- Multímetro: es tu seguro. Antes de conectar nada, mides que salgan 5 V donde tienen que salir 5 V.
- Pinzas de corte y pelacables.
- Tubo termorretráctil y encendedor o pistola de calor: las uniones van soldadas y cubiertas, no con cinta.
- Cola caliente (no silicona), tornillos y separadores, o cinta doble cara.
- Cúter o taladro, para abrir en la caja los huecos de la pantalla y del interruptor.
- Un cable USB **de datos** (muchos cables solo cargan) y una computadora.

## Conexiones

Te muestro la forma recomendada. Donde yo lo hice distinto en mi prototipo, te lo digo con un dibujo aparte
(«Así lo hice yo»): funciona, pero la recomendada es mejor. Así, si una forma no te funciona, tienes la otra como
referencia.

### Antes de empezar: encuentra los pines

Al lado de cada pin de la ESP32 está su nombre escrito. El pin 34 dice **D34**; el 16 dice **RX2** y el 17,
**TX2**; los 5 V entran por **VIN** y los negativos son los que dicen **GND**. En el sensor, sus cuatro patas dicen
**VCC, GND, DO y AO**. En la placa de baterías, busca los pines de **5V** y **GND** (el de 3V no se usa).

![Dónde está cada pin](esquemas/07-donde-esta-cada-pin.png)

### 1. La energía

Los 5 V salen de los pines de la placa de baterías, pasan por el interruptor y se reparten en estrella: a la ESP32
por el pin VIN, al sensor, a la pantalla y a la bomba. Todos los negativos, juntos. Un condensador de 10 µF en la
entrada de 5 V y uno de 100 nF en los dos bornes de la bomba (quita el ruido del motor).

**Encender y cargar son dos cosas distintas.** Para prender y apagar el aparato, pon un **interruptor de balancín**
en la pared de la caja, en el cable de 5 V, a la salida de la placa de baterías (como en el dibujo): queda a mano,
por fuera. Aunque tu placa traiga su propio botón o interruptor, ese queda dentro de la caja. Para **cargar**, usas
el conector USB-C de la placa, por un agujero de la caja, sin abrirla. Con el multímetro, revisa que con el
interruptor apagado no salgan 5 V después de él.

En mi prototipo, la placa es de una sola pila y uso su interruptor pequeño, que queda en un agujero de la caja y corta la salida de la placa.
Para el tuyo, la placa doble y el de balancín.

![El interruptor: cuál es cuál](esquemas/16-interruptor-cual-es-cual.png)

**El cable USB a la computadora, solo para programar, y con las baterías desconectadas.**

![Energía (recomendado)](esquemas/04-energia.png)

> **Así lo hice yo:** conecté la placa de la batería a la ESP32 con el cable USB y saqué los 5 V para la pantalla
> y la bomba desde el pin VIN. Funciona, pero así toda la corriente pasa por un diodo pequeño de la placa: el
> voltaje baja, y cuando la bomba arranca, la placa se puede reiniciar. Directo desde las baterías es mejor.
>
> ![Energía (mi prototipo)](esquemas/04b-energia-prototipo.png)

### 2. El sensor

Usamos tres patas: VCC a 5 V, GND a negativo y AO (la salida analógica). **La pata DO no se conecta.** El MQ-8 está
hecho para calentarse a 5 V, pero entonces su salida puede llegar a 5 V, y la ESP32 solo aguanta 3,3 V. Por eso la
salida pasa por un divisor:

- una resistencia de **100 kΩ** desde AO hasta el pin **D34**;
- otra de **150 kΩ** desde ese mismo pin a GND;
- un condensador de **100 nF**, también del pin a GND.

Así la señal nunca pasa de unos 3 V y la lectura sale estable. Antes de soldar, mide las resistencias con el
multímetro: una marca cerca de 100 k y la otra cerca de 150 k. Cada unión, soldada y cubierta con termorretráctil.

¿Por qué el pin 34? Porque el 13 deja de leer si algún día enciendes el Wi-Fi de la placa.

![Sensor (recomendado)](esquemas/02-sensor.png)

![Cómo se suelda el divisor](esquemas/08-soldar-divisor.png)

> **Así lo hice yo:** alimenté el sensor con los 3,3 V de la placa, sin divisor, y en el pin 13. Funciona, porque la
> salida no pasa de 3,3 V y mi programa no usa el Wi-Fi. Pero el sensor se calienta menos de lo que pide el
> fabricante. Si lo conectas como yo, en el programa cambias `SENSOR_PIN` de 34 a 13.
>
> ![Sensor (mi prototipo)](esquemas/02b-sensor-prototipo.png)

### 3. La pantalla

Cuatro cables: **rojo** a 5 V, **negro** a GND, y los dos de datos van cruzados: el **azul** (lo que la pantalla
envía) entra por **RX2 (GPIO16)**, y el **amarillo** (lo que la pantalla recibe) sale de **TX2 (GPIO17)**.

![Pantalla](esquemas/03-pantalla.png)

### 4. La bomba

El positivo a los 5 V, después del interruptor, y el negativo a GND. Cuando enciendes el detector, la bomba empieza
a aspirar. El programa no la controla.

### 5. El zumbador (opcional)

Un zumbador **pasivo**: el + al pin **D25**, con una **resistencia de 100 Ω** en el medio (protege el pin), y el −
a GND. Si es de módulo, de 3 pines: la señal (S o I/O) al D25, el − a GND y, si tiene VCC, a 3,3 V. Da un pitido al
tomar el cero y, con gas, pita más rápido y más agudo.

![El zumbador](esquemas/17-zumbador.png)

### Todo junto

![Esquema completo](esquemas/06-completo.png)

**Antes de poner las baterías, para.** Revisa cada cable contra el dibujo y mide con el multímetro. Si tienes
dudas, sácale una foto y pásasela a tu IA junto con el dibujo.

## Montaje en la caja

Cuando todo funciona sobre la mesa, lo metes en la caja. Yo usé una de **15 × 10 cm y 6 cm de profundidad**. Entra
todo, pero justo. Si compras una, **mejor un poco más grande, de unos 16 × 11 cm**, sobre todo si por dentro tiene
las columnitas de los tornillos en las esquinas. La altura no es problema.

![Montaje en la caja](esquemas/09-montaje-en-la-caja.png)

La simulación a escala del fondo, con las medidas de cada pieza:

![¿Cabe todo en 15 × 10 cm?](esquemas/14-caja-15x10.png)

### Antes de pegar nada: un montaje de prueba

Pon todas las piezas en la caja, sin fijarlas, con sus cables y la manguera, y cierra la tapa. Así ves que entra todo,
los cables también. Después vas fijando pieza por pieza.

### La tapa: la pantalla

- La pantalla va en el marco acrílico, que son dos piezas: una delantera, con la ventana, y una trasera, que la
  protege por detrás. Por fuera de la tapa va la pieza delantera; por dentro, la pantalla, y detrás de ella la pieza
  trasera. Los cuatro tornillos atraviesan todo, y **la tapa queda apretada entre el marco y la pantalla**.
- Antes de montarlo, quítale al acrílico el papel protector.
- En la tapa cortas una ventana del tamaño de la parte visible de la pantalla. La medida está en el dibujo, pero
  **mide tu marco antes de cortar**.

### El fondo: la cámara, la bomba y el calor

- **La cámara del sensor va en una esquina**, bien cerrada, con su entrada y su salida. **La salida va directo
  afuera**, por un agujero propio.
- La bomba, cerca de la entrada de la sonda.
- Pega lo que haga falta con **cola caliente, nunca con silicona**: la silicona daña el sensor.
- El sensor es lo que más se calienta: **las baterías van en la esquina contraria**.
- Ninguna placa apoyada encima de otra: cada una **sobre separadores de plástico**.
- En una pared lateral haz **dos filas de agujeros de ventilación, una abajo y otra arriba**: el aire fresco entra
  por abajo y el caliente sale por arriba.
- *Opcional:* un ventilador pequeño, de 25 mm y 5 V, sin escobillas, de dos cables. Va por dentro, en la fila de
  arriba, soplando hacia afuera. El rojo a los 5 V **después del interruptor** y el negro a GND: así se prende y se
  apaga con el aparato. La cámara del sensor sigue cerrada: el ventilador no toca el aire de la sonda.

![Ventilación y ventilador](esquemas/18-ventilacion.png)

![Los agujeros de afuera](esquemas/19-caja-por-fuera.png)

### La cámara del sensor: que el aire dé la vuelta

El aire que entra no tiene que pegar directo en el sensor: lo enfría y la lectura cambia. Pon la entrada abajo, de
costado, apuntando a la pared de la cámara. Así el aire da la vuelta alrededor del sensor, como un remolino, y sale
arriba, por el lado contrario, por un agujero de 6 mm o más. Son recomendaciones: cada uno busca la mejor posición
en su caja.

![La cámara del sensor](esquemas/13-camara-del-sensor.png)

> **Así lo hice yo:** el aire que salía del sensor pasaba por dentro de la caja y ventilaba la electrónica.
> Funciona, pero el aire que sale del suelo viene húmedo, y esa humedad no le hace bien a las placas. Por eso,
> mejor que salga directo.

### Los agujeros de afuera

La entrada de la sonda, la salida del aire, el interruptor y el acceso al conector de carga de las baterías, para
cargarlas sin abrir la caja. Cierras, y listo.

### El camino del aire

La sonda aspira, la bomba empuja el aire a la cámara del sensor y el aire sale por un agujero de la cámara.

![Camino del aire](esquemas/10-camino-del-aire.png)

![Animación del camino del aire](esquemas/10b-animacion-camino-del-aire.gif)

### La sonda

La mía es muy casera, pero funciona. Un tubo de PVC de 20 mm, como un bastón, y la manguera por dentro. En la punta,
la parte de arriba de una botella de plástico: el pico encaja en el tubo y lo sujetas con cinta. Queda como una
campana. La manguera llega hasta la boca de la botella y aspira el aire de adentro, sin tocar el suelo. Entre el
aparato y el tubo dejas un tramo de manguera suelto, para moverte cómodo. Con una mano llevas el detector y con la
otra el tubo, y vas recorriendo el piso, despacio.

![La sonda](esquemas/15-sonda.png)

## Qué hay en este repositorio

| Carpeta o archivo | Qué tiene |
|---|---|
| [`codigo/detector/`](codigo/detector/) | El programa de la placa (versión 3). Es el que tienes que cargar |
| [`codigo/original-2023/`](codigo/original-2023/) | Mi programa original de 2023 (versión 2.0), como referencia |
| [`nextion/`](nextion/) | Los dos diseños de la pantalla, listos para cargar: con logo (el del video) y sin logo (para ti) |
| [`herramientas/`](herramientas/) | Un pequeño programa para cargar la pantalla desde Linux por el adaptador USB |
| [`esquemas/`](esquemas/) | Todos los dibujos (conexiones, caja, cámara del sensor y sonda), en PNG y en SVG |
| [`docs/guia-windows.md`](docs/guia-windows.md) | Guía paso a paso en Windows: Arduino IDE y Nextion Editor |
| [`docs/guia-linux.md`](docs/guia-linux.md) | Guía paso a paso en Linux |
| [`docs/por-que-asi.md`](docs/por-que-asi.md) | Por qué se recomienda cada cosa, con las fuentes |
| [`materiales.md`](materiales.md) | La lista completa de materiales |
| [`DISCLAIMER.md`](DISCLAIMER.md) | El aviso de responsabilidad |

**Para bajar todo de una vez** no necesitas cuenta: botón verde **Code** → **Download ZIP**, y lo descomprimes en tu
computadora.

## El programa de la placa

Se carga con Arduino IDE, que es gratis. Los pasos, con cada enlace, están en
**[docs/guia-windows.md](docs/guia-windows.md)** (y en [docs/guia-linux.md](docs/guia-linux.md) si usas Linux). En
resumen:

1. Instala Arduino IDE.
2. Agrega el soporte de la ESP32 (en las preferencias pegas
   `https://espressif.github.io/arduino-esp32/package_esp32_index.json` y en el gestor de placas instalas
   **esp32 de Espressif Systems**).
3. Agrega la librería de la pantalla: **ITEADLIB_Arduino_Nextion v0.7.0**, en ZIP, desde
   <https://github.com/itead/ITEADLIB_Arduino_Nextion/archive/refs/tags/v0.7.0.zip>. No la descomprimas.
4. Abre `codigo/detector/detector.ino`, elige la placa **ESP32 Dev Module** y el puerto, y dale a **Cargar**.

**Qué hace el programa:** lee el sensor 16 veces y saca el promedio, para que el número no tiemble. Sube rápido
cuando aparece gas y baja un poco más despacio cuando se va. Y mientras más gas, más rápido pita el zumbador.

**Dos detalles que a mí me costaron:**

- En las versiones nuevas del soporte de la ESP32 para Arduino, el puerto de la pantalla ya no usa los pines 16 y 17
  por defecto. Si tu pantalla no cambia, es eso. En el programa de aquí ya están escritos.
- Si quieres ver los números en la computadora, abre el monitor serie a **9600** baudios. A otra velocidad no vas a
  ver nada.

Si te sale un error rojo, no te preocupes: cópialo entero y pégaselo a tu IA. Casi siempre es una librería que falta
o una placa mal elegida.

## La pantalla

No tienes que diseñar nada: los dos diseños están listos en [`nextion/`](nextion/). **Son para la NX4832K035**
(3,5", Enhanced): un diseño para otro modelo no entra.

| Archivo | Para qué |
|---|---|
| `detector35_sin_logo.tft` | **El que debes cargar tú.** |
| `detector35_con_logo.tft` | El del video, con el logo del canal. |
| `.HMI` | El proyecto de cada uno, para abrirlo y cambiarlo en el Nextion Editor. |

La pantalla tiene dos vistas: **interior**, oscura, para trabajar dentro de la casa, y **exterior**, clara, para el
sol. Tocas la pantalla y cambias.

Para cargarla hay dos caminos:

- **Por cable**, con el adaptador USB a serie (rojo a +5V, negro a GND, azul a RXD, amarillo a TXD). En Windows,
  desde el Nextion Editor ([guía](docs/guia-windows.md#5-cargar-la-pantalla)). En Linux, con
  [`herramientas/nextion_enviar.py`](herramientas/nextion_enviar.py), que antes de enviar le pregunta a la pantalla
  qué modelo es y, si no coincide, no envía nada ([guía](docs/guia-linux.md#4-cargar-la-pantalla-por-cable-desde-linux)).
- **Por tarjeta microSD:** copias solo el archivo `.tft`, sin nada más, en una tarjeta de 32 GB o menos en FAT32,
  la metes en la pantalla y la enciendes. A mí la tarjeta no me funcionó; por cable entró a la primera.

![Programar la pantalla](esquemas/05-programar-pantalla.png)

## Encender y calibrar

- Al encender, el detector **cuenta 60 segundos** mientras el sensor se calienta y después **toma el cero en aire
  limpio**. Por eso hay que encenderlo lejos de cualquier gas.
- Para repetir el cero, apaga y prende con el interruptor: vuelve a contar y toma el cero. Con la caja abierta,
  también sirve el botón **BOOT** de la placa.
- En aire limpio vas a ver un número muy bajo, cerca de cero. Es normal.
- Si con un poco de gas el número llega enseguida al máximo, o casi no sube, se ajusta en el programa con la línea
  `FULL_SCALE_RAW`: un número más grande sube menos; uno más pequeño, sube más. Pruebas, cargas de nuevo y comparas.
- Un sensor nuevo: 48 horas encendido la primera vez. Después, en cada arranque, unos minutos antes de confiar en
  el cero.

## La prueba y la seguridad

**La sonda es solo para aire: nunca aspires agua ni barro.** Si entra líquido, daña la bomba, y la humedad le
quita sensibilidad al sensor.

**Para probar el tuyo, usa gas trazador:** la mezcla de 95 % nitrógeno y 5 % hidrógeno de un proveedor de gases.
Esa mezcla no es inflamable. Nunca hidrógeno puro. Y úsalo en un lugar ventilado.

**¿Por qué nunca con gas de cocina?** Porque dentro de la caja hay una bomba con un motor que hace pequeñas chispas,
y electrónica sin ninguna protección. Los detectores profesionales para gas de cocina están certificados para que eso
no pueda provocar una explosión. Este no. Si aspiras gas de cocina, ese gas pasa justo por donde salta la chispa.
Solo gas trazador.

**Cómo hice la prueba del video:** usé gas trazador, la mezcla de 95 % nitrógeno y 5 % hidrógeno. Lo solté en el
ambiente, cerca del sensor. El índice subió hasta 305 y, cuando retiré el gas, bajó solo hasta casi
cero.

## Límites

- El sensor también reacciona al alcohol y a otros gases, y cambia con el calor y la humedad.
- Te dice dónde hay más gas, no cuánto. El índice de 0 a 999 no son ppm.
- Dentro de la caja, nada de silicona, y lejos del agua.
- Es un proyecto para aprender, no un equipo para trabajos con clientes.

Si quieres saber por qué se recomienda cada cosa (el divisor, el pin 34, la energía en estrella, las 48 horas…),
con las fuentes, lee [docs/por-que-asi.md](docs/por-que-asi.md).

## Créditos

- Idea, prototipo de 2023 y pruebas: Luca Andrea Maccarri. El video del primer prototipo:
  <https://www.youtube.com/watch?v=e2np8K_9SdU>. El video paso a paso de esta versión:
  <https://youtu.be/zCXiJtlc1yE>.
- La versión 3 del programa, los dibujos y las guías los preparé con ayuda de inteligencia artificial. Lo que probé
  en mi detector está dicho así en cada parte; la forma recomendada de conectar el sensor y la energía todavía no la
  monté en mi aparato.
- Librería de la pantalla: [ITEADLIB_Arduino_Nextion](https://github.com/itead/ITEADLIB_Arduino_Nextion), de ITEAD
  Studio (no se incluye copia; cada quien la instala).
- Letra de la pantalla: Ubuntu Bold ([Ubuntu Font Licence 1.0](https://ubuntu.com/legal/font-licence)).
- Licencias: el código y la pantalla, MIT; los textos, dibujos y fotos, CC BY 4.0. El nombre y el logotipo TUFDA
  quedan fuera de las dos. Ver [LICENSE](LICENSE), [LICENSE-docs](LICENSE-docs) y [DISCLAIMER.md](DISCLAIMER.md).

Si lo armas, cuéntame cómo te fue. Y si ves que me equivoqué en algo, o tú lo harías de otra forma, abre un *issue*:
yo también estoy aprendiendo.
