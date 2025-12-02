int analogPin = A0; // Pin del sensor de Fuerza (Analógico)
int PIR = 8; // Pin del sensor de presencia

int ledG = 4;
int ledR_RGB = 5;
int ledG_RGB = 6;
int ledB_RGB = 7; // LEDs

int flojo = 0; // Valor analógico cuando no se ejerce fuerza o es mínima (BAJO)
int fuerte = 1023; // Valor analógico cuando se ejerce mucha fuerza (ALTO)

bool sistemaActivo = false; // Establecemos por defecto el sistema como inactivo
int tiempoInicio; // Declaramos la variable para medir el tiempo de inicio
int ultimaDeteccion;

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

  // Si el sensor de presión detecta una fuerza razonable y el sistema está inactivo
  if (analog >= 500 && !sistemaActivo){
    sistemaActivo = true; // Establecemos el sistema como activo
    tiempoInicio = millis(); // Comenzamos a contar el tiempo
    Serial.println("Sistema de iluminación inteligente ACTIVADO");
    digitalWrite(ledG, HIGH); // Encendemos LED "testigo" que inidica el inicio de los 30 segundos de funcionamiento
  }

  // Si el sistema está activo y el sensor PIR detecta movimiento
  if (sistemaActivo){
    if(digital == HIGH){
      ultimaDeteccion = millis(); // Marcamos el momento en el que el sensor PIR detectó por última vez
      Serial.println("Movimiento detectado, encendiendo iluminación");
      rgb(HIGH, HIGH, HIGH); // Encendemos todos los LEDs del RGB para que la iluminación sea blanca
    }
  }
  
  // Si han pasado 5 segundos desde la última detección
  if (millis() - ultimaDeteccion >= 5000){
    Serial.println("Apagando iluminación");
    rgb(LOW, LOW, LOW); // Apagamos todos los LEDs del RGB 
  }

  // Si han pasado 30 segundos desde que se activó el sistema
  if (millis() - tiempoInicio >= 30000){
    sistemaActivo = false; // Establecemos el sistema como inactivo
    Serial.println("Sistema de iluminación inteligente DESACTIVADO (30 segundos transcurridos)");
    digitalWrite(ledG, LOW); // Apagamos el testigo
    rgb(LOW, LOW, LOW); // Apagamos toda la iluminación
  }
  delay(50); 
}

// Función sencilla que puede cambiar el usuario para encender unos u otros LEDs del RGB
void rgb(int R, int G, int B){
  digitalWrite(ledR_RGB , R);
  digitalWrite(ledG_RGB, G);
  digitalWrite(ledB_RGB, B);
}
