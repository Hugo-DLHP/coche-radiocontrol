# Timeline del proyecto

Aquí llevo el estado real del proyecto por fases, actualizado a 20 de diciembre de 2026. Marco como hecho solo lo que he probado; lo demás queda como pendiente, sin maquillarlo.

El alcance actual es solo mover el coche: adelante, atrás, izquierda, derecha, centro y parada. Sin sensores, sin cámara y sin IA por ahora.

## Resumen

| Fase | Qué es | Estado |
| --- | --- | --- |
| 1 | Web de control (HTML/CSS/JS) | ✅ Hecha |
| 2 | Back-end en Python con Flask y SQLite | ✅ Hecha |
| 3 | Banco de pruebas con Arduino Nano 33 IoT en mesa | ✅ Hecha en mesa |
| — | Enlace web → Flask → serie → Arduino | ✅ Probado y funcionando |
| 4 | Acople motor-eje Lego y prototipo Lego montado | ⏳ Pendiente |
| 5 | Alimentación a batería en el coche montado | ⏳ Pendiente |
| 6 | Mando físico con joystick y potenciómetros | ⏳ Más adelante |
| — | Sensores, cámara e IA | 🚫 Fuera de alcance por ahora |

## Fase 1 — Web de control ✅ Hecha

He construido la página de control en HTML, CSS y JavaScript, sin frameworks:

- Botones para adelante, atrás, izquierda, derecha, centro y parada.
- Control por teclado: flechas para las direcciones y barra espaciadora para la parada.
- La página pinta el estado que le devuelve el servidor, no uno deducido de la tecla pulsada, así que lo que veo es el estado real del back-end.

Detalle en `web/README.md`.

## Fase 2 — Back-end en Python con Flask ✅ Hecha

He construido el servidor en Python con Flask, con una estructura tipo MVC (rutas como controladores, `estado.py` como modelo y la web como vista):

- Flask sirve la web en `http://127.0.0.1:5000`.
- `POST /api/orden` recibe y valida las órdenes; solo acepto las seis conocidas.
- `GET /api/estado` devuelve el estado actual del coche según el servidor.
- Registro de órdenes en SQLite (`backend/registro.py`, consultable con `GET /api/registro`); `coche.db` es un archivo local y no se sube al repositorio.
- Enlace serie con el Arduino en `backend/arduino_serial.py`, con pyserial: busca el puerto del Arduino o usa el de la variable `ARDUINO_PORT`. `requirements.txt` lleva `flask` y `pyserial`.

Detalle en `backend/README.md`.

## Fase 3 — Banco de pruebas con Arduino ✅ Hecha en mesa

He probado el hardware en la mesa, sin montar todavía el coche:

- Servo SG90 probado por separado (`arduino/prueba-servo`). Uno de recorrido amplio (~270°) lo aparté; el de dirección es el SG90 clásico (~180°) y está marcado.
- Motor DC con driver L293D probado (`arduino/prueba-motor`): ambos sentidos, parada y PWM.
- Prueba conjunta de servo y motor a la vez (`arduino/prueba-conjunta`).
- Sketch `arduino/coche-serial`: obedece órdenes de texto por USB a 9600 baudios — `ADELANTE`, `ATRAS`, `PARADA`, `IZQUIERDA`, `DERECHA` y `CENTRO`.

En esta fase aprendí una lección que dejo anotada: el servo palpitaba y se bloqueaba porque la masa común del Nano estaba desconectada del raíl de la protoboard; al conectarla, funcionó bien.

Detalle y cableado en `arduino/README.md` y en `docs/funcionamiento.md`.

## Enlace completo ✅ Probado y funcionando

He probado la cadena entera desde los botones de la web: web → Flask → SQLite y puerto serie → Arduino → L293D/motor y servo. Funciona en mesa. Para que funcione, tengo que cerrar el Arduino IDE y el monitor serie antes de arrancar Flask, porque si no ocupan el puerto USB.

## Fase 4 — Prototipo Lego ⏳ Pendiente

Es mi siguiente paso y todavía no está hecho:

- Acoplar el motor al eje Lego, probándolo primero en mesa.
- Montar el prototipo Lego con tracción trasera (motor DC) y dirección por servo. Como base de piezas tengo pensado el Lego Technic Lamborghini Huracán Tecnica 42161, además de una bolsa de Lego.

Hasta que no esté montado, sigo trabajando con el banco de pruebas en mesa.

## Fase 5 — Alimentación a batería ⏳ Pendiente

Cuando el coche esté montado, quiero alimentarlo con batería en lugar de depender del USB para el Nano y de la fuente Power MB V2 para servo y motor. Todavía no lo he hecho.

## Fase 6 — Mando físico ⏳ Más adelante

Más adelante quiero un mando físico con joystick y potenciómetros como alternativa a la web. Está pensado, pero no empezado.

## Fuera de alcance por ahora 🚫

Sensores, cámara e IA quedan fuera del alcance actual. Primero quiero que el coche se mueva bien con las seis órdenes básicas; si algún día amplío el proyecto, lo reflejaré aquí.
