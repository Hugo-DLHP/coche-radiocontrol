# web — Página de control

Esta carpeta contiene la página desde la que controlo el coche. Es la fase 1 del proyecto y está hecha: tengo botones para cada orden, un deslizador de velocidad, control por teclado y la página pinta el estado que le devuelve el servidor, incluido el valor de dirección en la línea de estado.

La web por sí sola no mueve nada. Su trabajo es recoger lo que quiero hacer —adelante, atrás, girar a izquierda o derecha de forma progresiva, regular la velocidad o parar— y enviárselo al back-end en Python (carpeta `backend/`), que es quien valida la orden, la registra y se la pasa al Arduino por el puerto serie.

La velocidad la regulo con un deslizador visible de 0 a 100 %; la velocidad básica al arrancar es del 10 %. La web trabaja en %: la conversión a PWM la hace el back-end. Para la dirección siguen estando los botones de izquierda y derecha, pero por dentro hay un valor de dirección de -100 a 100: si mantengo pulsado el botón o la flecha izquierda/derecha, el valor se mueve poco a poco hasta el límite; al soltar se queda donde está, y la parada lo centra a 0.

## Archivos de esta carpeta

- `index.html` — la estructura de la página: el título, los botones de control, el deslizador de velocidad y la zona donde se muestra el estado. Es lo que el navegador dibuja.
- `style.css` — la presentación: colores, tamaños y cómo se colocan los botones, el deslizador y el estado en pantalla. No contiene lógica, solo aspecto.
- `app.js` — la lógica en JavaScript: escucha los clics y las pulsaciones mantenidas en los botones, las teclas y el deslizador de velocidad, envía las órdenes al servidor (la de dirección con su valor de -100 a 100) y pinta en la página el estado que el servidor responde.
- `README.md` — este archivo, donde explico qué hay aquí y cómo se prueba.

No uso ningún framework ni librería de JavaScript: es HTML, CSS y JavaScript a secas, porque para estas órdenes no necesito más y así entiendo todo lo que pasa.

## Cómo funciona

1. Pulso un botón o una tecla, mantengo pulsado el botón o la flecha de dirección, o muevo el deslizador de velocidad.
2. `app.js` envía la orden al back-end con un `POST /api/orden`. La dirección viaja como orden `direccion` con su valor (-100 a 100) y la velocidad en % (0 a 100).
3. El servidor valida la orden, actualiza su estado, la registra en SQLite, la reenvía al Arduino por el puerto serie (convirtiendo la velocidad de % a PWM en el back-end) y me devuelve el estado resultante en JSON.
4. La página pinta ese estado tal cual lo recibe, incluido el valor de dirección en la línea de estado. No se inventa el estado ni lo deduce de la tecla pulsada: si el servidor no responde, me muestra el error en vez de un estado falso.

Al cargar, la página también puede pedir el estado actual al servidor con `GET /api/estado`, para mostrar cómo está el coche sin tener que pulsar nada primero.

## Controles

| Acción | Botón | Tecla |
| --- | --- | --- |
| Adelante | Botón de adelante | Flecha ↑ |
| Atrás | Botón de atrás | Flecha ↓ |
| Izquierda (progresiva) | Mantener pulsado el botón de izquierda | Mantener pulsada la flecha ← |
| Derecha (progresiva) | Mantener pulsado el botón de derecha | Mantener pulsada la flecha → |
| Velocidad | Deslizador de 0 a 100 % (básica al arrancar: 10 %) | — |
| Parada (detiene el motor y centra la dirección a 0) | Botón de parada | Barra espaciadora |

Al mantener pulsado el botón o la flecha de dirección, el valor interno (-100 a 100) se mueve poco a poco hasta el límite; al soltar se queda donde está y se ve en la línea de estado. Las órdenes que viajan por el sistema son `ADELANTE`, `ATRAS` y `PARADA`, la velocidad en % que el back-end convierte a PWM (`VELOCIDAD <0-255>` hacia el Arduino) y la orden `direccion` con valor, que el Arduino recibe como `DIRECCION <-100..100>`.

## Cómo se prueba

La web no se abre como archivo suelto: la sirve el propio Flask, para que la página y la API estén en el mismo origen y no haya problemas de CORS.

1. Subo antes el sketch `arduino/coche-serial/coche-serial.ino` al Nano 33 IoT y **cierro el Arduino IDE** (con el monitor serie abierto, el puerto queda ocupado y el back-end no puede abrirlo).
2. Arranco el back-end:

   ```powershell
   cd backend
   python app.py
   ```

3. Abro `http://127.0.0.1:5000` en el navegador.
4. Compruebo que al pulsar los botones o las flechas el estado en pantalla cambia, que el deslizador regula la velocidad (con el 10 % básico al arrancar), que manteniendo pulsado el botón o la flecha de dirección el servo gira progresivamente y el valor se ve en la línea de estado, que al soltar la dirección se queda donde está y que la parada centra la dirección a 0. Ya lo he probado así en mesa, con el motor y el servo reales, y funciona desde la web: adelante y atrás con velocidad regulable y el servo girando progresivamente.

Si no tengo el Arduino conectado, el back-end arranca en modo simulación: la web responde igual y puedo ver el flujo completo sin hardware, aunque obviamente no se mueve nada.

## Estado y límites

La página está hecha y probada con el conjunto completo: web → Flask → puerto serie → Arduino, en mesa y funcionando. Su alcance es solo los controles de movimiento y el estado: no hay vídeo, ni datos de sensores, ni nada de IA por ahora.

Pendiente en el conjunto: acoplar el motor al eje con Lego, montar el prototipo con Lego, poner la batería en el coche montado y, más adelante, un mando físico.
