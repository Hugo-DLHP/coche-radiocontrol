# Timeline del proyecto

Aquí llevo el estado real del proyecto por fases, actualizado a la noche del 20 de diciembre de 2026. Marco como hecho solo lo que he probado; lo demás queda como pendiente, sin maquillarlo.

El alcance actual es solo mover el coche: adelante y atrás con la velocidad regulable, dirección progresiva a izquierda y derecha, y parada que centra la dirección a 0. Sin sensores, sin cámara y sin IA por ahora.

## Resumen

| Fase | Qué es | Estado |
| --- | --- | --- |
| 1 | Web de control (HTML/CSS/JS) | ✅ Hecha |
| 2 | Back-end en Python con Flask y SQLite | ✅ Hecha |
| 3 | Banco de pruebas con Arduino Nano 33 IoT en mesa | ✅ Hecha en mesa |
| — | Enlace web → Flask → serie → Arduino | ✅ Probado y funcionando |
| — | Velocidad regulable y dirección progresiva (noche del 2026-12-20) | ✅ Probado en mesa |
| 4 | Acople motor-eje Lego y prototipo Lego montado | ⏳ Pendiente |
| 5 | Alimentación a batería en el coche montado | ⏳ Pendiente |
| 6 | Mando físico con joystick y potenciómetros | ⏳ Más adelante |
| — | Sensores, cámara e IA | 🚫 Fuera de alcance por ahora |

## Fase 1 — Web de control ✅ Hecha

He construido la página de control en HTML, CSS y JavaScript, sin frameworks:

- Botones para adelante, atrás, izquierda, derecha y parada, y un deslizador visible de velocidad de 0 a 100 % (la velocidad básica al arrancar es del 10 %).
- Control por teclado: flechas para las direcciones y barra espaciadora para la parada.
- Dirección progresiva: en la web siguen los botones de izquierda y derecha, pero por dentro hay un valor de dirección de -100 a 100. Manteniendo pulsado el botón o la flecha izquierda/derecha, el valor se mueve poco a poco hasta el límite; al soltar se queda donde está, y la parada lo centra a 0.
- La página pinta el estado que le devuelve el servidor, no uno deducido de la tecla pulsada, así que lo que veo es el estado real registrado por el back-end, incluido el valor de dirección en la línea de estado.

Detalle en `web/README.md`.

## Fase 2 — Back-end en Python con Flask ✅ Hecha

He construido el servidor en Python con Flask, con una estructura tipo MVC (rutas como controladores, `estado.py` como modelo y la carpeta `web/` como vista):

- Flask sirve la web en `http://127.0.0.1:5000`.
- `POST /api/orden` recibe y valida las órdenes, incluida la orden `direccion` con su valor (-100 a 100) y la velocidad en %.
- `GET /api/estado` devuelve el estado actual del coche según el servidor.
- Registro de órdenes en SQLite (`backend/registro.py`, consultable con `GET /api/registro`); `coche.db` es el archivo local de la base de datos.
- Enlace serie con el Arduino en `backend/arduino_serial.py`, con pyserial: busca el puerto del Arduino, escribe la orden a 9600 baudios y, si no encuentra el Arduino, entra en modo simulación. En `backend/arduino_serial.py` hago la conversión de la velocidad de % a PWM: 0 % equivale a PWM 70, que es el mínimo que vence el rozamiento del motor (por debajo de ~70 el motor se para), y 100 % equivale a PWM 255.

Detalle en `backend/README.md`.

## Fase 3 — Banco de pruebas con Arduino ✅ Hecha en mesa

He probado el hardware en la mesa, sin montar todavía el coche:

