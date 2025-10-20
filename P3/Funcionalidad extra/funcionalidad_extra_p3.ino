
const byte boton1 = 2;
const byte boton2 = 3; // pines botones (válidos para interrupciones)
int led1 = 10;
int led2 = 11; // pines LEDs

volatile bool boton1pulsado = false; 
volatile bool boton2pulsado = false; // Establecemos por defecto boton1 y boton2 no pulsado
volatile unsigned long tiempo1 = 0; // Momento en el que se pulsó boton1 por última vez
volatile unsigned long tiempo2 = 0; // Momento en el que se pulsó boton2 por última vez
const unsigned long tiempoMin = 50; // Tiempo mínimo entre pulsaciones válidas


void setup() {
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(boton1, INPUT);  
  pinMode(boton2, INPUT); // declaración de entradas y salidas
  
  // Interrupciones al pulsar y soltar los botones 
  attachInterrupt(digitalPinToInterrupt(boton1), interrupcionBoton1Pulsado, CHANGE);
  attachInterrupt(digitalPinToInterrupt(boton2), interrupcionBoton2Pulsado, CHANGE); // Utilizamos CHANGE para detectar tanto flancos de subida como de bajada
}

void loop() {

// boton1

if (boton1pulsado) { // ¿El boton1 está pulsado?
    digitalWrite(led1, HIGH); // sí -> encender led1
} else {
    digitalWrite(led1, LOW); // no -> apagar led1
}

// boton2

if (boton2pulsado) { // ¿El boton2 está pulsado?
    digitalWrite(led2, HIGH); // sí -> encender led2
}else {
    digitalWrite(led2, LOW); // no -> apagar led2
}

}

void interrupcionBoton1Pulsado() {
  if (millis() - tiempo1 > tiempoMin && digitalRead(boton1) == LOW){ // tiempo mínimo de antirrebote
    boton1pulsado = true; // si se pulsa el botón y se supera dicho tiempo se establece boton2 como pulsado
  }else{
    boton1pulsado = false; // si no se supera el tiempo o se deja de pulsar el boton2 se establece como no pulsado
  }
    tiempo1 = millis(); // se actualiza al tiempo de la última pulsación válida
  }


void interrupcionBoton2Pulsado() {
  if (millis() - tiempo2 > tiempoMin && digitalRead(boton2) == LOW){ // tiempo mínimo de antirrebote
    boton2pulsado = true; // si se pulsa el botón y se supera dicho tiempo se establece boton2 como pulsado
  }else{
    boton2pulsado = false; // si no se supera el tiempo o se deja de pulsar el boton2 se establece como no pulsado
  }
    tiempo2 = millis(); // se actualiza al tiempo de la última pulsación válida
  }

