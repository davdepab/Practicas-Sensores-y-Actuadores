#include <Servo.h>

Servo miServo;
const int PIN_CONTROL = 9;  // Pin PWM

// Ajustar según el servo para calibrar velocidades
constexpr int PULSO_MAX_ADELANTE = 1720;
constexpr int PULSO_MAX_ATRAS = 1280;
constexpr int PULSO_PARADO = 1500;

// Velocidad para cada lado al que gira el servo
float velocidadAdelante = 1.0;  // Velocidad máxima para que vaya hacia delante (100%)
float velocidadAtras = 0.5;     // Velocidad media para que vaya hacia atrás (50%)

char comando = ' ';

void setup() {
  Serial.begin(9600);
  
  // Inicialización del motor
  miServo.attach(PIN_CONTROL);
  miServo.writeMicroseconds(PULSO_PARADO);  // Iniciar parado
  
  Serial.println("Comandos: w (adelante), s (atras), x (parar)");
}

void loop() {
  if (Serial.available() > 0) {
    comando = Serial.read();

    switch (comando) {
      case 'w':
      case 'W':
        Serial.println("Moviendo hacia delante");
        moverAdelante();
        break;

      case 's':
      case 'S':
        Serial.println("Moviendo hacia atras");
        moverAtras();
        break;

      case 'x':
      case 'X':
        Serial.println("Parando");
        pararMotor();
        break;
        
      // Ignorar saltos de línea y retorno de carro
      case '\n':
      case '\r':
        break;

      default:
        Serial.println("Error: Comando desconocido.");
        break;
    }
  }
}


void moverAdelante() {
  int pulsoAdelante = PULSO_PARADO + (PULSO_MAX_ADELANTE - PULSO_PARADO) * velocidadAdelante;  // Cálculo de la velocidad para que el servo vaya hacia delante
  miServo.writeMicroseconds(pulsoAdelante);
}

void moverAtras() {
  int pulsoAtras = PULSO_PARADO + (PULSO_MAX_ATRAS - PULSO_PARADO) * velocidadAtras;  // Cálculo de la velocidad para que el servo vaya hacia atrás
  miServo.writeMicroseconds(pulsoAtras);
}

void pararMotor() {
  miServo.writeMicroseconds(PULSO_PARADO); 
}