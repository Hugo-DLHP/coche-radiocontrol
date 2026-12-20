// Prueba conjunta: servo de direccion + motor de traccion
// Servo: senal en D6. Motor: D3 Enable, D4 IN1, D5 IN2 via L293D.

#include <Servo.h>

Servo direccion;

const int PIN_SERVO = 6;
const int PIN_ENABLE = 3;
const int PIN_IN1 = 4;
const int PIN_IN2 = 5;

void pararMotor() {
  analogWrite(PIN_ENABLE, 0);
  digitalWrite(PIN_IN1, LOW);
  digitalWrite(PIN_IN2, LOW);
}

void motorAdelante(int velocidad) {
  digitalWrite(PIN_IN1, HIGH);
  digitalWrite(PIN_IN2, LOW);
  analogWrite(PIN_ENABLE, velocidad);
}

void motorAtras(int velocidad) {
  digitalWrite(PIN_IN1, LOW);
  digitalWrite(PIN_IN2, HIGH);
  analogWrite(PIN_ENABLE, velocidad);
}

void setup() {
  pinMode(PIN_ENABLE, OUTPUT);
  pinMode(PIN_IN1, OUTPUT);
  pinMode(PIN_IN2, OUTPUT);
  direccion.attach(PIN_SERVO);
  Serial.begin(9600);
  pararMotor();
  direccion.write(90);
  delay(1000);
}

void loop() {
  Serial.println("Direccion izquierda + motor adelante");
  direccion.write(50);
  motorAdelante(180);
  delay(2000);

  Serial.println("Centro + parada");
  direccion.write(90);
  pararMotor();
  delay(1000);

  Serial.println("Direccion derecha + motor atras");
  direccion.write(130);
  motorAtras(180);
  delay(2000);

  Serial.println("Centro + parada");
  direccion.write(90);
  pararMotor();
  delay(2000);
}
