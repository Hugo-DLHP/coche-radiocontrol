# Coche radiocontrol

Proyecto por fases de Hugo: controlar un cochecito radiocontrol desde una web, con back-end en Python y Arduino.

Alcance actual, y solo este: mover el coche hacia adelante, hacia atrás y hacia los lados (dirección). Sin sensores, sin cámara y sin IA por ahora; eso llegará en fases futuras si apetece.

## Estructura
- `web/` — página de control: adelante, atrás, izquierda, derecha y parada.
- `backend/` — Python: recibe las órdenes de la web y las pasa al Arduino.
- `arduino/` — sketch del Arduino Nano 33 IoT: motor DC de tracción (con driver L293D) y servo SG90 de dirección.
- `docs/` — timeline y funcionamiento.

## Material
- Arduino Nano 33 IoT, motor DC pequeño, driver L293D, servo SG90, chasis Lego.
- Software primero, piezas probadas por separado, prototipo al final.
