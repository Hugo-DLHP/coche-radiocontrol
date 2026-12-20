// Prueba del servo SG90 solo - banco de pruebas del coche radiocontrol
//
// Qué hace: mueve el servo a izquierda (20°), centro (90°) y derecha (160°),
// con 1 segundo de pausa en cada posición, y lo repite en bucle.
// Así compruebo que el servo responde antes de conectar el motor.
//
// Cableado que uso en esta prueba:
// - Cable marrón del servo  -> raíl azul (GND) del lado derecho de la protoboard
// - Cable rojo del servo    -> raíl rojo (5V) del lado derecho de la protoboard
// - Cable naranja del servo -> fila 10 de la protoboard, unido al pin D6 del Nano
// - Pin GND del Nano        -> raíl azul (GND), la masa común
//
// Ojo con la alimentación: mi Nano 33 IoT trabaja con lógica de 3,3V,
// pero el servo se alimenta a 5V desde la fuente de la protoboard (Power MB V2),
// no desde la placa. El Nano solo manda la señal por el D6.
// La masa común es imprescindible: sin ella, el Nano y el servo no se entienden.

#include <Servo.h>  // Librería que sabe hablar con servos

Servo servoDireccion;  // Creo el objeto que representa mi servo

const int PIN_SERVO = 6;  // El cable naranja va al pin D6 del Nano

void setup() {
  Serial.begin(9600);  // Arranco el monitor serie para ver los mensajes
  servoDireccion.attach(PIN_SERVO);  // Le digo a la librería en qué pin está el servo
  Serial.println("Banco de pruebas listo: probando el servo");
}

void loop() {
  // Izquierda: 20 grados (no uso 0 para no forzar el tope del servo)
  servoDireccion.write(20);
  Serial.println("Servo a la izquierda (20 grados)");
  delay(1000);  // Espero 1 segundo para que le dé tiempo a llegar

  // Centro: 90 grados, la posición recta de la dirección
  servoDireccion.write(90);
  Serial.println("Servo al centro (90 grados)");
  delay(1000);

  // Derecha: 160 grados (no uso 180 para no forzar el otro tope)
  servoDireccion.write(160);
  Serial.println("Servo a la derecha (160 grados)");
  delay(1000);

  // Al terminar el loop, vuelve a empezar: izquierda, centro, derecha...
}
