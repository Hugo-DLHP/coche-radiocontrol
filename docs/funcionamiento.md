# Cómo funciona el coche

En este documento explico cómo funciona el sistema entero, de punta a punta, tal y como lo tengo probado en mesa a 20 de diciembre de 2026. El coche todavía no está montado —eso es lo siguiente—, pero la cadena de control ya funciona: pulso un botón en la web y el motor o el servo responden.

## La idea en una frase

La web recoge la orden, Flask la valida, la registra y la envía por USB al Arduino Nano 33 IoT, y el Arduino mueve el motor DC de tracción a través del driver L293D o el servo SG90 de dirección.

```text
Botón o tecla (web/)
      │  POST /api/orden
      ▼
Flask (backend/) ── valida la orden y actualiza el estado (estado.py)
      ├──► SQLite (registro.py): queda registrada la orden
      └──► Serie USB (arduino_serial.py, pyserial, 9600 baudios)
                    │  ADELANTE / ATRAS / PARADA / IZQUIERDA / DERECHA / CENTRO
                    ▼
            Arduino Nano 33 IoT (arduino/coche-serial)
                    ├──► L293D ──► motor DC (tracción)
                    └──► Servo SG90 (dirección)
```

## Paso a paso

### 1. La web recoge la orden

En la página de control (`web/`, HTML/CSS/JS) pulso un botón o una tecla: flechas para adelante, atrás, izquierda y derecha, y barra espaciadora para la parada; el botón de centro devuelve la dirección a recta. El JavaScript (`web/app.js`) envía la orden al servidor con un `POST /api/orden`.

La web no decide el estado por su cuenta: pinta el que le devuelve el servidor. Así, lo que veo en pantalla es lo que el back-end tiene registrado, y si algo falla en el camino, la pantalla no me engaña.

### 2. Flask valida, guarda y registra

El back-end (`backend/`, Python con Flask) sirve la propia web en `http://127.0.0.1:5000` y es el centro del sistema, con una estructura tipo MVC: las rutas hacen de controladores, `estado.py` es el modelo y la web es la vista.

Al recibir la orden:

1. La valida: solo acepto seis órdenes —`ADELANTE`, `ATRAS`, `PARADA`, `IZQUIERDA`, `DERECHA` y `CENTRO`—. Cualquier otra cosa se rechaza y no llega ni al estado ni al Arduino.
2. Actualiza el estado actual en `estado.py`, que es lo que devuelve `GET /api/estado` y lo que pinta la web.
3. Registra la orden en SQLite con `registro.py` (consultable en `GET /api/registro`). La base de datos `coche.db` es local y no se sube al repositorio.
4. Envía la orden al Arduino por el puerto serie.

### 3. El enlace serie

`backend/arduino_serial.py`, con la librería pyserial, busca el puerto USB en el que está el Nano 33 IoT y le escribe la orden como texto, a 9600 baudios. Si quiero forzar un puerto concreto, lo indico con la variable de entorno `ARDUINO_PORT`. Las dependencias (`flask` y `pyserial`) están en `backend/requirements.txt`.

Detalle práctico importante: el puerto USB solo lo puede tener abierto un programa a la vez. Antes de arrancar Flask tengo que **cerrar el Arduino IDE y el monitor serie**, porque si no ocupan el puerto y el enlace serie falla.

### 4. El Arduino obedece

El sketch `arduino/coche-serial/coche-serial.ino` escucha el puerto serie a 9600 baudios y, según la orden de texto que recibe:

- `ADELANTE` / `ATRAS`: el motor DC gira en un sentido o en el otro, a través del L293D.
- `PARADA`: el motor se detiene.
- `IZQUIERDA` / `DERECHA` / `CENTRO`: el servo SG90 coloca la dirección a la izquierda, a la derecha o recta.

Son las mismas palabras en toda la cadena —web, Flask y Arduino—, así que no hay traducciones intermedias.

### 5. Los actuadores

- **Tracción:** un motor DC pequeño controlado por el driver L293D, un puente en H que permite girar el motor en ambos sentidos, pararlo y regular su velocidad con PWM (modulación por ancho de pulso: encender y apagar la salida muy rápido, variando la proporción de tiempo encendido).
- **Dirección:** un servo SG90 clásico (~180°, el que tengo marcado; otro de ~270° lo aparté) que gira a la posición que le pido.

