const byte botonPin = 2;
volatile bool pulsado = false;
int contador = 0;
unsigned long time1 = 0;
unsigned long time2 = 50;  

void setup() {
  Serial.begin(9600);
  pinMode(botonPin, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(botonPin), interrupcionBoton, FALLING);
}

void loop() {
  if (pulsado) {
    contador++;
    Serial.println("Pulsacion boton: ");
    Serial.println(contador);
    pulsado = false;  
  }
}

void interrupcionBoton() {
  unsigned long time3 = millis();
  if (time3 - time1 > time2) {
    pulsado = true;
    time2 = time3;
  }
}