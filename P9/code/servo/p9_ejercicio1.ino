#include <Servo.h>

Servo miServo;
const int PIN_CONTROL = 9;  // Pin PWM

// Ajustar según el servo para calibrar velocidades
constexpr int PULSO_MAX_ADELANTE = 1720;
constexpr int PULSO_MIN_ADELANTE = 1525;
constexpr int PULSO_MAX_ATRAS = 1280;
constexpr int PULSO_MIN_ATRAS = 1459;
constexpr int PULSO_PARADO = 1500;

String comando;

void setup() {
  Serial.begin(9600);
  
  // Inicialización del servo
  miServo.attach(PIN_CONTROL);
  miServo.writeMicroseconds(PULSO_PARADO);  // Iniciar parado
  
  Serial.println("\nComandos: W+/-(adelante a velocidad max/min), S+/-(atrás a velocidad max/min), X (parar)");
}

void loop() {
  if (Serial.available() > 0) {
    comando = Serial.readStringUntil('\n');
    
    // Convertir a minúsculas para hacer comparaciones más fáciles
    comando.toLowerCase();
    
    if (comando == "w-") {
      Serial.println("Moviendo hacia delante a velocidad mínima");
      moverAdelanteMin();
    } else if (comando == "w+") {
      Serial.println("Moviendo hacia delante a velocidad máxima");
      moverAdelanteMax();
    } else if (comando == "s-") {
      Serial.println("Moviendo hacia atrás a velocidad mínima");
      moverAtrasMin();
    } else if (comando == "s+") {
      Serial.println("Moviendo hacia atrás a velocidad máxima");
      moverAtrasMax();
    } else if (comando == "x") {
      Serial.println("Parando");
      pararMotor();
    } else {
      Serial.println("Error: Comando desconocido.");
    }
  }
}

void moverAdelanteMax() {
  miServo.writeMicroseconds(PULSO_MAX_ADELANTE);
}

void moverAdelanteMin() {
  miServo.writeMicroseconds(PULSO_MIN_ADELANTE);
}

void moverAtrasMax() {
  miServo.writeMicroseconds(PULSO_MAX_ATRAS);
}

void moverAtrasMin() {
  miServo.writeMicroseconds(PULSO_MIN_ATRAS);
}

void pararMotor() {
  miServo.writeMicroseconds(PULSO_PARADO); 
}
