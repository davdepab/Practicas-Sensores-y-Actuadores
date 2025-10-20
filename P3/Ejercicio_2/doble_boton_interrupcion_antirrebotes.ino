//doble_boton_interrupcion_antirrebotes

const byte boton1 = 2;
const byte boton2 = 3; // pines botones (válidos para interrupciones)
int led1 = 10;
int led2 = 11; // pines LEDs

volatile bool boton1pulsado = false; 
volatile bool boton2pulsado = false; // Establecemos por defecto boton1 y boton2 no pulsado
volatile unsigned long tiempo1 = 0; // Momento en el que se pulsó boton1 por última vez
volatile unsigned long tiempo2 = 0; // Momento en el que se pulsó boton2 por última vez
const unsigned long tiempoMin = 50; // Tiempo mínimo entre pulsaciones válidas (antirrebote)

void setup() {
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(boton1, INPUT);  
  pinMode(boton2, INPUT); // declaración de entradas y salidas
  
  attachInterrupt(digitalPinToInterrupt(boton1), interrupcionBoton1, FALLING);
  attachInterrupt(digitalPinToInterrupt(boton2), interrupcionBoton2, FALLING); // configuración de interrupciones
}

void loop() {

// Control boton1

if (boton1pulsado) { // ¿El boton1 está pulsado?
    digitalWrite(led1, HIGH); // sí -> encender led1
 
    if (digitalRead(boton1) == HIGH) { // ¿El boton1 ya no está pulsado? (no pulsado = HIGH porque es una configuración pull-up (se cierra el circuito conectando a tierra))
        boton1pulsado = false; // sí -> resetear estado de boton1 a "no pulsado"
    }
} else {
    digitalWrite(led1, LOW); // no -> apagar led1
}

// Control boton2

if (boton2pulsado) { // ¿El boton2 está pulsado?
    digitalWrite(led2, HIGH); // sí -> encender led2
 
    if (digitalRead(boton2) == HIGH) { // ¿El boton2 ya no está pulsado? (no pulsado = HIGH porque es una configuración pull-up (se cierra el circuito conectando a tierra))
        boton2pulsado = false; // sí -> resetear estado de boton2 a "no pulsado"
    }
} else {
    digitalWrite(led2, LOW); // no -> apagar led2
}
}

void interrupcionBoton1() {
  if (millis() - tiempo1 > tiempoMin){ // Antirrebote: ignora las pulsaciones que se efectuan en tiempos menores a tiempoMin
    boton1pulsado = true; // si se supera dicho tiempo se establece boton1 como pulsado
    tiempo1 = millis(); // se actualiza al tiempo de la última pulsación válida
  }
}

void interrupcionBoton2() {
  if (millis() - tiempo2 > tiempoMin){ // Antirrebote: ignora las pulsaciones que se efectuan en tiempos menores a tiempoMin
    boton2pulsado = true; // si se supera dicho tiempo se establece boton2 como pulsado
    tiempo2 = millis(); // se actualiza al tiempo de la última pulsación válida
  }
}
