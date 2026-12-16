# Aviso de responsabilidad

Léelo completo antes de construir, usar o modificar este proyecto.

## Qué es y qué no es

Este detector de gas trazador es un proyecto personal que hice en casa en 2023, para divertirme y aprender
electrónica. Usa un sensor MQ-8 para detectar el hidrógeno del gas trazador, la técnica que se usa para buscar
fugas de agua. Aquí muestro cómo lo hice y lo comparto gratis, para que otras personas aprendan a hacer este tipo
de aparatos. Es un proyecto didáctico: para tu banco de trabajo, no para usarlo en campo.

**No es un equipo profesional ni un detector de seguridad.**

- No sirve para detectar fugas de gas en tu casa (gas LP o gas natural), monóxido de carbono, humo ni ningún
  otro peligro. Para eso existen detectores comerciales certificados.
- No sirve para proteger la vida, la salud ni los bienes de nadie.
- No sustituye el equipo calibrado que se usa en trabajos con clientes. Para un trabajo profesional, usa equipo
  profesional.
- Nunca lo vendí y no está a la venta. Por eso nunca pasó por las pruebas y certificaciones que la ley pide a
  los aparatos eléctricos y electrónicos que se venden.

## Por qué sus lecturas son solo aproximadas

El sensor MQ-8 es un sensor económico de uso educativo. Su respuesta cambia con la temperatura, la humedad, el
tiempo de calentamiento, la edad del sensor y otros gases presentes. Este proyecto no tiene calibración de
fábrica. Una lectura de este aparato **no confirma ni descarta una fuga**: sirve para experimentar y aprender
cómo funciona la detección con gas trazador.

## Seguridad al construirlo y al usarlo

- **El gas.** Usa solo la mezcla de gas trazador 95/5 (95 % nitrógeno, 5 % hidrógeno) comprada a un proveedor
  de gases. **Nunca uses hidrógeno puro ni otra mezcla.** La mezcla 95/5 se clasifica como no inflamable, pero
  viene en un cilindro a alta presión: usa el regulador adecuado, sujeta el cilindro para que no caiga y sigue la
  hoja de datos de seguridad de tu proveedor. No la liberes en lugares cerrados sin ventilación.
- **Nunca con gas de cocina ni con gases inflamables.** Dentro de la caja hay una bomba con un motor que hace
  pequeñas chispas, y electrónica sin ninguna protección contra explosiones. Si aspiras un gas inflamable, pasa
  justo por donde salta la chispa.
- **La sonda es solo para aire.** Nunca aspires agua ni barro: el líquido daña la bomba y la humedad le quita
  sensibilidad al sensor.
- **Las baterías.** Las baterías de litio 18650 pueden calentarse, inflarse o incendiarse si se golpean, se
  perforan, se ponen en corto o se cargan mal. Usa una placa para dos baterías con protección, pero no dependas
  solo de ella: usa dos baterías iguales (mismo modelo y mismo lote), ponlas con la polaridad que marca la placa,
  cárgalas solo por el conector USB de la placa, con un cargador de 5 V, en un lugar donde no haya nada que se
  pueda quemar, y nunca las dejes cargando sin vigilancia. No uses baterías dañadas, infladas o recuperadas de
  otros aparatos. Si las baterías o la placa se calientan de más, desconéctalas.
- **La corriente.** El circuito funciona solo con las baterías y 5 V. No lo conectes a la corriente de la casa.
  Conecta el cable USB a la computadora solo para programar, y con las baterías desconectadas.
- **El radio.** El programa del detector (versiones 2.0 y 3) no usa Wi-Fi ni Bluetooth. Si le agregas funciones
  que los usen, usa una placa ESP32 de un fabricante conocido, con su módulo original.
- **Herramientas.** El cautín, las herramientas y los componentes pueden causar quemaduras o
  cortaduras. Si eres menor de edad, constrúyelo con un adulto.

## Sin garantía

El proyecto se comparte gratis, **tal como está**, sin garantía de ningún tipo: ni de que funcione, ni de que sea
seguro, ni de que sirva para un uso en particular. Si lo construyes, lo usas o lo modificas, lo haces por tu
cuenta y bajo tu propia responsabilidad. El autor no responde por los daños que resulten de construirlo, usarlo o
modificarlo, en la medida en que la ley aplicable lo permita.

## Licencias y créditos

- El código y los archivos de la pantalla están bajo la licencia MIT, y los textos, diagramas y fotos bajo la
  licencia CC BY 4.0 (ver [LICENSE](LICENSE) y [LICENSE-docs](LICENSE-docs)). Ninguna de las dos licencias
  incluye el nombre ni el logotipo TUFDA. La pantalla viene en dos versiones: una con el logotipo (la del video)
  y otra sin logotipo, que es la que debes usar si lo construyes.
- Las mejoras que la comunidad envíe al repositorio se reciben bajo estas mismas licencias.
- Este proyecto usa, sin incluir copia de ella (las guías dicen la versión y cómo instalarla), la biblioteca
  [ITEADLIB_Arduino_Nextion](https://github.com/itead/ITEADLIB_Arduino_Nextion) (© ITEAD Studio; ver su licencia
  en su repositorio). La biblioteca conserva su propia licencia.
- La letra de la pantalla es Ubuntu Bold, de la familia
  [Ubuntu](https://ubuntu.com/legal/font-licence) (Ubuntu Font Licence 1.0), incluida dentro de los archivos de
  la pantalla.
