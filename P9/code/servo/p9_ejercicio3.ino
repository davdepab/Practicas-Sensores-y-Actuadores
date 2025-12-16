#include <Servo.h>

Servo miServo;

const int PIN_CONTROL = 9;       // PWM de mando del servo
const int PIN_FEEDBACK = 8;      // Pin donde recibimos el pulso feedback

// Valores calibrados del servo (ajusta si es necesario)
constexpr int PULSO_MAX_ADELANTE = 1720;
constexpr int PULSO_MAX_ATRAS    = 1280;
constexpr int PULSO_PARADO       = 1500;

// Variable de velocidad y sentido que introducimos por el serial
float comando = 0.0;

// Tiempo de movimiento corto


void setup() {
  Serial.begin(9600);

  miServo.attach(PIN_CONTROL);
  miServo.writeMicroseconds(PULSO_PARADO);

  pinMode(PIN_FEEDBACK, INPUT);

  Serial.println("Introduce velocidad entre -100 y 100:");  
}

void loop() {


  if (Serial.available() > 0) {
      comando = Serial.parseFloat();   // Leemos velocidad introducida

    while (Serial.peek() == '\n') {
      Serial.read();
    }

    // Leer ángulo inicial
    float angInicial = leerAngulo();

    if (comando == 0) {
      Serial.println("Parando motor");
      pararMotor();
      return;
    } 
    
    else if (comando > 0 && comando <= 100){
      Serial.println("Moviendo hacia delante");
      moverAdelante(comando);

    }

    else if (comando < 0 && comando >= -100){
      Serial.println("Moviendo hacia atrás");
      moverAtras(comando);
    } 

    else {
      Serial.println("Error: valor fuera de rango (-100 a 100)");
      return;
    } 
    
    // Mantener el movimiento un tiempo corto
    delay(300);

    // Parar motor
    pararMotor();

    // Leer ángulo final
    float angFinal = leerAngulo();

    Serial.print("Ángulo inicial (°): ");
    Serial.println(angInicial);

    Serial.print("Ángulo final (°): ");
    Serial.println(angFinal);

    // Calcular variación angular
    float delta = angFinal - angInicial;

    if (delta > 180) delta -= 360;
    if (delta < -180) delta += 360;

    Serial.print("Variación de ángulo estimada (°): ");
    Serial.println(delta);

    Serial.println("Parando motor");

  }
  
}

// FUNCIONES:
//Función para leer el ángulo
float leerAngulo() {
  unsigned long pulso = pulseIn(PIN_FEEDBACK, HIGH, 50000);

  if (pulso == 0) {
    Serial.println("Error: No se ha detectado pulso");
  }

  float angulo = map(pulso, 650, 2350, 0, 360);

  if (angulo < 0) angulo += 360;
  if (angulo >= 360) angulo -= 360;

  return angulo;
}

// Función para que el servo se mueva hacia delante
void moverAdelante(float velocidad) {
  float factor = velocidad / 100.0;  
  int pulso = PULSO_PARADO + (PULSO_MAX_ADELANTE - PULSO_PARADO) * factor;
  miServo.writeMicroseconds(pulso);
}

// Función para que el servo se mueva hacia atrás
void moverAtras(float velocidad) {
  float factor = (-velocidad) / 100.0;  
  int pulso = PULSO_PARADO + (PULSO_MAX_ATRAS - PULSO_PARADO) * factor;
  miServo.writeMicroseconds(pulso);
}

// Función para parar el motor
void pararMotor() {
  miServo.writeMicroseconds(PULSO_PARADO);
}