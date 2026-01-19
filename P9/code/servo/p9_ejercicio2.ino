#include <Servo.h>

Servo miServo;
const int PIN_CONTROL = 9;  // Pin PWM

// Ajustar según el servo para calibrar velocidades
constexpr int PULSO_MAX_ADELANTE = 1720; 
constexpr int PULSO_MIN_ADELANTE = 1525;
constexpr int PULSO_MAX_ATRAS = 1240;
constexpr int PULSO_MIN_ATRAS = 1459;
constexpr int PULSO_PARADO = 1500;

// Comando que introducimos por pantalla en decimales
float comando = 0.0;

void setup() {
  Serial.begin(9600);

  // Inicialización del motor
  miServo.attach(PIN_CONTROL);
  miServo.writeMicroseconds(PULSO_PARADO);

  Serial.println("\nIntroduce velocidad entre -100 y 100:");
}

void loop() {
  if (Serial.available() > 0) {

    comando = Serial.parseFloat();   // Leemos velocidad introducida

    while (Serial.peek() == '\n') {
      Serial.read();
    }
     // Si el comando introducido es 0 paramos
    if (comando == 0) {
      Serial.println("Parando motor");
      pararMotor();
    } // Si el comando introducido es positivo movemos hacia delante
    else if (comando > 0 && comando <= 100) {
      Serial.print("Moviendo hacia delante a velocidad: ");
      Serial.println(comando);
      moverAdelante(comando);
    } // Si el comando introducido es negativo movemos hacia atrás
    else if (comando < 0 && comando >= -100) {
      Serial.print("Moviendo hacia atrás a velocidad: ");
      Serial.println(comando);
      moverAtras(comando);
    }
    else { // Resto de casos error
      Serial.println("Error: valor fuera de rango (-100 a 100)");
    }
  }
}

// Función para que el servo se mueva hacia delante
void moverAdelante(float vel) {  
  float factor = vel / 100.0;  
  int pulso = PULSO_MIN_ADELANTE + (PULSO_MAX_ADELANTE - PULSO_MIN_ADELANTE) * factor;
  miServo.writeMicroseconds(pulso);
}

// Función para que el servo se mueva hacia atrás
void moverAtras(float vel) {
  float factor = (-vel) / 100.0;  
  int pulso = PULSO_MIN_ATRAS + (PULSO_MAX_ATRAS - PULSO_MIN_ATRAS) * factor;
  miServo.writeMicroseconds(pulso);
}

// Función para parar que el motor se pare
void pararMotor() {
  miServo.writeMicroseconds(PULSO_PARADO);
}
