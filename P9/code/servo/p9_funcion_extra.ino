#include <Servo.h>

Servo miServo;
int ledR = 6;
int ledG = 7;
const byte PIN_TRIGGER = 8;
const byte PIN_ECHO = 9;
int servo = 10;
int buzzer = 11;

const float V_SOUND_AIR = 0.0343f; // cm / us
float distance = 0.0f;
long duration = 0;

volatile bool deteccion = false;
int servoPos = 1500; // Posición de reposo
int servoTarget = 1533; // Empezamos moviendo hacia un lado
unsigned long lastMeasurement = 0; // Última detección
unsigned long lastServoAction = 0; // Última vez que el servo se movió
const unsigned long MEASURE_INTERVAL = 100; // Intervalo de medición
const unsigned long SERVO_WAIT = 1000; // 1 segundo en cada posición

void setup() {
  Serial.begin(9600);
  // E/S
  miServo.attach(servo);
  pinMode(ledG, OUTPUT);
  pinMode(ledR, OUTPUT);
  pinMode(PIN_TRIGGER, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  pinMode(buzzer, OUTPUT); 

  // Ensure LOW in trigger at start
  digitalWrite(PIN_TRIGGER, LOW);
  Serial.println("Waiting 2 seconds to stabilize ultrasonic sensor...");
  delay(2000);
  
  miServo.writeMicroseconds(1500);
}

void loop() {
  unsigned long currentMillis = millis();
  
  // Medir distancia periódicamente
  if (currentMillis - lastMeasurement >= MEASURE_INTERVAL) {
    medicion();
    lastMeasurement = currentMillis;
  }
  
  // Control del servo 
  // Si no se detecta ningún objeto a menos de 50cm movemos el servo
  if (!deteccion && distance > 50) {
    if (currentMillis - lastServoAction >= SERVO_WAIT) {
      // Cambiar posición del servo
      if (servoPos == 1533) {
        servoTarget = 1450;
      } else {
        servoTarget = 1533; 
      }
      
      // Mover servo a la nueva posición
      miServo.writeMicroseconds(servoTarget);
      servoPos = servoTarget;
      lastServoAction = currentMillis;
    }
    digitalWrite(ledG, HIGH); // Únicamente LED verde encendido mientras se mueve el servo
    digitalWrite(ledR, LOW);
    digitalWrite(buzzer, LOW);
  } 
  else {
    // Lógica de detección
    manejarDeteccion();
  }
}

void manejarDeteccion() {
  // Si la distancia del objeto detectado está entre 2 y 50 cm (2cm mínima distancia a la que detecta el US)
  if (distance <= 50 && distance >= 2) {
    deteccion = true;
    miServo.writeMicroseconds(1500); // Parar servo
    // Distintas combinaciones de parpadéo del LED rojo y buzzer según distancia
    if (distance >= 30 && distance <= 50) {
      funcionLed(ledR);
      sonido(1000, 100);
      digitalWrite(ledG, LOW);
    } 
    else if (distance >= 10 && distance < 30) {
      funcionLed(ledR);
      sonido(500, 100);
      digitalWrite(ledG, LOW);
    } 
    else if (distance >= 2 && distance < 10) {
      funcionLed(ledR);
      sonido(100, 100);
      digitalWrite(ledG, LOW);
    }
  }
  else if (distance < 2 || distance > 50) {
    deteccion = false;
    digitalWrite(buzzer, LOW);
  }
}
// --------MEDICIÓN DEL ULTRASONIDO---------
void medicion() {
  digitalWrite(PIN_TRIGGER, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIGGER, LOW);
  
  duration = pulseIn(PIN_ECHO, HIGH, 30000); // Timeout de 30ms
  if (duration > 0) {
    distance = duration * V_SOUND_AIR / 2.0f;
  } else {
    distance = 100.0f; // Valor por defecto si no hay eco
  }
  // Mensajes según la medida tomada
  Serial.print("Distancia: ");
  Serial.print(distance, 2);
  Serial.print(" cm");
  if(distance>50)
  Serial.println(" | ZONA SEGURA");
  if(deteccion){
    if(distance >= 30 && distance <= 50)
    Serial.println(" | ATENCIÓN: Objeto detectado a LARGA distancia");
    else if(distance >= 10 && distance <= 30)
    Serial.println(" | ATENCIÓN: Objeto detectado a MEDIA distancia");
    if(distance >= 2 && distance <= 10)
    Serial.println(" | ¡¡PELIGRO!! OBJETO DETECTADO MUY CERCANO");
  }
}

// --------FUNCIÓN DEL LED---------
void funcionLed(int led) {
  static unsigned long lastLedChange = 0;
  static bool ledState = false;
  unsigned long currentMillis = millis();
  
  if (currentMillis - lastLedChange >= 500) {
    ledState = !ledState;
    digitalWrite(led, ledState);
    lastLedChange = currentMillis;
  }
}

// --------FUNCIÓN BUZZER---------
void sonido(int t, int f) {
  static unsigned long lastBeep = 0;
  static bool beepState = false;
  unsigned long currentMillis = millis();
  
  if (beepState && (currentMillis - lastBeep >= t)) {
    digitalWrite(buzzer, LOW);
    beepState = false;
    lastBeep = currentMillis;
  } 
  else if (!beepState && (currentMillis - lastBeep >= f)) {
    digitalWrite(buzzer, HIGH);
    beepState = true;
    lastBeep = currentMillis;
  }
}