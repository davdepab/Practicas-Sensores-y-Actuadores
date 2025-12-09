#include <Servo.h>

Servo miServo;
const int PIN_CONTROL = 9;  // Pin PWM

// Ajustar según el servo para calibrar velocidades
constexpr int PULSO_MAX_ADELANTE = 1720;
constexpr int PULSO_MAX_ATRAS = 1280;
constexpr int PULSO_PARADO = 1500;

// Comando que introducimos por pantalla en decimales
float comando = 0.0;

void setup() {
  Serial.begin(9600);

  // Inicialización del motor
  miServo.attach(PIN_CONTROL);
  miServo.writeMicroseconds(PULSO_PARADO);

  Serial.println("Introduce velocidad entre -100 y 100:");
}

void loop() {
  if (Serial.available() > 0) {

  // Lee el número decimal que introduce el usuario en el serial y lo guarda en la variable: comando
    comando = Serial.parseFloat();  

    if (comando == 0) {
      Serial.println("Parando motor");
      pararMotor();
    } 

    else if (comando > 0 && comando <= 100) {
      Serial.println("Moviendo hacia delante");
      moverAdelante(comando);
    }
    else if (comando < 0 && comando >= -100) {
      Serial.println("Mover hacia atrás");
      moverAtras(comando);
    }
    else {
      Serial.println("Error: valor fuera de rango (-100 a 100)");
    }
  }
}

// Ahora estas funciones reciben la velocidad:
// Función para que el servo se mueva hacia delante
void moverAdelante(float vel) {
  float factor = vel / 100.0;  
  int pulso = PULSO_PARADO + (PULSO_MAX_ADELANTE - PULSO_PARADO) * factor;
  miServo.writeMicroseconds(pulso);
}

// Función para que el servo se mueva hacia atrás
void moverAtras(float vel) {
  float factor = (-vel) / 100.0;  
  int pulso = PULSO_PARADO + (PULSO_MAX_ATRAS - PULSO_PARADO) * factor;
  miServo.writeMicroseconds(pulso);
}

// Función para parar que el motor se pare
void pararMotor() {
  miServo.writeMicroseconds(PULSO_PARADO);
}
