// Pines
const int sensorPin = 2;   // Fototransistor del optointerruptor
const int ledPin = 13;     // LED visible indicador

void setup() {
  pinMode(sensorPin, INPUT);   // El fototransistor da señal digital
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);          // Para ver el estado por monitor serie
}

void loop() {
  int estado = digitalRead(sensorPin);  // Leer el sensor

  // Cuando el haz de luz se interrumpe, el fototransistor no conduce → LOW
  if (estado == LOW) {
    digitalWrite(ledPin, HIGH);  // Enciende LED
    Serial.println("Haz interrumpido");
  } else {
    digitalWrite(ledPin, LOW);   // Apaga LED
    Serial.println("Haz libre");
  }

  delay(100); // Pequeña pausa para estabilidad
}
