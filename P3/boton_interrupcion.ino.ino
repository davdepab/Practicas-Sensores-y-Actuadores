const byte botonPin = 2;   
volatile bool pulsado = false;
int contador = 0;
unsigned long time1 = 0;  // Último tiempo en que se pulsó
unsigned long time2 = 50;           // 50 ms de margen

void setup() {
  Serial.begin(9600);
  pinMode(botonPin, INPUT_PULLUP);  // Usas resistencia pull-up externa
  attachInterrupt(digitalPinToInterrupt(botonPin), interrupcionBoton, FALLING);
}

void loop() {
  if (pulsado) {
    contador++;
    Serial.print("Pulsacion boton: ");
    Serial.println(contador);
    pulsado = false;  // Reset del estado del botón
  }
}

// Función llamada por la interrupción
void interrupcionBoton() {
  unsigned long actualTime = millis();

  if (actualTime - time1 > time2) {
    pulsado = true;
    time1 = actualTime;
  }
}