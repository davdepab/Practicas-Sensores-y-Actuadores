const byte boton1 = 2;
const byte boton2 = 3;
int led1 = 10;
int led2 = 11;
int pin;

volatile bool boton1pulsado = false;
volatile bool boton2pulsado = false;
volatile unsigned long tiempo1 = 0; // Momento en el que se pulsó boton1 por última vez
volatile unsigned long tiempo2 = 0; // Momento en el que se pulsó boton2 por última vez
const unsigned long tiempoMin = 50; // Tiempo mínimo entre pulsaciones válidas

void setup() {
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(boton1, INPUT);  
  pinMode(boton2, INPUT);  
  
  attachInterrupt(digitalPinToInterrupt(boton1), interrupcionBoton1, FALLING);
  attachInterrupt(digitalPinToInterrupt(boton2), interrupcionBoton2, FALLING);
}

void loop() {
  // LED 1 se enciende únicamente mientras boton1 está pulsado
  if (boton1pulsado && digitalRead(boton1) == LOW) {
      digitalWrite(led1, HIGH);
    }else{
      digitalWrite(led1, LOW);
      boton1pulsado=false;
  }

  // LED 2 se enciende únicamente mientras boton2 está pulsado
  if (boton2pulsado && digitalRead(boton2) == LOW) {
      digitalWrite(led2, HIGH);
    }else{
      digitalWrite(led2, LOW); 
      boton2pulsado=false;
  }
}
void interrupcionBoton1() {
  if (millis() - tiempo1 > tiempoMin){
    boton1pulsado = true;
    tiempo1 = millis();
  }
}
void interrupcionBoton2() {
  if (millis() - tiempo2 > tiempoMin){
    boton2pulsado = true;
    tiempo2 = millis();
  }
}



