# backend — Servidor en Python con Flask

Esta carpeta contiene el back-end del coche: un servidor en Python con Flask. Es la fase 2 del proyecto y está hecha, incluido el enlace por puerto serie con el Arduino, que ya he probado funcionando desde los botones de la web.

El back-end es el centro del sistema. La web no habla con el Arduino ni con la base de datos: todo pasa por aquí. Flask sirve la página de control, valida cada orden, mantiene el estado actual, registra las órdenes en SQLite y reenvía la orden válida al Arduino por USB.

## Archivos de esta carpeta

- `app.py` — el punto de entrada y las rutas de Flask. Sirve la web de la carpeta `web/` y define la API. En la estructura tipo MVC que uso, las rutas hacen de controladores: reciben la petición, piden lo que haga falta al modelo y responden.
- `estado.py` — el modelo: guarda el estado actual del coche (qué está haciendo según la última orden válida) y las órdenes que son válidas. La web pinta este estado, así que lo que se ve en pantalla es lo que el servidor tiene registrado.
- `registro.py` — el registro de órdenes en SQLite: cada orden que acepto queda guardada en la base de datos local `coche.db`, para poder revisar después qué se ha enviado y en qué orden.
- `arduino_serial.py` — el enlace serie con el Arduino, usando la librería pyserial. Busca el puerto en el que está el Nano 33 IoT y le escribe la orden como texto; si quiero forzar un puerto concreto, puedo indicarlo con la variable de entorno `ARDUINO_PORT`.
- `requirements.txt` — las dependencias de Python que hay que instalar: `flask` y `pyserial`.
- `coche.db` — la base de datos SQLite que se genera en local al usar el registro. Es un archivo local de mi máquina y no se sube al repositorio.
- `README.md` — este archivo.

La estructura es tipo MVC: las rutas de `app.py` son los controladores, `estado.py` es el modelo y la carpeta `web/` es la vista. Es la misma idea que en un MVC clásico, pero en ligero, sin framework grande, porque el proyecto es pequeño.

## API

El servidor escucha en `http://127.0.0.1:5000` y ofrece:

| Ruta | Método | Qué hace |
| --- | --- | --- |
| `/` | GET | Sirve la web de control de la carpeta `web/`. |
| `/api/orden` | POST | Recibe una orden, la valida y, si es correcta, actualiza el estado, la registra en SQLite y la envía al Arduino por serie. Si la orden no es válida, la rechaza y no llega ni al estado ni al Arduino. |
| `/api/estado` | GET | Devuelve el estado actual del coche según el servidor; es lo que la web pinta en pantalla. |
| `/api/registro` | GET | Devuelve el registro de órdenes guardadas en SQLite. |

Las únicas órdenes válidas son seis: `ADELANTE`, `ATRAS`, `PARADA`, `IZQUIERDA`, `DERECHA` y `CENTRO`. Son las mismas palabras que entiende el sketch `coche-serial` del Arduino, así que el back-end las reenvía tal cual por el puerto serie, sin traducirlas.

## Cómo fluye una orden

1. La web envía un `POST /api/orden` con la orden pulsada.
2. Flask la valida contra la lista de órdenes permitidas.
3. Si es válida, actualizo el estado en `estado.py`.
4. Registro la orden en SQLite con `registro.py`.
5. `arduino_serial.py` escribe la orden por el puerto serie USB (9600 baudios) al Nano 33 IoT, que mueve el motor o el servo.
6. Flask responde a la web con el estado resultante y la página lo pinta.

## Cómo arrancar y probar

Antes de arrancar, preparo el Arduino:

1. Subo el sketch `arduino/coche-serial/coche-serial.ino` al Nano 33 IoT desde el Arduino IDE.
2. **Cierro el Arduino IDE y el monitor serie.** Esto es importante: el puerto USB solo lo puede tener abierto un programa a la vez. Si el IDE o su monitor serie siguen abiertos, Flask no podrá abrir el puerto y el enlace serie fallará.
3. Dejo el Nano conectado por USB, con servo y motor alimentados desde la fuente de la protoboard (el cableado está en `docs/funcionamiento.md`).

Después arranco el servidor:

```powershell
cd backend
py -m pip install -r requirements.txt
py app.py
```

Y abro `http://127.0.0.1:5000` en el navegador. Para probarlo:

- Pulso los botones (o las flechas y la barra espaciadora) y compruebo que el estado en pantalla cambia y que el motor y el servo responden en la mesa. Esta prueba de punta a punta ya la he hecho y funciona.
- Consulto `GET /api/estado` para ver el estado que guarda el servidor.
- Consulto `GET /api/registro` para ver las órdenes que han quedado registradas en SQLite.

Si el Arduino no aparece en el puerto esperado, puedo fijarlo a mano con la variable de entorno `ARDUINO_PORT` antes de arrancar; si no la defino, `arduino_serial.py` busca el puerto del Arduino automáticamente.

## Estado y límites

- Hecho: Flask sirve la web, valida órdenes, expone el estado, registra en SQLite y envía la orden al Arduino por serie. Probado desde los botones.
- El servidor corre en local (`127.0.0.1:5000`): es para controlar el coche desde mi propio ordenador, no un servicio publicado en internet.
- Por ahora no hay usuarios, ni sensores, ni cámara, ni IA: solo las seis órdenes de movimiento. Eso queda fuera del alcance actual.
- Pendiente en el proyecto (fuera de esta carpeta): montar el prototipo Lego y alimentarlo con batería; el back-end no necesita cambios para eso, porque seguirá hablando con el Arduino por serie igual que ahora.
