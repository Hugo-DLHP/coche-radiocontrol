# web — Página de control

Esta carpeta contiene la página desde la que controlo el coche. Es la fase 1 del proyecto y está hecha: tengo botones para cada orden, control por teclado y la página pinta el estado que le devuelve el servidor.

La web por sí sola no mueve nada. Su trabajo es recoger lo que quiero hacer —adelante, atrás, izquierda, derecha, centro o parada— y enviárselo al back-end en Python (carpeta `backend/`), que es quien valida la orden, la registra y se la pasa al Arduino por el puerto serie.

## Archivos de esta carpeta

- `index.html` — la estructura de la página: el título, los botones de control y la zona donde se muestra el estado. Es lo que el navegador dibuja.
- `style.css` — la presentación: colores, tamaños y cómo se colocan los botones y el estado en pantalla. No contiene lógica, solo aspecto.
- `app.js` — la lógica en JavaScript: escucha los clics en los botones y las teclas, envía la orden al servidor y pinta en la página el estado que el servidor responde.
- `README.md` — este archivo, donde explico qué hay aquí y cómo se prueba.

No uso ningún framework ni librería de JavaScript: es HTML, CSS y JavaScript a secas, porque para seis órdenes no necesito más y así entiendo todo lo que pasa.

## Cómo funciona

1. Pulso un botón o una tecla.
2. `app.js` envía la orden al back-end con un `POST /api/orden`.
3. El servidor valida la orden, actualiza su estado, la registra en SQLite, la reenvía al Arduino por serie y responde con el estado resultante.
4. La página pinta ese estado tal cual lo recibe. No se inventa el estado ni lo deduce de la tecla pulsada: si el servidor dice que el coche está parado, eso es lo que se ve. Esto me sirve para detectar problemas, porque lo que muestra la pantalla es la verdad del back-end.

Al cargar, la página también puede pedir el estado actual al servidor con `GET /api/estado`, para mostrar desde el principio cómo está el coche según el back-end.

## Controles

| Acción | Botón | Tecla |
| --- | --- | --- |
| Adelante | Botón de adelante | Flecha ↑ |
| Atrás | Botón de atrás | Flecha ↓ |
| Izquierda | Botón de izquierda | Flecha ← |
| Derecha | Botón de derecha | Flecha → |
| Centro (dirección recta) | Botón de centro | — |
| Parada | Botón de parada | Barra espaciadora |

Las órdenes que viajan por el sistema son siempre las mismas seis: `ADELANTE`, `ATRAS`, `PARADA`, `IZQUIERDA`, `DERECHA` y `CENTRO`. La web las usa tal cual al hablar con el back-end, y el back-end las reenvía al Arduino sin traducirlas, así que en toda la cadena se habla el mismo idioma.

## Cómo se prueba

La web no se abre como archivo suelto: la sirve el propio Flask, para que la página y la API estén en el mismo sitio y no haya problemas de origen.

1. Subo antes el sketch `arduino/coche-serial/coche-serial.ino` al Nano 33 IoT y **cierro el Arduino IDE y el monitor serie**, para que no ocupen el puerto USB.
2. Arranco el back-end:

```powershell
cd backend
py -m pip install -r requirements.txt
py app.py
```

3. Abro `http://127.0.0.1:5000` en el navegador.
4. Pulso los botones o las flechas y compruebo dos cosas: que el estado pintado en la página cambia según la orden, y que en la mesa el motor gira o para y el servo se mueve a izquierda, derecha o centro.

Ya he hecho esta prueba de punta a punta y funciona: desde los botones de esta web muevo el motor y el servo del banco de pruebas.

## Estado y límites

- Hecho: botones, teclado (flechas y espacio para parar) y estado pintado desde el servidor.
- La web no habla directamente con el Arduino ni con la base de datos; todo pasa por Flask.
- Por ahora no hay cámara, sensores ni ningún dato de telemetría en pantalla: solo las seis órdenes y el estado. Eso queda fuera del alcance actual.
- Más adelante tengo pensado un mando físico con joystick y potenciómetros, pero esta web seguirá siendo la forma de controlar el coche desde el navegador.
