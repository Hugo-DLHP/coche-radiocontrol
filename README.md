# Coche radiocontrol

Estoy construyendo un coche radiocontrol por fases. La idea es controlarlo desde una página web, con un back-end en Python que pasa las órdenes a un Arduino.

Por ahora el alcance es solo este: que el coche se mueva hacia adelante, hacia atrás y hacia los lados. Sin sensores, sin cámara y sin IA; si el proyecto crece, ya se irá viendo.

## Cómo está organizado
- `web/` — la página de control: adelante, atrás, izquierda, derecha y parada.
- `backend/` — Python: recibe las órdenes de la web y se las pasa al Arduino.
- `arduino/` — el sketch del Arduino Nano 33 IoT: motor DC para la tracción (con driver L293D) y servo SG90 para la dirección.
- `docs/` — la timeline del proyecto y cómo funciona todo.

## Material que uso
- Arduino Nano 33 IoT, motor DC pequeño, driver L293D, servo SG90 y un chasis de Lego.
- Primero el software, luego probar cada pieza por separado y al final montar el prototipo.
