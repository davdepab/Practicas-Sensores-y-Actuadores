const byte botonPin = 2;   
volatile bool pulsado = false;
int contador = 0;
unsigned long time1; 

void setup() {
  Serial.begin(9600);
  pinMode(botonPin, INPUT);
  attachInterrupt(digitalPinToInterrupt(botonPin), interrupcionBoton, FALLING);
}

void loop() {
  if (pulsado) {
      time1 = millis();
      contador++;
      Serial.println(contador);
      Serial.println("Pulsaciones botón");
      pulsado = false;  // Reset estado del boton
    }
}

// Función llamada por la interrupción
void interrupcionBoton() {
    pulsado = true;
}
