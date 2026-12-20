# arduino — Banco de pruebas y sketch del coche

Esta carpeta contiene los sketches (programas) del Arduino Nano 33 IoT. Es la fase 3 del proyecto: el banco de pruebas está hecho en mesa, sin montar todavía el coche, y el sketch que obedece las órdenes de la web ya funciona de punta a punta.

Uso el Nano 33 IoT como cerebro del coche: recibe órdenes de texto por USB desde el back-end en Python y con ellas mueve el motor DC de tracción (a través del driver L293D) y el servo SG90 de dirección.

## Sketches de esta carpeta

Cada sketch vive en su propia carpeta, con el mismo nombre que el archivo `.ino`, que es como lo organiza el Arduino IDE:

- `prueba-servo/prueba-servo.ino` — prueba del servo SG90 por separado, para comprobar que gira y se coloca donde le pido. Con esta prueba distinguí los dos servos que tengo: uno de recorrido amplio (~270°), que aparté, y el SG90 clásico (~180°), que es el de la dirección y lo tengo marcado para no confundirlo.
- `prueba-motor/prueba-motor.ino` — prueba del motor DC con el driver L293D: gira en un sentido, gira en el otro, para y responde al PWM. El PWM (modulación por ancho de pulso) enciende y apaga la salida muy rápido; variando la proporción de tiempo encendido regulo la velocidad efectiva del motor.
- `prueba-conjunta/prueba-conjunta.ino` — prueba conjunta de servo y motor funcionando a la vez, para comprobar que la alimentación y el cableado aguantan los dos actuadores simultáneamente antes de fiarme del conjunto.
- `coche-serial/coche-serial.ino` — el sketch definitivo por ahora: escucha el puerto serie USB a 9600 baudios y obedece órdenes de texto. Es el que subo al Nano cuando controlo el banco de pruebas desde la web.
- `README.md` — este archivo.

## Órdenes que entiende `coche-serial`

| Orden | Qué hace |
| --- | --- |
| `ADELANTE` | El motor gira en el sentido de avance. |
| `ATRAS` | El motor gira en el sentido contrario. |
| `PARADA` | El motor se detiene. |
| `IZQUIERDA` | El servo gira la dirección a la izquierda. |
| `DERECHA` | El servo gira la dirección a la derecha. |
| `CENTRO` | El servo vuelve a la posición central, dirección recta. |

Son las mismas seis palabras que usa la web y que valida Flask, así que en toda la cadena —botón, servidor y Arduino— se habla el mismo idioma y no hay traducciones intermedias que puedan fallar.

## Cableado del banco de pruebas

### Servo SG90 (dirección)

- Cable de señal → pin **D9** del Nano.
- Cable rojo → **5 V**.
- Cable marrón → **GND**.

### Driver L293D y motor DC (tracción)

El L293D es un puente en H: un chip que permite girar el motor en ambos sentidos y pararlo, con una alimentación separada de la lógica. Lo cableo así:

- Pin 1 (Enable) → pin **D3** del Nano. Por aquí va el PWM que regula la velocidad.
- Pin 2 (IN1) → pin **D4** del Nano.
- Pin 7 (IN2) → pin **D5** del Nano. IN1 e IN2 deciden el sentido de giro.
- Pines 3 y 6 → los dos terminales del motor DC.
- Pin 8 y pin 16 → **5 V** (alimentación del motor y lógica del chip).
- Pines 4, 5, 12 y 13 → **GND**.

### Alimentación y masas

- El servo y el motor se alimentan desde la fuente de protoboard **Power MB V2**, usando el **raíl derecho de 5 V**. El raíl izquierdo está a 3,3 V y no lo uso para servo ni motor.
- El Nano se alimenta por **USB**, que además es el canal por el que recibe las órdenes.
- La **masa común es imprescindible**: el GND del Nano tiene que estar conectado con el GND de la protoboard. Sin esa referencia compartida, las señales de control no significan nada para el servo ni para el L293D.
- Tengo un condensador electrolítico de **100 µF** entre 5 V y GND y uno cerámico de **100 nF (104)** para absorber el ruido y los picos que genera el motor al girar y al parar.
- El Nano 33 IoT trabaja con lógica de **3,3 V**: el motor nunca va conectado al pin de 5 V de la placa. Va siempre a través del L293D, con la fuente separada de la protoboard.

## Nota de depuración: el servo que palpitaba

Me pasó algo que me costó encontrar y lo dejo escrito para no repetirlo: el servo palpitaba y se bloqueaba, como si recibiera órdenes a medias. El problema era que la masa común del Nano estaba desconectada del raíl de la protoboard. La señal llegaba al servo, pero sin una masa de referencia compartida no podía interpretarla bien. En cuanto conecté el GND del Nano con el de la protoboard, el servo funcionó correctamente. Si un actuador se comporta de forma errática, lo primero que reviso ahora es la masa común.

## Cómo se prueba

Para las pruebas sueltas (`prueba-servo`, `prueba-motor`, `prueba-conjunta`):

1. Cableo el banco de pruebas como se describe arriba, con la masa común conectada.
2. Abro el sketch en el Arduino IDE, elijo la placa Nano 33 IoT y el puerto, y lo subo.
3. Observo el servo o el motor en la mesa y compruebo que hace lo esperado.

Para la prueba completa con la web:

1. Subo `coche-serial/coche-serial.ino` al Nano.
2. **Cierro el Arduino IDE y el monitor serie**, para que no ocupen el puerto USB que necesita Flask.
3. Arranco el back-end (`cd backend`, `py -m pip install -r requirements.txt`, `py app.py`) y abro `http://127.0.0.1:5000`.
4. Pulso los botones y compruebo que el motor y el servo responden. Ya he hecho esta prueba y funciona.

## Estado y límites

- Hecho en mesa: prueba de servo, prueba de motor con L293D (ambos sentidos, parada y PWM), prueba conjunta y `coche-serial` obedeciendo órdenes por USB a 9600 baudios.
- Todavía no he montado el coche: falta acoplar el motor al eje Lego en mesa y montar el prototipo Lego con tracción trasera y dirección por servo.
- La alimentación a batería del coche montado también está pendiente; por ahora el Nano va por USB y servo y motor desde la Power MB V2.
- Sin sensores, sin cámara y sin IA por ahora: el Nano solo recibe órdenes y mueve los dos actuadores.
