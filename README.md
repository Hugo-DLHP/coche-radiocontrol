# Coche radiocontrol

Estoy construyendo un coche radiocontrol por fases. Lo controlo desde una página web: pulso un botón (o una tecla), un back-end en Python recibe la orden y se la pasa por USB a un Arduino Nano 33 IoT, que mueve el motor de tracción y el servo de dirección.

Última actualización de esta documentación: noche del 20 de diciembre de 2026. Reflejo solo el avance real hasta hoy; lo que todavía no he hecho aparece como pendiente.

## Alcance actual

El alcance de ahora es solo mover el coche:

- **Adelante** y **atrás**, con un motor DC pequeño y la velocidad regulable desde un deslizador de 0 a 100 % en la web (la velocidad básica al arrancar es del 10 %).
- **Dirección progresiva** con un servo SG90 que girará la dirección: en la web siguen los botones de izquierda y derecha, pero por dentro hay un valor de dirección de -100 a 100. Si mantengo pulsado el botón o la flecha izquierda/derecha, el valor se mueve poco a poco hasta el límite; al soltar se queda donde está.
- **Parada**, para detener el motor y centrar la dirección a 0.

Sin sensores, sin cámara y sin IA por ahora. Si el proyecto crece, ya se irá viendo; de momento quiero que lo básico funcione bien y entender cada parte.

## Estado por fases

### Fase 1 — Web de control: hecha ✅

Tengo una web en HTML, CSS y JavaScript con botones para cada orden y control por teclado: las flechas para moverme y la barra espaciadora para parar. La página muestra el estado de la última orden enviada, incluido el valor de dirección en la línea de estado.

La velocidad la regulo con un deslizador visible de 0 a 100 %; la velocidad básica al arrancar es del 10 %. Para girar mantengo pulsado el botón o la flecha de izquierda/derecha y el valor de dirección (-100 a 100) se mueve poco a poco hasta el límite; al soltar se queda donde está, y la parada lo centra a 0.

### Fase 2 — Back-end en Python con Flask: hecha ✅

El back-end, en Python con Flask, sirve la propia web en `http://127.0.0.1:5000`, valida las órdenes que llegan y las reenvía al Arduino por el puerto serie USB (9600 baudios). Si el Arduino no está conectado, trabajo en modo simulación y las órdenes se registran sin enviarse a ningún hardware, así puedo probar la web y el back-end sin el coche.

La conversión de la velocidad de % a PWM la hace el back-end en `backend/arduino_serial.py`: 0 % equivale a PWM 70, que es el mínimo que vence el rozamiento del motor (por debajo de ~70 el motor se para), y 100 % equivale a PWM 255. Para la dirección, el back-end acepta la orden `direccion` con su valor (-100 a 100).

### Fase 3 — Banco de pruebas con Arduino: hecha en mesa ✅

He probado el hardware en la mesa, sin montar todavía el coche:

- El servo SG90, por separado. Uno de recorrido amplio (~270°) lo aparté; el que uso para la dirección es el SG90 normal de ~180°. La señal del servo va al pin D6 del Nano.
- El motor DC con el driver L293D: gira en ambos sentidos, para y responde al PWM (la señal que regula la velocidad). El cableado del motor es: Enable en D3 con PWM, IN1 en D4 e IN2 en D5.
- Una prueba conjunta de servo y motor funcionando a la vez.
- El sketch `coche-serial`, que obedece órdenes de texto por USB a 9600 baudios: `ADELANTE`, `ATRAS`, `PARADA`, `VELOCIDAD <0-255>` y `DIRECCION <-100..100>`. El sketch sigue recibiendo `VELOCIDAD <0-255>` y aplica ese valor con `analogWrite` en el Enable D3 del L293D; `DIRECCION <-100..100>` se mapea a 1100-1900 microsegundos del servo, con el centro en 1500.

Nota de depuración que me ha pasado esta noche: si el servo responde OK por serie pero no se mueve, hay que comprobar que el pin del sketch coincide con donde está el cable (me pasó con D9 en el código y el cable en D6).

### Enlace completo web → Flask → serie → Arduino: probado y funcionando ✅

Ya he probado la cadena entera desde los botones de la web: la orden llega a Flask, Flask la valida, la escribe por el puerto serie y el Arduino mueve el motor o el servo. Lo tengo probado en mesa y funcionando desde la web: adelante y atrás con la velocidad regulable con el deslizador, y el servo girando progresivamente mientras mantengo pulsado el botón o la flecha de dirección.

## Pendiente

- Acoplar el motor al eje con piezas Lego.
- Montar el prototipo del coche con Lego.
- Poner la batería en el coche ya montado.
- Más adelante, un mando físico.

Los sensores, la cámara y la IA quedan fuera por ahora.

## Arquitectura

```text
[Web en el navegador] --HTTP--> [Back-end Flask] --USB serie 9600--> [Arduino Nano 33 IoT]
                                                                          |            |
                                                                     L293D + motor   Servo SG90
                                                                     (Enable D3 PWM,  (señal en D6)
                                                                      IN1 D4, IN2 D5)
```

Las órdenes que viajan por el puerto serie son `ADELANTE`, `ATRAS`, `PARADA`, `VELOCIDAD <0-255>` y `DIRECCION <-100..100>`.

## Estructura del repositorio

- [`web/`](web/README.md) — página de control en el navegador.
- [`backend/`](backend/README.md) — servidor Flask y comunicación serie con el Arduino.
- [`arduino/`](arduino/README.md) — sketch del Nano 33 IoT, motor y servo.
- [`docs/timeline.md`](docs/timeline.md) — cronología del proyecto.
- [`docs/funcionamiento.md`](docs/funcionamiento.md) — cómo funciona el conjunto y notas de depuración.

## Cómo lo arranco

1. Conecto el Arduino Nano 33 IoT por USB y me aseguro de que tiene cargado el sketch de `arduino/`.
2. Alimento el motor y el servo con la fuente externa de 5 V, con la masa común.
3. Arranco el back-end (ver [`backend/README.md`](backend/README.md)).
4. Abro la web en `http://127.0.0.1:5000` (ver [`web/README.md`](web/README.md)).
5. Controlo el coche con los botones o el teclado: regulo la velocidad con el deslizador de 0 a 100 % y giro manteniendo pulsado el botón o la flecha de dirección; al soltar, la dirección se queda donde está, y con la parada se centra a 0.

## Siguiente paso

Mi siguiente paso es montar el prototipo con Lego: acoplar el motor al eje, poner el servo en la dirección y probar el coche montado, primero con la fuente de mesa y después con batería.