## Cableado del banco de pruebas

### Servo SG90

- Señal → pin **D9** del Nano.
- Rojo → **5 V**.
- Marrón → **GND**.

### L293D y motor DC

- Pin 1 (Enable) → pin **D3** del Nano (por aquí va el PWM).
- Pin 2 (IN1) → pin **D4** del Nano.
- Pin 7 (IN2) → pin **D5** del Nano.
- Pines 3 y 6 → terminales del motor DC.
- Pin 8 y pin 16 → **5 V**.
- Pines 4, 5, 12 y 13 → **GND**.

### Alimentación

- Servo y motor se alimentan desde la fuente de protoboard **Power MB V2**, por el **raíl derecho de 5 V**. El raíl izquierdo está a 3,3 V y no lo uso para servo ni motor.
- El Nano se alimenta por **USB**, que es también el canal de las órdenes.
- **Masa común imprescindible:** el GND del Nano conectado con el GND de la protoboard.
- Condensador electrolítico de **100 µF** entre 5 V y GND y cerámico de **100 nF (104)** contra el ruido del motor.

## Notas de seguridad

- El Nano 33 IoT trabaja con lógica de **3,3 V**. El motor nunca va al pin de 5 V de la placa: va siempre a través del L293D, con alimentación separada desde la Power MB V2. Un motor pide mucha más corriente de la que un pin puede dar y genera picos al parar; por eso existe el driver.
- Reviso el cableado antes de alimentar, sobre todo que el raíl usado sea el de 5 V (el derecho) y no el de 3,3 V, y que no haya cortos entre 5 V y GND.
- Los condensadores de 100 µF y 100 nF no son un adorno: absorben el ruido y los picos del motor, que si no pueden hacer que el resto se comporte de forma errática.
- El servidor corre en local (`127.0.0.1:5000`); es para controlar el coche desde mi ordenador, no un servicio expuesto a internet.

## Notas de depuración

- **El servo palpitaba y se bloqueaba.** Me pasó en el banco de pruebas: el servo recibía la señal pero se movía a tirones y se quedaba bloqueado. La causa era que la masa común del Nano estaba desconectada del raíl de la protoboard; sin una masa de referencia compartida, el servo no puede interpretar bien la señal. Al conectar el GND del Nano con el de la protoboard, funcionó correctamente. Es lo primero que reviso ahora cuando un actuador se comporta raro.
- **Flask no puede abrir el puerto serie.** Casi seguro es que el Arduino IDE o el monitor serie siguen abiertos ocupando el USB. Los cierro y vuelvo a arrancar Flask. Si aun así no encuentra el Arduino, fijo el puerto con la variable `ARDUINO_PORT`.
- **Comprobar por partes.** Tengo sketches de prueba separados (`arduino/prueba-servo`, `arduino/prueba-motor` y `arduino/prueba-conjunta`) para aislar si un fallo es del servo, del motor o de la alimentación conjunta antes de culpar a la web o a Flask. Y con `GET /api/estado` y `GET /api/registro` puedo ver qué cree el servidor que ha pasado.

## Cómo arrancar todo

1. Subo `arduino/coche-serial/coche-serial.ino` al Nano 33 IoT desde el Arduino IDE.
2. Cierro el Arduino IDE y el monitor serie.
3. Conecto el Nano por USB y alimento servo y motor desde el raíl derecho de 5 V de la Power MB V2, con la masa común conectada.
4. Arranco el back-end:

```powershell
cd backend
py -m pip install -r requirements.txt
py app.py
```

5. Abro `http://127.0.0.1:5000` y controlo el banco de pruebas con los botones o el teclado.

## Qué falta todavía

Esto describe el banco de pruebas en mesa, que ya funciona de punta a punta. Queda pendiente acoplar el motor al eje Lego, montar el prototipo Lego (tracción trasera y dirección por servo), alimentar el coche montado con batería y, más adelante, un mando físico con joystick y potenciómetros. Sensores, cámara e IA están fuera del alcance por ahora: el sistema solo entiende las seis órdenes de movimiento.
