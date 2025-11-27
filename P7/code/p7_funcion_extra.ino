#include <Servo.h> // Añadimos la librería para servomotores

int digitalPin = 3;
int analogPin = A0; // Pines del sensor de humedad

int buzzer = 7;
int ledG = 4;
int ledY = 5;
int ledR = 6; // LEDs

int seco = 1023; // Valor cuando está seco (ALTO)
int humedo = 303; // Valor cuando está húmedo (BAJO) (No da valores más bajos que 303)

Servo servo; // Declaramos el servo como "servo"

void setup() {
  // Inicialización y E/S 
  pinMode(digitalPin, INPUT);
  pinMode(ledG, OUTPUT);
  pinMode(ledY, OUTPUT);
  pinMode(ledR, OUTPUT);
  pinMode(buzzer, OUTPUT);
  servo.attach(8); // Servo en el pin 8
  // No es necesario declarar el pin análogico como E/S ya que es únicamente un INPUT
  Serial.begin(9600);
}

void loop() {
  int digital = digitalRead(digitalPin);
  int analog = analogRead(analogPin); // Lectura de pin analógico y digital
  
  // Conversión a porcentaje (invertido ya que valores altos = humedad baja -> poco intuitivo)
  int porcentajeHumedad = map(analog, seco, humedo, 0, 100); // Asocia de la lectura de analog los valores: (seco(1023) == 0) y (húmedo(0) == 100) y mapea el resto de valores entre medias para estimar el porcentaje de humedad
  porcentajeHumedad = constrain(porcentajeHumedad, 0, 100); // Obliga a que el valor de porcentajeHumedad esté entre 0 y 100 en cualquier caso

  Serial.print("Digital: ");
  Serial.print(digital);
  Serial.print(" | Analogico: ");
  Serial.print(analog);
  Serial.print(" | Humedad: ");
  Serial.print(porcentajeHumedad);
  Serial.println("%"); // Muestra los valores de los pines y el porcentaje de humedad actual
  
  // Cada estado de humedad (ALTO, MEDIO, BAJO) tiene un intervalo de 240 valores 1023-303 = 720 -> 720/3 = 240
  if (analog < 543) {
    // Intervalo húmedo, LED verde encendido únicamente 
    Serial.println("ESTADO: Suelo HÚMEDO (LA PLANTA ESTÁ EN BUEN ESTADO)");
    led(HIGH, LOW, LOW);
    delay(2000);
  }else if (543 <= analog && analog <= 783) {
    // Intervalo semihúmedo, LED naranja encendido y alarma breve
    Serial.println("ESTADO: Suelo MODERADAMENTE HÚMEDO (LA PLANTA NECESITARÁ AGUA PRONTO)");
    led(LOW, HIGH, LOW);
    alarma(50, 10);
    riego();
    delayCalculado(50, 10);
  } else if (analog > 783){
    // Intervalo seco, LED rojo encendido y alarma muy seguida
    Serial.println("ESTADO: Suelo SECO (LA PLANTA NECESITA AGUA URGENTEMENTE)");
    led(LOW, LOW, HIGH);
    alarma(500, 10);
    riego();
    delayCalculado(500, 10);
  }
  Serial.println("------------------------------------------------");
}

// Función de alarma para alertar del estado de la planta, se puede variar tanto la duración de los pitidos, como el tiempo de separación de los mismos
int alarma(int t, int f){
    digitalWrite(buzzer, HIGH);
    delay(t);
    digitalWrite(buzzer, LOW);
    delay(f);
    digitalWrite(buzzer, HIGH);
    delay(t);
    digitalWrite(buzzer, LOW);
}

// Función sencilla que puede cambiar el usuario para encender unos u otros LEDs
int led(int G, int Y, int R){
  digitalWrite(ledG, G);
  digitalWrite(ledY, Y);
  digitalWrite(ledR, R);
}

// Calcula el delay con los valores de la función alarma para que el delay dure siempre 2 segundos
int delayCalculado(int t, int f){
  int d = (t*2+f);
  delay(2000-d);
}

int riego(){
  Serial.println("La planta está en estado crítico, ¿quiere regarla? (Y/N): ");
  
  if ( Serial.available() > 0) { // Verificamos que haya datos en el puerto serial
    String input = Serial.readStringUntil ('\n'); // Lee la entrada hasta que haya un salto de línea, es decir, introducimos la instrucción y presionamos ENTER
    
    if (input == "Y"|| input == "y"){ // Si la instrucción introducida es Y o y:
      Serial.println("Riego autorizado");
      Serial.println("Regando...");
      servo.write(87); // El servo gira en el sentido de las agujas del reloj a baja velocidad
      delay(3400); // Durante 3,4 segundos (a esta velocidad una vuelta completa)
      servo.write(90); // Detener el servo
    }else if (input == "N"|| input == "n"){ // Si la instrucción introducida es N o n:
      Serial.println("Riego no autorizado");
    }else{ // Cualquier otra instrucción
      Serial.println("Dato inválido. Introduzca Y o N");
    }
  }
}