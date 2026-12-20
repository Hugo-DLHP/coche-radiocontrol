# Cómo funciona el coche

En este documento explico cómo funciona el sistema entero, de punta a punta, tal y como lo tengo probado en mesa a la noche del 20 de diciembre de 2026. El coche todavía no está montado —eso es lo siguiente—, pero la cadena de control ya funciona desde la web: adelante y atrás con la velocidad regulable, y el servo girando progresivamente mientras mantengo pulsado el botón o la flecha de dirección.

## La idea en una frase

La web recoge la orden, Flask la valida, la registra y la envía por USB al Arduino Nano 33 IoT, y el Arduino mueve el motor DC de tracción a través del driver L293D o el servo SG90 de dirección.

```text
Botón, tecla o deslizador (web/)
    │  POST /api/orden
    ▼
Flask (backend/) — valida la orden y actualiza el estado (estado.py)
    ├──► SQLite (registro.py): queda registrada la orden
    └──► Serie USB (arduino_serial.py, pyserial, 9600 baudios)
             │  ADELANTE / ATRAS / PARADA / VELOCIDAD <0-255> / DIRECCION <-100..100>
             ▼
Arduino Nano 33 IoT (arduino/coche-serial)
    ├──► L293D (Enable D3 PWM, IN1 D4, IN2 D5) ──► motor DC (tracción)
    └──► Servo SG90 (señal en D6) (dirección)
```

## Paso a paso

### 1. La web recoge la orden

En la página de control (`web/`, HTML/CSS/JS) pulso un botón o una tecla: flechas para adelante, atrás, izquierda y derecha, y barra espaciadora para la parada. La velocidad la regulo con un deslizador visible de 0 a 100 %; la velocidad básica al arrancar es del 10 %. La página envía la orden al servidor con un `POST /api/orden`.

La dirección es progresiva: en la web siguen los botones de izquierda y derecha, pero por dentro hay un valor de dirección de -100 a 100. Si mantengo pulsado el botón o la flecha izquierda/derecha, el valor se mueve poco a poco hasta el límite; al soltar se queda donde está, y la parada lo centra a 0. El valor se ve en la línea de estado de la web.

La web no decide el estado por su cuenta: pinta el que le devuelve el servidor. Así, lo que veo en pantalla es el estado real que tiene registrado el back-end —incluido el valor de dirección en la línea de estado—, y si el servidor no responde, veo el error en vez de un estado inventado.

### 2. Flask valida, guarda y registra

El back-end (`backend/`, Python con Flask) sirve la propia web en `http://127.0.0.1:5000` y es el centro del sistema: la web no habla ni con el Arduino ni con la base de datos, todo pasa por Flask. Uso una estructura tipo MVC: las rutas de `app.py` son los controladores, `estado.py` es el modelo y la carpeta `web/` es la vista.

Al recibir la orden:

1. La valida: solo acepto las órdenes de movimiento —`ADELANTE`, `ATRAS`, `PARADA`, la velocidad en % y la orden `direccion` con su valor de -100 a 100—. Si llega cualquier otra cosa, la rechazo y no se la paso al Arduino.
2. Actualiza el estado actual en `estado.py`, que es lo que devuelve `GET /api/estado` y lo que pinta la web.
3. Registra la orden en SQLite con `registro.py` (consultable en `GET /api/registro`). La base de datos, `backend/coche.db`, es un archivo local de trabajo.
4. Envía la orden al Arduino por el puerto serie, convirtiendo antes la velocidad de % a PWM.

### 3. El enlace serie

`backend/arduino_serial.py`, con la librería pyserial, busca el puerto USB en el que está el Nano 33 IoT (puedo forzar uno concreto con la variable de entorno `ARDUINO_PORT`) y escribe la orden como texto a 9600 baudios.

Aquí hago la conversión de la velocidad de % a PWM: 0 % equivale a PWM 70, que es el mínimo que vence el rozamiento del motor (por debajo de ~70 el motor se para), y 100 % equivale a PWM 255. El sketch sigue recibiendo `VELOCIDAD <0-255>`. La dirección la acepto como orden `direccion` con su valor y la envío como `DIRECCION <-100..100>`.

Detalle práctico importante: el puerto USB solo lo puede tener abierto un programa a la vez. Antes de arrancar el back-end cierro el Arduino IDE o al menos su monitor serie, porque si queda abierto el puerto está ocupado y el back-end no puede abrirlo.

Si al arrancar el back-end no encuentra el Arduino en ningún puerto, entra en modo simulación: la web y el servidor responden igual y las órdenes se validan y registran, pero no se envían a ningún hardware. Me sirve para probar la web y el back-end sin el coche conectado.

### 4. El Arduino obedece

En el Nano 33 IoT tengo subido el sketch `arduino/coche-serial/coche-serial.ino`, que escucha el puerto serie a 9600 baudios y obedece órdenes de texto:

