const byte PIN_TRIGGER = 3;
const byte PIN_ECHO = 4;
const float V_SOUND_AIR = 0.0343f; // cm / us
int ledG = 5;
int ledR = 7;
int ledY = 6;
int buzzer = 9;

float distance = 0.0f;
long duration = 0;

void setup() {
  Serial.begin(9600); // Start serial communication
  pinMode(PIN_TRIGGER, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  pinMode(ledG, OUTPUT);
  pinMode(ledY, OUTPUT);
  pinMode(ledR, OUTPUT);
  pinMode(buzzer,OUTPUT);

  // Ensure LOW in trigger at start
  digitalWrite(PIN_TRIGGER, LOW);
  Serial.println("Waiting 2 seconds to stabilize ultrasonic sensor...");
  delay(2000);
}

void loop() {
  // Pulse generation in trigger
  digitalWrite(PIN_TRIGGER, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIGGER, LOW);

  // Read pulse duration and compute distance
  duration = pulseIn(PIN_ECHO, HIGH);
  distance = duration * V_SOUND_AIR / 2.0f;

  while (distance <= 50 && distance >= 30) {
    medicion();
    funcionLed(ledG);
    sonido(1000, 100);

  }
  while (distance < 30 && distance >= 10) {
    medicion();
    funcionLed(ledY);
    sonido(500, 100);
  }
  while (distance < 10) {
    medicion();
    funcionLed(ledR);
    sonido(100, 100);
  }
}

int medicion() {
  // Pulse generation in trigger
  digitalWrite(PIN_TRIGGER, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIGGER, LOW);

  // Read pulse duration and compute distance
  duration = pulseIn(PIN_ECHO, HIGH);
  distance = duration * V_SOUND_AIR / 2.0f;
}

int funcionLed(int led) {
  digitalWrite(led, HIGH);
  Serial.print("Distance: ");
  Serial.print(distance, 2); // show 2 decimals
  Serial.println(" cm");

  delay(500); // Wait 0.5 s before next measurement
  digitalWrite(led, LOW);

}

int sonido(int t, int f) {
  digitalWrite(buzzer, HIGH);
  delay(t);
  digitalWrite(buzzer, LOW);
  delay(f);
}