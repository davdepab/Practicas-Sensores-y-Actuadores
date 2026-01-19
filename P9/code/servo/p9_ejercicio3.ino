#include <Servo.h>

Servo miServo;

const int PIN_CONTROL = 9;       // PWM de mando del servo
const int PIN_FEEDBACK = 8;      // Pin donde recibimos el pulso feedback

// Ajustar según el servo para calibrar velocidades
constexpr int PULSO_MAX_ADELANTE = 1720; 
constexpr int PULSO_MIN_ADELANTE = 1525;
constexpr int PULSO_MAX_ATRAS = 1280;
constexpr int PULSO_MIN_ATRAS = 1459;
constexpr int PULSO_PARADO = 1500;

// Variable de velocidad y sentido que introducimos por el serial
float comando = 0.0;

// Tiempo de movimiento corto


void setup() {
  Serial.begin(9600);

  miServo.attach(PIN_CONTROL);
  miServo.writeMicroseconds(PULSO_PARADO);

  pinMode(PIN_FEEDBACK, INPUT);

  Serial.println("\nIntroduce velocidad entre -100 y 100:");  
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
  // MEDIMOS AMBOS PULSOS (HIGH y LOW)
  unsigned long tHigh = pulseIn(PIN_FEEDBACK, HIGH, 50000);
  unsigned long tLow = pulseIn(PIN_FEEDBACK, LOW, 50000);
  
  if (tHigh == 0 || tLow == 0) {
    Serial.println("Error: No se ha detectado pulso feedback");
    return -1; // Error
  }
  
  unsigned long tCycle = tHigh + tLow;  // Período total
  
  // Verificamos que es señal de 910Hz (~1100µs)
  if (tCycle < 1000 || tCycle > 1200) {
    Serial.println("Error: Ciclo fuera de rango (debería ser ~1100µs)");
    return -1;
  }
  
  // Cálculo del dutyCycle (porcentaje)
  float dutyCycle = (tHigh * 100.0) / tCycle;
  
  // Según datasheet: 2.9% = 0°, 97.1% = 360°
  // Rango útil: 97.1 - 2.9 = 94.2%
  float angulo = (dutyCycle - 2.9) * (360.0 / 94.2);
  
  // Ajustamos si está fuera de rango
  if (angulo < 0) angulo += 360;
  if (angulo >= 360) angulo -= 360;
  
  return angulo;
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
