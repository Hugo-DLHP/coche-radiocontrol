# Coche radiocontrol

Estoy construyendo un coche radiocontrol por fases. Lo controlo desde una página web: pulso un botón (o una tecla), un back-end en Python recibe la orden y se la pasa por USB a un Arduino Nano 33 IoT, que mueve el motor de tracción y el servo de dirección.

Última actualización de esta documentación: 20 de diciembre de 2026. Reflejo solo el avance real hasta hoy; lo que todavía no he hecho aparece como pendiente.

## Alcance actual

El alcance de ahora es solo mover el coche:

- **Adelante** y **atrás**, con un motor DC pequeño.
- **Izquierda**, **derecha** y **centro**, con un servo SG90 que girará la dirección.
- **Parada**, para detener el motor.

Sin sensores, sin cámara y sin IA por ahora. Si el proyecto crece, ya se irá viendo; de momento quiero que lo básico funcione bien y entender cada parte.

## Estado por fases

### Fase 1 — Web de control: hecha ✅

Tengo una web en HTML, CSS y JavaScript con botones para cada orden y control por teclado: las flechas para adelante, atrás, izquierda y derecha, y la barra espaciadora para la parada. La página pinta el estado que le devuelve el servidor, no uno que se invente ella, así que lo que veo en pantalla es lo que el back-end tiene registrado.

### Fase 2 — Back-end en Python con Flask: hecha ✅

El back-end, en Python con Flask, sirve la propia web en `http://127.0.0.1:5000`, valida las órdenes que llegan, guarda el estado actual y registra cada orden en una base de datos SQLite. Está organizado con una estructura tipo MVC: las rutas hacen de controladores, `estado.py` es el modelo y la web es la vista.

### Fase 3 — Banco de pruebas con Arduino: hecha en mesa ✅

He probado el hardware en la mesa, sin montar todavía el coche:

- El servo SG90, por separado. Uno de recorrido amplio (~270°) lo aparté; el que uso para la dirección es un SG90 clásico (~180°) y lo tengo marcado para no confundirlo.
- El motor DC con el driver L293D: gira en ambos sentidos, para y responde al PWM (la señal que regula la velocidad variando el ancho del pulso).
- Una prueba conjunta de servo y motor funcionando a la vez.
- El sketch `coche-serial`, que obedece órdenes de texto por USB a 9600 baudios: `ADELANTE`, `ATRAS`, `PARADA`, `IZQUIERDA`, `DERECHA` y `CENTRO`.

### Enlace completo web → Flask → serie → Arduino: probado y funcionando ✅

Ya he probado la cadena entera desde los botones de la web: la orden llega a Flask, Flask la valida, la registra en SQLite y la envía por el puerto serie al Arduino, que mueve el motor o el servo. Es decir, en mesa ya controlo el motor y el servo desde el navegador.

### Pendiente ⏳

- Acoplar el motor al eje Lego, probándolo primero en mesa.
- Montar el prototipo Lego: tracción trasera con el motor DC y dirección con el servo.
- Alimentar el coche montado con batería, en lugar de la fuente de la protoboard y el USB.
- Más adelante, un mando físico con joystick y potenciómetros.
- Sensores, cámara e IA quedan fuera de alcance por ahora.

## Arquitectura

```text
Botón o tecla en la web (web/)
        │  POST /api/orden
        ▼
Flask (backend/) ── valida la orden y actualiza el estado
        ├──► SQLite: registro de órdenes (backend/registro.py)
        └──► Puerto serie USB (backend/arduino_serial.py, pyserial)
                        │  ADELANTE / ATRAS / PARADA / IZQUIERDA / DERECHA / CENTRO
                        ▼
                Arduino Nano 33 IoT (arduino/coche-serial)
                        ├──► L293D ──► motor DC (tracción)
                        └──► Servo SG90 (dirección)
```

La web no habla nunca directamente con el Arduino: todo pasa por Flask. Así, el back-end es el único sitio que valida las órdenes, guarda el estado y escribe en el puerto serie.

## Cómo está organizado el repositorio

- `web/` — la página de control (HTML, CSS y JavaScript). En su README explico cada archivo y cómo se prueba.
- `backend/` — el servidor Flask: rutas, estado, registro en SQLite y enlace serie con el Arduino.
- `arduino/` — los sketches del Nano 33 IoT: las pruebas de servo, motor y conjunta, y el sketch definitivo `coche-serial`.
- `docs/` — la [timeline](docs/timeline.md) con el estado de cada fase y [cómo funciona](docs/funcionamiento.md) todo el sistema, con el cableado y las notas de depuración.

## Material que uso

- Arduino Nano 33 IoT.
- Motor DC pequeño para la tracción.
- Driver L293D para controlar el motor (el Arduino no puede alimentar el motor directamente).
- Servos SG90 para la dirección (el de ~180° marcado; el de ~270° está apartado).
- Protoboard y fuente de protoboard Power MB V2 para alimentar servo y motor en mesa.
- Lego Technic: tengo pensado usar como base de piezas el Lamborghini Huracán Tecnica 42161, además de una bolsa de Lego.

## Cómo arrancar

1. Subo el sketch `arduino/coche-serial/coche-serial.ino` al Nano 33 IoT desde el Arduino IDE.
2. **Cierro el Arduino IDE y el monitor serie.** Es importante: si el IDE tiene abierto el puerto USB, Flask no podrá abrirlo y el enlace serie fallará.
3. Conecto el Nano por USB y alimento servo y motor desde el raíl de 5 V de la Power MB V2 (ver el cableado en [docs/funcionamiento.md](docs/funcionamiento.md)).
4. Instalo las dependencias y arranco el servidor:

```powershell
cd backend
py -m pip install -r requirements.txt
py app.py
```

5. Abro `http://127.0.0.1:5000` en el navegador y controlo el motor y el servo con los botones o con las flechas y la barra espaciadora.

## Siguiente paso

Mi siguiente paso es el acople del motor al eje Lego en mesa y, después, montar el prototipo Lego con tracción trasera y dirección por servo. Hasta que eso no esté montado, sigo trabajando en mesa con el banco de pruebas, que ya funciona de punta a punta.
