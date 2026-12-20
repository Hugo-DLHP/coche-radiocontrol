# backend — Servidor en Python con Flask

Esta carpeta contiene el back-end del coche: un servidor en Python con Flask. Es la fase 2 del proyecto y está hecha, incluido el enlace por puerto serie con el Arduino, que ya he probado en mesa y funcionando desde la web: adelante y atrás con la velocidad regulable y el servo girando progresivamente mientras mantengo pulsado el botón o la flecha de dirección.

El back-end es el centro del sistema. La web no habla con el Arduino ni con la base de datos: todo pasa por aquí. Flask sirve la página de control, valida cada orden, mantiene el estado actual, registra las órdenes en SQLite y reenvía la orden válida al Arduino por USB.

## Archivos de esta carpeta

- `app.py` — el punto de entrada y las rutas de Flask. Sirve la web de la carpeta `web/` y define la API. En la estructura tipo MVC que uso, las rutas hacen de controladores: reciben la petición, piden lo que haga falta al modelo y responden.
- `estado.py` — el modelo: guarda el estado actual del coche (qué está haciendo según la última orden válida, la velocidad en % y el valor de dirección de -100 a 100) y las órdenes que son válidas. La web pinta este estado, incluido el valor de dirección en la línea de estado, así que lo que se ve en pantalla es lo que el servidor tiene registrado.
- `registro.py` — el registro de órdenes en SQLite: cada orden que acepto queda guardada en la base de datos local `coche.db`, para poder revisar después qué se ha enviado y en qué orden.
- `arduino_serial.py` — el enlace serie con el Arduino, usando la librería pyserial. Busca el puerto en el que está el Nano 33 IoT y le escribe la orden como texto; si quiero forzar un puerto concreto, puedo indicarlo con la variable de entorno `ARDUINO_PORT`. Aquí hago también la conversión de la velocidad de % a PWM: 0 % equivale a PWM 70, que es el mínimo que vence el rozamiento del motor (por debajo de ~70 el motor se para), y 100 % equivale a PWM 255. El sketch sigue recibiendo `VELOCIDAD <0-255>` y aplica ese valor con `analogWrite` en el Enable D3 del L293D. La dirección la acepto como orden `direccion` con su valor (-100 a 100) y la envío al Arduino como `DIRECCION <-100..100>`.
- `requirements.txt` — las dependencias de Python que hay que instalar: `flask` y `pyserial`.
- `coche.db` — la base de datos SQLite que se genera en local al usar el registro. Es un archivo local de trabajo, no parte del código.
- `README.md` — este archivo.

La estructura es tipo MVC: las rutas de `app.py` son los controladores, `estado.py` es el modelo y la carpeta `web/` es la vista.

## API

El servidor escucha en `http://127.0.0.1:5000` y ofrece:

| Ruta | Método | Qué hace |
| --- | --- | --- |
| `/` | GET | Sirve la web de control de la carpeta `web/`. |
| `/api/orden` | POST | Recibe una orden, la valida y, si es correcta, actualiza el estado, la registra en SQLite y la reenvía al Arduino por serie. |
| `/api/estado` | GET | Devuelve el estado actual del coche según el servidor; es lo que la web pinta en pantalla. |
| `/api/registro` | GET | Devuelve el registro de órdenes guardadas en SQLite. |

Las órdenes válidas son `ADELANTE`, `ATRAS` y `PARADA`, la velocidad en % desde el deslizador de la web (de 0 a 100 %, con la velocidad básica del 10 % al arrancar) y la orden `direccion` con su valor de -100 a 100. La dirección es progresiva: en la web mantengo pulsado el botón o la flecha izquierda/derecha y el valor se mueve poco a poco hasta el límite; al soltar se queda donde está, y la parada lo centra a 0. Son las mismas órdenes que entiende el sketch del Arduino; al Arduino le llegan como `ADELANTE`, `ATRAS`, `PARADA`, `VELOCIDAD <0-255>` (ya convertida de % a PWM) y `DIRECCION <-100..100>`. Si llega algo que no está en la lista, lo rechazo en vez de pasárselo al Arduino tal cual.

## Cómo fluye una orden

1. La web envía un `POST /api/orden` con la orden pulsada, la velocidad en % o la orden `direccion` con su valor.
2. Flask la valida contra la lista de órdenes permitidas.
3. Si es válida, actualizo el estado en `estado.py`.
4. Registro la orden en SQLite con `registro.py`.
5. `arduino_serial.py` escribe la orden por el puerto serie USB (9600 baudios) al Nano 33 IoT, convirtiendo antes la velocidad de % a PWM (0 % = PWM 70, 100 % = PWM 255), y el Arduino mueve el motor o el servo. El motor va con el L293D: Enable D3 con PWM, IN1 D4 e IN2 D5; la señal del servo va al pin D6 del Nano.
6. Flask responde a la web con el estado resultante y la página lo pinta, incluido el valor de dirección en la línea de estado.

## Modo simulación

Si al arrancar no encuentro el Arduino en ningún puerto, el servidor entra en modo simulación: valida, actualiza el estado y registra las órdenes igual, pero no las escribe a ningún hardware. Así puedo probar la web y el back-end sin tener el coche conectado, y queda claro en los mensajes que estoy simulando y no moviendo nada de verdad.

## Preparar el entorno

1. Creo y activo un entorno virtual (en Windows, con PowerShell):

   ```powershell
   cd backend
   python -m venv venv
   .\venv\Scripts\Activate.ps1
   ```

2. Instalo las dependencias:

   ```powershell
   pip install -r requirements.txt
   ```

3. Subo el sketch `arduino/coche-serial/coche-serial.ino` al Nano 33 IoT, dejo el cableado como explico en [`../docs/funcionamiento.md`](../docs/funcionamiento.md) (servo con la señal en D6; motor con Enable D3, IN1 D4 e IN2 D5) y **cierro el Arduino IDE** o al menos su monitor serie. Esto es importante: si el monitor serie queda abierto, ocupa el puerto y el back-end no puede abrirlo.

## Arrancar y probar

1. Con el Arduino conectado por USB y el IDE cerrado, arranco el servidor:

   ```powershell
   cd backend
   python app.py
   ```

2. Abro `http://127.0.0.1:5000` en el navegador.
3. Pulso los botones (o las flechas y la barra espaciadora) y compruebo que la web muestra el estado que devuelve el servidor y que el motor y el servo responden en la mesa: adelante y atrás con la velocidad regulable desde el deslizador de 0 a 100 %, y el servo girando progresivamente mientras mantengo pulsado el botón o la flecha de dirección, con el valor (-100 a 100) visible en la línea de estado. Al soltar, la dirección se queda donde está; con la parada se centra a 0.
4. Si quiero ver qué órdenes han quedado registradas, consulto `GET /api/registro`.

Nota de depuración: si el servo responde OK por serie pero no se mueve, compruebo que el pin del sketch coincide con donde está el cable (me pasó con D9 en el código y el cable en D6).

## Estado y límites

El back-end está hecho y probado con el enlace completo hasta el Arduino en mesa, funcionando desde la web. Su alcance es solo las órdenes de movimiento, con la velocidad regulable y la dirección progresiva: no hay sensores, ni cámara, ni IA por ahora.

Pendiente en el conjunto: acoplar el motor al eje con Lego, montar el prototipo con Lego, poner la batería en el coche montado y, más adelante, un mando físico.
