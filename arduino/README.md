# arduino — Banco de pruebas y sketch del coche

Esta carpeta contiene los sketches (programas) del Arduino Nano 33 IoT. Es la fase 3 del proyecto: el banco de pruebas está hecho en mesa, sin montar todavía el coche, y el sketch que obedece las órdenes de la web ya funciona de punta a punta. Lo he probado en mesa y funciona desde la web: adelante y atrás con la velocidad regulable y el servo girando progresivamente mientras mantengo pulsado el botón o la flecha de dirección.

Uso el Nano 33 IoT como cerebro del coche: recibe órdenes de texto por USB desde el back-end en Python y con ellas mueve el motor DC de tracción (a través del driver L293D) y el servo SG90 de dirección.

## Sketches de esta carpeta

Cada sketch vive en su propia carpeta, con el mismo nombre que el archivo `.ino`, que es como lo organiza el Arduino IDE:

- `prueba-servo/prueba-servo.ino` — prueba del servo SG90 por separado, para comprobar que gira y se coloca donde le pido. Con esta prueba distinguí los dos servos que tengo: uno de recorrido amplio (~270°), que aparté, y el SG90 clásico (~180°), que es el de la dirección y lo tengo marcado para no confundirlo.
- `prueba-motor/prueba-motor.ino` — prueba del motor DC con el driver L293D: gira en un sentido, gira en el otro, para y responde al PWM. El PWM (modulación por ancho de pulso) enciende y apaga la salida muy rápido; variando la proporción de tiempo encendido regulo la velocidad efectiva del motor.
- `prueba-conjunta/prueba-conjunta.ino` — prueba conjunta de servo y motor funcionando a la vez, para comprobar que la alimentación y el cableado aguantan los dos actuadores simultáneamente antes de fiarme del conjunto.
- `coche-serial/coche-serial.ino` — el sketch definitivo por ahora: escucha el puerto serie USB a 9600 baudios y obedece órdenes de texto, incluidas `VELOCIDAD <0-255>` y `DIRECCION <-100..100>`. Es el que subo al Nano cuando controlo el banco de pruebas desde la web.
- `README.md` — este archivo.

## Órdenes que entiende `coche-serial`

| Orden | Qué hace |
| --- | --- |
| `ADELANTE` | El motor gira en el sentido de avance. |
| `ATRAS` | El motor gira en el sentido contrario. |
| `PARADA` | El motor se detiene y la dirección se centra a 0. |
| `VELOCIDAD <0-255>` | Fija la velocidad: el sketch aplica ese valor con `analogWrite` en el Enable D3 del L293D. |
| `DIRECCION <-100..100>` | Fija la dirección progresiva: el sketch mapea el valor a 1100-1900 microsegundos del servo, con el centro en 1500. |

En la web regulo la velocidad con un deslizador de 0 a 100 % (la velocidad básica al arrancar es del 10 %) y la conversión de % a PWM la hace el back-end en `backend/arduino_serial.py`: 0 % equivale a PWM 70, que es el mínimo que vence el rozamiento del motor (por debajo de ~70 el motor se para), y 100 % equivale a PWM 255. El sketch sigue recibiendo `VELOCIDAD <0-255>`.

Para la dirección, en la web siguen los botones de izquierda y derecha, pero por dentro hay un valor de -100 a 100: manteniendo pulsado el botón o la flecha izquierda/derecha, el valor se mueve poco a poco hasta el límite; al soltar se queda donde está, y la parada lo centra a 0. El back-end acepta la orden `direccion` con su valor y el Arduino recibe `DIRECCION <-100..100>`. El valor se ve en la línea de estado de la web.

## Cableado del banco de pruebas

### Servo SG90 (dirección)

- Cable de señal → pin **D6** del Nano.
- Cable rojo → **5 V**.
- Cable marrón → **GND**.

### Driver L293D y motor DC (tracción)

El L293D es un puente en H: un chip que permite girar el motor en ambos sentidos y pararlo, con una entrada Enable por la que meto el PWM de velocidad:

- Pin 1 (Enable) → pin **D3** del Nano. Por aquí va el PWM que regula la velocidad (`analogWrite`).
- Pin 2 (IN1) → pin **D4** del Nano.
- Pin 7 (IN2) → pin **D5** del Nano. IN1 e IN2 deciden el sentido de giro.
- Pines 3 y 6 → los dos terminales del motor DC.
- Pin 8 y pin 16 → **5 V** (alimentación del motor y lógica del chip).
- Pines 4, 5, 12 y 13 → **GND**.

### Alimentación y masas

- El servo y el motor se alimentan desde la fuente de protoboard **Power MB V2**, usando el **raíl derecho** de la protoboard como raíl de 5 V.
- El **raíl izquierdo** de la protoboard lo dejo libre para los 3,3 V, para no mezclar alimentaciones.
- Uno el GND del Nano, el GND de la fuente y las masas del L293D y del servo: la masa es común a todo el banco. Si cada parte tuviera su masa separada, las señales de control no tendrían una referencia compartida y nada funcionaría de forma fiable.
- El Nano se alimenta por su cable USB, que además es el que lleva las órdenes serie desde el back-end.

## Cómo se sube un sketch

1. Conecto el Nano 33 IoT por USB.
2. Abro en el Arduino IDE el `.ino` que quiero subir, por ejemplo `coche-serial/coche-serial.ino`.
3. Selecciono la placa **Arduino Nano 33 IoT** y el puerto al que está conectado.
4. Pulso **Subir** y espero a que el IDE confirme que la subida ha terminado sin errores.

## Cómo se prueba

### Pruebas sueltas

Subo `prueba-servo`, `prueba-motor` o `prueba-conjunta` y compruebo en la mesa que el servo gira y se centra, que el motor gira en ambos sentidos, para y cambia de velocidad con el PWM, y que los dos juntos funcionan a la vez. Estas pruebas no necesitan la web ni el back-end.

### Prueba completa desde la web

1. Subo `coche-serial/coche-serial.ino` al Nano.
2. **Cierro el Arduino IDE**, o al menos su monitor serie: con el monitor abierto el puerto queda ocupado y el back-end no puede abrirlo.
3. Arranco el back-end (`cd backend` y `python app.py`) y abro `http://127.0.0.1:5000`.
4. Pulso los botones o uso el teclado y compruebo que el motor y el servo responden a las órdenes de la web: adelante y atrás con la velocidad regulable desde el deslizador de 0 a 100 %, y el servo girando progresivamente mientras mantengo pulsado el botón o la flecha de dirección. Al soltar, la dirección se queda donde está; con la parada se centra a 0. Ya lo he probado así en mesa y funciona desde la web.

## Depuración: el servo palpitaba

Al principio, en la prueba del servo, este palpitaba en vez de girar con limpieza. Lo resolví de dos maneras que dejo apuntadas para no repetir el rato que me llevó:

- Corregí el pin de señal en el sketch, para que coincidiera con el pin al que tenía conectado el cable.
- Ajusté la alimentación para que el servo recibiera 5 V estables desde la fuente de protoboard, con la masa común.

Con eso el servo pasó a girar y centrarse con normalidad. La lección que me llevo: antes de sospechar del código, compruebo que el pin del sketch y el cable sean el mismo, y que la alimentación sea la que el actuador espera.

## Depuración: el servo responde OK por serie pero no se mueve

Nota nueva de esta noche: si el servo responde OK por serie pero no se mueve, hay que comprobar que el pin del sketch coincide con donde está el cable. Me pasó con D9 en el código y el cable en D6: la orden llegaba y el sketch contestaba bien, pero la señal salía por un pin al que no había nada conectado. La señal del servo va al pin D6 del Nano.

## Estado y pendiente

Hecho: el banco de pruebas en mesa (servo, motor y prueba conjunta) y el sketch `coche-serial` obedeciendo las órdenes que le llegan desde la web a través del back-end, con la velocidad regulable y la dirección progresiva.

Pendiente:

- Acoplar el motor al eje con piezas Lego.
- Montar el prototipo del coche con Lego.
- Poner la batería en el coche ya montado.
- Más adelante, un mando físico.

Sin sensores, cámara ni IA por ahora.
