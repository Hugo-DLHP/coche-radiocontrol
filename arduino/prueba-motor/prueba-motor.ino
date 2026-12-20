// Prueba del motor DC con el driver L293D
// Cableado:
//   D3 -> pata 1 del L293D (Enable, velocidad con PWM)
//   D4 -> pata 2 del L293D (IN1)
//   D5 -> pata 7 del L293D (IN2)
//   Motor entre la pata 3 y la pata 6 del L293D

const int PIN_ENABLE = 3;
const int PIN_IN1 = 4;
const int PIN_IN2 = 5;

void parar() {
  analogWrite(PIN_ENABLE, 0);
  digitalWrite(PIN_IN1, LOW);
  digitalWrite(PIN_IN2, LOW);
  Serial.println("Parada");
}

void adelante(int velocidad) {
  digitalWrite(PIN_IN1, HIGH);
  digitalWrite(PIN_IN2, LOW);
  analogWrite(PIN_ENABLE, velocidad);
  Serial.print("Adelante, velocidad ");
  Serial.println(velocidad);
}

void atras(int velocidad) {
  digitalWrite(PIN_IN1, LOW);
  digitalWrite(PIN_IN2, HIGH);
  analogWrite(PIN_ENABLE, velocidad);
  Serial.print("Atras, velocidad ");
  Serial.println(velocidad);
}

void setup() {
  pinMode(PIN_ENABLE, OUTPUT);
  pinMode(PIN_IN1, OUTPUT);
  pinMode(PIN_IN2, OUTPUT);
  Serial.begin(9600);
  parar();
  delay(1000);
}

void loop() {
  adelante(200);
  delay(2000);
  parar();
  delay(1000);
  atras(200);
  delay(2000);
  parar();
  delay(1000);
  adelante(120);
  delay(2000);
  parar();
  delay(2000);
}
