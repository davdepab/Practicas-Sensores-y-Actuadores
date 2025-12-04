int analogPin = A0; // Pin del sensor de Fuerza (Analógico)
int PIR = 8; // Pin del sensor de presencia

int ledG = 4;
int ledR_RGB = 5;
int ledG_RGB = 6;
int ledB_RGB = 7; // LEDs

bool sistemaActivo = false; // Establecemos por defecto el sistema como inactivo
unsigned long tiempoInicio; // Usar unsigned long para millis()
unsigned long ultimaDeteccion; // Usar unsigned long para millis()

bool movimientoDetectado = false;
bool iluminacionEncendida = false;
bool seleccionMenu = false;

String input;

void setup() {
  // Inicialización y E/S
  pinMode(ledG, OUTPUT);
  pinMode(ledR_RGB, OUTPUT);
  pinMode(ledG_RGB, OUTPUT);
  pinMode(ledB_RGB, OUTPUT);
  pinMode(PIR, INPUT);
  // No es necesario declarar el pin análogico como E/S ya que es únicamente un INPUT
  Serial.begin(9600);
  Serial.println("\nPresione el sensor de presión para activar el sistema de iluminación");
}

void loop() {

  int analog = analogRead(analogPin); // Lectura del sensor de fuerza
  int digital = digitalRead(PIR); // Lectura del sensor PIR

  // Si el sensor de presión detecta una fuerza razonable y el sistema está inactivo
  if (analog >= 500 && !seleccionMenu){
    seleccionMenu = true;
    Serial.println("Seleccione modo (1/2/3):");
    Serial.println("1. Modo de ahorro de energía");
    Serial.println("2. Modo Normal");
    Serial.println("3. Modo permanente");
    tiempoInicio = millis();
  }

  if(seleccionMenu){
    if (Serial.available() > 0) { // Cuando haya datos que leer (>0)...
    input = Serial.readStringUntil ('\n'); // Lee la entrada hasta que haya un salto de línea
    if(input == "1"){
      tiempoInicio = millis(); // Comenzamos a contar el tiempo. También sirve como reincio del tiempo al reiniciar el sistema.
      ultimaDeteccion = millis(); // Solo es importante una vez vamos a iniciar el sistema por segunda o más veces en adelante para que el valor se renueve y el programa funcione correctamente.
      Serial.println("Sistema de iluminación inteligente ACTIVADO");
      digitalWrite(ledG, HIGH); // Encendemos LED "testigo" que indica el inicio de los 30 segundos de funcionamiento
      iluminacionEncendida = false; // Reset del estado de iluminación
      movimientoDetectado = false; // Reset del estado de movimiento
          if(digital == HIGH){
            ultimaDeteccion = millis(); // Marcamos el momento en el que el sensor PIR detectó por última vez
            
            // Como el movimientoDetectado y la iluminaciónEncendida la hemos establecido como false en el paso anterior se ejecutarán en cuanto el sensor PIR detecte presencia
            if (!movimientoDetectado) {
              Serial.println("Movimiento detectado, encendiendo iluminación");
              movimientoDetectado = true;
            }
            
            if (!iluminacionEncendida) {
              rgb(HIGH, HIGH, HIGH); // Encendemos todos los LEDs del RGB para que la iluminación sea blanca
              iluminacionEncendida = true;
            }
            }
            // Si han pasado 5 segundos desde la última detección y la iluminación está encendida
            else if (millis() - ultimaDeteccion >= 3000 && iluminacionEncendida) {
            Serial.println("Apagando iluminación hasta nueva detección");
            rgb(LOW, LOW, LOW); // Apagamos todos los LEDs del RGB 
            movimientoDetectado = false;
            iluminacionEncendida = false;
          }

      } else if (input == "2"){
        tiempoInicio = millis(); // Comenzamos a contar el tiempo. También sirve como reincio del tiempo al reiniciar el sistema.
        ultimaDeteccion = millis(); // Solo es importante una vez vamos a iniciar el sistema por segunda o más veces en adelante para que el valor se renueve y el programa funcione correctamente.
        Serial.println("Sistema de iluminación inteligente ACTIVADO");
        digitalWrite(ledG, HIGH); // Encendemos LED "testigo" que indica el inicio de los 30 segundos de funcionamiento
        iluminacionEncendida = false; // Reset del estado de iluminación
        movimientoDetectado = false; // Reset del estado de movimiento
          if(digital == HIGH){
            ultimaDeteccion = millis(); // Marcamos el momento en el que el sensor PIR detectó por última vez
            
            // Como el movimientoDetectado y la iluminaciónEncendida la hemos establecido como false en el paso anterior se ejecutarán en cuanto el sensor PIR detecte presencia
            if (!movimientoDetectado) {
              Serial.println("Movimiento detectado, encendiendo iluminación");
              movimientoDetectado = true;
            }
            
            if (!iluminacionEncendida) {
              rgb(HIGH, HIGH, HIGH); // Encendemos todos los LEDs del RGB para que la iluminación sea blanca
              iluminacionEncendida = true;
            }
            }
            // Si han pasado 5 segundos desde la última detección y la iluminación está encendida
            else if (millis() - ultimaDeteccion >= 10000 && iluminacionEncendida) {
            Serial.println("Apagando iluminación hasta nueva detección");
            rgb(LOW, LOW, LOW); // Apagamos todos los LEDs del RGB 
            movimientoDetectado = false;
            iluminacionEncendida = false;
          }

      }else if (input == "3"){
      tiempoInicio = millis(); // Comenzamos a contar el tiempo. También sirve como reincio del tiempo al reiniciar el sistema.
      ultimaDeteccion = millis(); // Solo es importante una vez vamos a iniciar el sistema por segunda o más veces en adelante para que el valor se renueve y el programa funcione correctamente.
      Serial.println("Sistema de iluminación inteligente ACTIVADO");
      digitalWrite(ledG, HIGH); // Encendemos LED "testigo" que indica el inicio de los 30 segundos de funcionamiento
      iluminacionEncendida = false; // Reset del estado de iluminación
      movimientoDetectado = false; // Reset del estado de movimiento
          if(digital == HIGH){
            ultimaDeteccion = millis(); // Marcamos el momento en el que el sensor PIR detectó por última vez
            
            // Como el movimientoDetectado y la iluminaciónEncendida la hemos establecido como false en el paso anterior se ejecutarán en cuanto el sensor PIR detecte presencia
            if (!movimientoDetectado) {
              Serial.println("Movimiento detectado, encendiendo iluminación");
              movimientoDetectado = true;
            }
            
            if (!iluminacionEncendida) {
              rgb(HIGH, HIGH, HIGH); // Encendemos todos los LEDs del RGB para que la iluminación sea blanca
              iluminacionEncendida = true;
            }
          }
      }
  }

    
    // Si han pasado 30 segundos desde que se activó el sistema
    if (millis() - tiempoInicio >= 30000){
      Serial.println("Sistema de iluminación inteligente DESACTIVADO (30 segundos transcurridos)");
      sistemaActivo = false; // Establecemos el sistema como inactivo
      digitalWrite(ledG, LOW); // Apagamos el testigo
      rgb(LOW, LOW, LOW); // Apagamos toda la iluminación
    }
  }
}

// Función sencilla que puede cambiar el usuario para encender unos u otros LEDs del RGB
void rgb(int R, int G, int B){
  digitalWrite(ledR_RGB , R);
  digitalWrite(ledG_RGB, G);
  digitalWrite(ledB_RGB, B);
}