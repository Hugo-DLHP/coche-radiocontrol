// Coche por puerto serie: recibe ordenes de texto y mueve servo y motor.
// Ordenes: ADELANTE, ATRAS, PARADA, IZQUIERDA, DERECHA, CENTRO,
//          VELOCIDAD <0-255>, DIRECCION <-100..100>
// Servo en D9. Motor via L293D: D3 Enable (PWM), D4 IN1, D5 IN2.

#include <Servo.h>

Servo direccion;

const int PIN_SERVO = 6;
const int PIN_ENABLE = 3;
const int PIN_IN1 = 4;
const int PIN_IN2 = 5;
int velocidad = 180;        // 0-255, PWM del motor
int direccionValor = 0;     // -100 izquierda, 0 centro, 100 derecha
bool enMarcha = false;

void aplicarDireccion() {
  // -100..100 -> 1100..1900 microsegundos (centro 1500)
  int us = map(direccionValor, -100, 100, 1100, 1900);
  direccion.writeMicroseconds(us);
}

void pararMotor() {
  enMarcha = false;
  analogWrite(PIN_ENABLE, 0);
  digitalWrite(PIN_IN1, LOW);
  digitalWrite(PIN_IN2, LOW);
}

void motorAdelante() {
  enMarcha = true;
  digitalWrite(PIN_IN1, HIGH);
  digitalWrite(PIN_IN2, LOW);
  analogWrite(PIN_ENABLE, velocidad);
}

void motorAtras() {
  enMarcha = true;
  digitalWrite(PIN_IN1, LOW);
  digitalWrite(PIN_IN2, HIGH);
  analogWrite(PIN_ENABLE, velocidad);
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
    direccionValor = 0;
    aplicarDireccion();
    Serial.println("OK parada");
  } else if (orden == "IZQUIERDA") {
    direccionValor = -100;
    aplicarDireccion();
    Serial.println("OK izquierda");
  } else if (orden == "DERECHA") {
    direccionValor = 100;
    aplicarDireccion();
    Serial.println("OK derecha");
  } else if (orden == "CENTRO") {
    direccionValor = 0;
    aplicarDireccion();
    Serial.println("OK centro");
  } else if (orden.startsWith("VELOCIDAD ")) {
    velocidad = constrain(orden.substring(10).toInt(), 0, 255);
    if (enMarcha) analogWrite(PIN_ENABLE, velocidad);
    Serial.print("OK velocidad ");
    Serial.println(velocidad);
  } else if (orden.startsWith("DIRECCION ")) {
    direccionValor = constrain(orden.substring(10).toInt(), -100, 100);
    aplicarDireccion();
    Serial.print("OK direccion ");
    Serial.println(direccionValor);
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
  aplicarDireccion();
  pararMotor();
  Serial.begin(9600);
  Serial.println("Listo. ADELANTE ATRAS PARADA IZQUIERDA DERECHA CENTRO VELOCIDAD n DIRECCION n");
}

void loop() {
  if (Serial.available() > 0) {
    String orden = Serial.readStringUntil('\n');
    ejecutar(orden);
  }
}
