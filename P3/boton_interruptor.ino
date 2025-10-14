const byte botonPin = 2;
volatile bool pulsado = false;
int contador = 0;
unsigned long  lastTime = 0;
unsigned long antiBounceTime = 50;  

void setup() {
  Serial.begin(9600);
  pinMode(botonPin, INPUT);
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
  unsigned long actualTime = millis();
  if (actualTime - lastTime > antiBounceTime) {
    pulsado = true;
    antiBounceTime = actualTime;
  }
}
