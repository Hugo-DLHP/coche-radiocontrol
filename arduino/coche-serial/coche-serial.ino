// Coche por puerto serie: recibe ordenes de texto y mueve servo y motor.
// Ordenes: ADELANTE, ATRAS, PARADA, IZQUIERDA, DERECHA, CENTRO
// Servo en D6. Motor via L293D: D3 Enable, D4 IN1, D5 IN2.

#include <Servo.h>

Servo direccion;

const int PIN_SERVO = 6;
const int PIN_ENABLE = 3;
const int PIN_IN1 = 4;
const int PIN_IN2 = 5;
int anguloActual = 1500;
unsigned long ultimoRefresco = 0;

void pararMotor() {
  digitalWrite(PIN_ENABLE, LOW);
  digitalWrite(PIN_IN1, LOW);
  digitalWrite(PIN_IN2, LOW);
}

void motorAdelante() {
  digitalWrite(PIN_IN1, HIGH);
  digitalWrite(PIN_IN2, LOW);
  digitalWrite(PIN_ENABLE, HIGH);
}

void motorAtras() {
  digitalWrite(PIN_IN1, LOW);
  digitalWrite(PIN_IN2, HIGH);
  digitalWrite(PIN_ENABLE, HIGH);
}

void ejecutar(String orden) {
  orden.trim();
  orden.toUpperCase();

  if (orden == "ADELANTE") {
    motorAdelante();
    Serial.println("OK adelante");
  } else if (orden == "ATRAS") {
    motorAtras();
    Serial.println("OK atras");
  } else if (orden == "PARADA") {
    pararMotor();
    anguloActual = 1500;
    direccion.writeMicroseconds(anguloActual);
    Serial.println("OK parada");
  } else if (orden == "IZQUIERDA") {
    anguloActual = 1100;
    direccion.writeMicroseconds(anguloActual);
    Serial.println("OK izquierda");
  } else if (orden == "DERECHA") {
    anguloActual = 1900;
    direccion.writeMicroseconds(anguloActual);
    Serial.println("OK derecha");
  } else if (orden == "CENTRO") {
    anguloActual = 1500;
    direccion.writeMicroseconds(anguloActual);
    Serial.println("OK centro");
  } else if (orden.length() > 0) {
    Serial.print("Orden no valida: ");
    Serial.println(orden);
  }
}

void setup() {
  pinMode(PIN_ENABLE, OUTPUT);
  pinMode(PIN_IN1, OUTPUT);
  pinMode(PIN_IN2, OUTPUT);
  direccion.attach(PIN_SERVO);
  direccion.writeMicroseconds(1500);
  pararMotor();
  Serial.begin(9600);
  Serial.println("Listo. Ordenes: ADELANTE ATRAS PARADA IZQUIERDA DERECHA CENTRO");
}

void loop() {
  if (Serial.available() > 0) {
    String orden = Serial.readStringUntil('\n');
    ejecutar(orden);
  }
}
