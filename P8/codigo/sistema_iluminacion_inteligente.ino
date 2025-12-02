int analogPin = A0; // Pin del sensor de Fuerza (Analógico)
int PIR = 8; // Pin del sensor de presencia

int ledG = 4; // LED testigo
int ledR_RGB = 5;
int ledG_RGB = 6;
int ledB_RGB = 7; // LEDs RGB

int flojo = 0; // Valor analógico cuando no se ejerce fuerza o es mínima (BAJO)
int fuerte = 1023; // Valor analógico cuando se ejerce mucha fuerza (ALTO)

void setup() {
  // Inicialización y E/S
  pinMode(ledG, OUTPUT);
  pinMode(ledR_RGB, OUTPUT);
  pinMode(ledG_RGB, OUTPUT);
  pinMode(ledB_RGB, OUTPUT);
  pinMode(PIR, INPUT);
  // No es necesario declarar el pin análogico como E/S ya que es únicamente un INPUT
  Serial.begin(9600);
  Serial.println("Presione el sensor de presion para activar el sistema de iluminacion"); 
}

void loop() {

  int analog = analogRead(analogPin); // Lectura del sensor de fuerza
  int digital = digitalRead(PIR); // Lectura del sensor PIR
  
  // Conversión a porcentaje 
  int fuerza = map(analog, flojo, fuerte, 0, 100); // Asocia de la lectura de analog los valores: (flojo(0) == 0) y (húmedo(1023) == 100) y mapea el resto de valores entre medias para estimar el porcentaje de fuerza ejercida sobre el sensor
  fuerza = constrain(fuerza, 0, 100); // Obliga a que el porcentaje de fuerza esté entre 0 y 100 en cualquier caso

  // Si el sensor de presión detecta una fuerza razonable
  if (analog >= 500){
    Serial.println("Sistema de iluminación inteligente ACTIVADO");
    digitalWrite(ledG, HIGH); // Encendemos LED "testigo" que inidica el inicio de los 30 segundos de funcionamiento
    if (digital == HIGH){ // Si el sensor PIR detecta presencia
      rgb(HIGH, HIGH, HIGH); // Encendemos todos los LEDs del RGB para que la iluminación sea blanca
      delay(30000); // Durante 30 segundos
      rgb(LOW, LOW, LOW); 
      Serial.println("Sistema DESACTIVADO (30 segundos transcurridos)");
      digitalWrite(ledG, LOW); // Al finalizar el funcionamiento se apaga el testigo
    }
  } else if (analog < 500){
    digitalWrite(ledG, LOW); // Testigo apagado siempre que no esté presionado con una mínima fuerza
  } 
  delay(50);
}

// Función sencilla que puede cambiar el usuario para encender unos u otros LEDs del RGB
void rgb(int R, int G, int B){
  digitalWrite(ledR_RGB , R);
  digitalWrite(ledG_RGB, G);
  digitalWrite(ledB_RGB, B);
}
