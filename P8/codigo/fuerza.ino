int analogPin = A0; // Pines del sensor de Fuerza

int ledG = 4;
int ledY = 5;
int ledR = 6; // LEDs

int flojo = 0; // Valor cuando está flojo (ALTO)
int fuerte = 1023; // Valor cuando está húmedo (BAJO) (No da valores más bajos que 303)

void setup() {
  // Inicialización y E/S 

  pinMode(ledG, OUTPUT);
  pinMode(ledY, OUTPUT);
  pinMode(ledR, OUTPUT);

  // No es necesario declarar el pin análogico como E/S ya que es únicamente un INPUT
  Serial.begin(9600);
}

void loop() {

  int analog = analogRead(analogPin); // Lectura de pin analógico y digital
  
  // Conversión a porcentaje (invertido ya que valores altos = Fuerza baja -> poco intuitivo)
  int fuerza = map(analog, flojo, fuerte, 0, 100); // Asocia de la lectura de analog los valores: (flojo(1023) == 0) y (húmedo(0) == 100) y mapea el resto de valores entre medias para estimar el porcentaje de Fuerza
  fuerza = constrain(fuerza, 0, 100); // Obliga a que el valor de fuerza esté entre 0 y 100 en cualquier caso

  Serial.print("| Analogico: ");
  Serial.print(analog);
  Serial.print(" | Fuerza: ");
  Serial.print(fuerza);
  Serial.println("%"); // Muestra los valores de los pines y el porcentaje de Fuerza actual
  
  // Cada estado de Fuerza (ALTO, MEDIO, BAJO) tiene un intervalo de 240 valores 1023-303 = 720 -> 720/3 = 240
  if (analog > 682) {
    // Intervalo húmedo, LED verde encendido únicamente 
    Serial.println("ESTADO: SE EJERCE MUCHA FUERZA");
    led(HIGH, LOW, LOW);
    delay(2000);
  }else if (341 <= analog && analog <= 682) {
    // Intervalo semihúmedo, LED naranja encendido y alarma breve
    Serial.println("ESTADO: FUERZA MODERADA");
    led(LOW, HIGH, LOW);

    delayCalculado(50, 10);
  } else if (analog < 341){
    // Intervalo flojo, LED rojo encendido y alarma muy seguida
    Serial.println("ESTADO: NO SE EJERCE FUERZA");
    led(LOW, LOW, HIGH);

    delayCalculado(500, 10);
  }
  Serial.println("------------------------------------------------");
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