- Servo SG90 probado por separado (`arduino/prueba-servo`). Uno de recorrido amplio (~270°) lo aparté; el que uso en la dirección es el SG90 normal de ~180°, marcado para no confundirlo. La señal del servo va al pin D6 del Nano.
- Motor DC con driver L293D probado (`arduino/prueba-motor`): ambos sentidos, parada y PWM. Cableado: Enable en D3 con PWM, IN1 en D4 e IN2 en D5.
- Prueba conjunta de servo y motor a la vez (`arduino/prueba-conjunta`).
- Sketch `coche-serial` que obedece órdenes de texto por USB a 9600 baudios: `ADELANTE`, `ATRAS`, `PARADA`, `VELOCIDAD <0-255>` y `DIRECCION <-100..100>`. El sketch sigue recibiendo `VELOCIDAD <0-255>` y aplica ese valor con `analogWrite` en el Enable D3 del L293D; `DIRECCION <-100..100>` se mapea a 1100-1900 microsegundos del servo, con el centro en 1500.
- Alimentación desde la fuente de protoboard Power MB V2 (raíl derecho a 5 V, raíl izquierdo libre para 3,3 V), masa común entre Nano, fuente, L293D y servo, y el Nano alimentado por USB.
- Depuración: el servo palpitaba al principio; lo resolví corrigiendo el pin de señal en el sketch y ajustando la alimentación a 5 V estables con masa común. Y una nota nueva de esta noche: si el servo responde OK por serie pero no se mueve, hay que comprobar que el pin del sketch coincide con donde está el cable (me pasó con D9 en el código y el cable en D6).

Detalle en `arduino/README.md` y en `docs/funcionamiento.md`.

## Enlace completo web → Flask → serie → Arduino ✅ Probado y funcionando

He probado la cadena entera desde la web: pulso un botón o una tecla, la orden llega a Flask, Flask la valida, la registra y la escribe por el puerto serie, y el Arduino mueve el motor o el servo. Ya lo tengo probado en mesa y funcionando desde la web: adelante y atrás con la velocidad regulable con el deslizador, y el servo girando progresivamente mientras mantengo pulsado el botón o la flecha de dirección.

## 20 de diciembre de 2026 (noche) — Velocidad regulable y dirección progresiva ✅

Esta noche he dejado el control así:

- Deslizador visible en la web de 0 a 100 %, con la velocidad básica del 10 % al arrancar. La conversión %→PWM la hace el back-end en `backend/arduino_serial.py`: 0 % = PWM 70 (mínimo que vence el rozamiento del motor; por debajo de ~70 el motor se para) y 100 % = PWM 255. El sketch sigue recibiendo `VELOCIDAD <0-255>` y aplica `analogWrite` en el Enable D3 del L293D.
- Dirección progresiva de -100 a 100: manteniendo pulsado el botón o la flecha izquierda/derecha el valor se mueve poco a poco hasta el límite, al soltar se queda donde está y la parada lo centra a 0. El back-end acepta la orden `direccion` con valor, el Arduino recibe `DIRECCION <-100..100>` y lo mapea a 1100-1900 microsegundos del servo (centro 1500). El valor se ve en la línea de estado de la web.
- Corrección de cableado: la señal del servo va al pin D6 del Nano. Motor: Enable D3 PWM, IN1 D4, IN2 D5.
- Probado en mesa y funcionando desde la web.

## Fase 4 — Acople motor-eje Lego y prototipo Lego ⏳ Pendiente

Es mi siguiente paso: acoplar el motor al eje con piezas Lego, montar el prototipo del coche con Lego y colocar el servo en la dirección. Hasta que no lo monte, el proyecto sigue siendo un banco de pruebas en mesa.

## Fase 5 — Alimentación a batería ⏳ Pendiente

Cuando el prototipo esté montado, pondré la batería en el coche para que no dependa de la fuente de mesa ni del cable USB de alimentación.

## Fase 6 — Mando físico ⏳ Más adelante

Más adelante quiero un mando físico con joystick y potenciómetros para conducir sin depender de la web.

## Fuera de alcance por ahora 🚫

Sensores, cámara e IA quedan fuera por ahora. De momento me centro en que el control básico —adelante, atrás, velocidad regulable, dirección progresiva y parada— funcione bien y en entender cada pieza del sistema.
