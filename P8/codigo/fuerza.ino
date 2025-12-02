int analogPin = A0; // Pin del sensor de Fuerza (Analógico)

int ledG = 4;
int ledY = 5;
int ledR = 6; // LEDs

int flojo = 0; // Valor analógico cuando no se ejerce fuerza o es mínima (BAJO)
int fuerte = 1023; // Valor analógico cuando se ejerce mucha fuerza (ALTO)

void setup() {
  // Inicialización y E/S
  pinMode(ledG, OUTPUT);
  pinMode(ledY, OUTPUT);
  pinMode(ledR, OUTPUT);
  // No es necesario declarar el pin análogico como E/S ya que es únicamente un INPUT
  Serial.begin(9600);
}

void loop() {

  int analog = analogRead(analogPin); // Lectura de pin analógico 
  
  // Conversión a porcentaje 
  int fuerza = map(analog, flojo, fuerte, 0, 100); // Asocia de la lectura de analog los valores: (flojo(0) == 0) y (húmedo(1023) == 100) y mapea el resto de valores entre medias para estimar el porcentaje de fuerza ejercida sobre el sensor
  fuerza = constrain(fuerza, 0, 100); // Obliga a que el porcentaje de fuerza esté entre 0 y 100 en cualquier caso

  Serial.print("| Analogico: ");
  Serial.print(analog);
  Serial.print(" | Fuerza: ");
  Serial.print(fuerza);
  Serial.println("%"); // Muestra los valores de los pines y el porcentaje de fuerza aplicada actual
  
  // Cada estado de Fuerza (ALTO, MEDIO, BAJO) tiene un intervalo de 240 valores 1023-303 = 720 -> 720/3 = 240
  if (analog > 682) {
    // Intervalo de máxima fuerza, LED verde encendido únicamente 
    Serial.println("ESTADO: SE ESTÁ EJERCIENDO MUCHA FUERZA");
    led(HIGH, LOW, LOW);
  } else if (341 <= analog && analog <= 682) {
    // Intervalo de fuerza media, LED naranja encendido 
    Serial.println("ESTADO: SE ESTÁ EJERCIENDO UNA FUERZA MODERADA");
    led(LOW, HIGH, LOW);
  } else if (analog < 341){
    // Intervalo flojo, LED rojo encendido
    Serial.println("ESTADO: NO SE ESTÁ EJERCIENDO FUERZA");
    led(LOW, LOW, HIGH);
  }
  Serial.println("--------------------------------------------");
  delay(500); // Delay no demasiado largo ni corto para tener un equilibrio entre la escritura de valores por la terminal y el encendido de los LEDs
}

// Función sencilla que puede cambiar el usuario para encender unos u otros LEDs
int led(int G, int Y, int R){
  digitalWrite(ledG, G);
  digitalWrite(ledY, Y);
  digitalWrite(ledR, R);
}