- `ADELANTE` — el motor gira en el sentido de avance.
- `ATRAS` — el motor gira en el sentido contrario.
- `PARADA` — el motor se detiene y la dirección se centra a 0.
- `VELOCIDAD <0-255>` — fija la velocidad: el sketch aplica ese valor con `analogWrite` en el Enable D3 del L293D.
- `DIRECCION <-100..100>` — fija la dirección progresiva: el sketch mapea el valor a 1100-1900 microsegundos del servo, con el centro en 1500.

### 5. Los actuadores

**Tracción.** El motor DC lo controlo con un driver L293D, un puente en H: un chip que permite girar el motor en ambos sentidos y pararlo. La velocidad la regulo con PWM (modulación por ancho de pulso: enciendo y apago la salida muy rápido y varío la proporción de tiempo encendido, con lo que cambia la velocidad efectiva del motor). En la web ese ajuste es el deslizador de 0 a 100 %, con la velocidad básica del 10 % al arrancar.

**Dirección.** El servo SG90 (~180°, el que tengo marcado; el de recorrido amplio de ~270° lo aparté) girará la dirección cuando monte el prototipo. Su posición es progresiva: sigue el valor de dirección de -100 a 100, que muevo poco a poco manteniendo pulsado el botón o la flecha, se queda donde está al soltar y se centra a 0 con la parada.

## Cableado del banco de pruebas

### Servo SG90 (dirección)

- Cable de señal → pin **D6** del Nano.
- Cable rojo → **5 V**.
- Cable marrón → **GND**.

### Driver L293D y motor DC (tracción)

- Pin 1 (Enable) → pin **D3** del Nano. Por aquí va el PWM que regula la velocidad (`analogWrite`).
- Pin 2 (IN1) → pin **D4** del Nano.
- Pin 7 (IN2) → pin **D5** del Nano. IN1 e IN2 deciden el sentido de giro.
- Pines 3 y 6 → los dos terminales del motor DC.
- Pin 8 y pin 16 → **5 V** (alimentación del motor y lógica del chip).
- Pines 4, 5, 12 y 13 → **GND**.

### Alimentación y masas

- El servo y el motor se alimentan desde la fuente de protoboard **Power MB V2**, usando el **raíl derecho** de la protoboard como raíl de 5 V. El **raíl izquierdo** lo dejo libre para los 3,3 V, para no mezclar alimentaciones.
- La masa es común a todo el banco: uno el GND del Nano, el GND de la fuente y las masas del L293D y del servo. Sin una referencia de masa compartida, las señales de control no serían fiables.
- El Nano se alimenta por su cable USB, que además lleva las órdenes serie desde el back-end.

## Notas de depuración

Cosas que ya me han pasado y dejo apuntadas para no repetirlas:

- **El servo palpitaba** en la prueba por separado. Lo resolví corrigiendo el pin de señal en el sketch para que coincidiera con el cable, y ajustando la alimentación para que el servo recibiera 5 V estables desde la fuente de protoboard, con la masa común. Lección: antes de sospechar del código, compruebo pin, cable y alimentación.
- **El servo responde OK por serie pero no se mueve**: hay que comprobar que el pin del sketch coincide con donde está el cable. Me pasó esta noche con D9 en el código y el cable en D6: la orden llegaba y el sketch contestaba bien, pero la señal salía por un pin sin nada conectado. La señal del servo va al pin D6 del Nano.
- **El back-end no puede abrir el puerto serie**: casi seguro que el Arduino IDE o su monitor serie sigue abierto y tiene el puerto ocupado. Lo cierro y vuelvo a arrancar el back-end.
- **El back-end arranca en modo simulación**: no ha encontrado el Arduino en ningún puerto. Reviso que el Nano esté conectado por USB y, si hace falta, fuerzo el puerto con `ARDUINO_PORT`.

## Cómo lo arranco todo

1. Subo el sketch `arduino/coche-serial/coche-serial.ino` al Nano 33 IoT con el Arduino IDE (placa Arduino Nano 33 IoT y su puerto).
2. Dejo el cableado como en la sección anterior y alimento el motor y el servo desde la fuente de protoboard.
3. Cierro el Arduino IDE o su monitor serie.
4. Arranco el back-end:

   ```powershell
   cd backend
   python app.py
   ```

5. Abro `http://127.0.0.1:5000` y controlo el banco de pruebas con los botones o el teclado: regulo la velocidad con el deslizador de 0 a 100 % y giro manteniendo pulsado el botón o la flecha de dirección; al soltar, la dirección se queda donde está, y con la parada se centra a 0.

## Qué falta

- Acoplar el motor al eje con piezas Lego.
- Montar el prototipo del coche con Lego, con el servo en la dirección.
- Poner la batería en el coche ya montado.
- Más adelante, un mando físico con joystick y potenciómetros.

Sin sensores, cámara ni IA por ahora: el sistema entiende solo las órdenes de movimiento, con la velocidad regulable y la dirección progresiva, y de momento eso es todo lo que quiero que haga.
