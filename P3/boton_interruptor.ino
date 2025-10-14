const byte botonPin = 2;
volatile bool pulsado = false;
int contador = 0;
unsigned long  lastTime = 0;    // Tiempo en milisegundos de la última pulsación
unsigned long antiBounceTime = 50;  // Tiempo mínimo entre las pulsaciones para evitar rebotes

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
    pulsado = false;     // Señala que no ha habido pulsación
  }
}

void interrupcionBoton() {
  unsigned long arduinoTime = millis();  // arduinoTime obtiene el tiempo actual desde que arrancó el Arduino

  // Si la diferencia entre el tiempo (desde que arrancó el Arduino) y el tiempo de la última pulsación es mayor 
  // que el tiempo mínimo entre las pulsaciones, la pulsación es válida y no un rebote
  if (arduinoTime - lastTime > antiBounceTime) {
    pulsado = true;       
    antiBounceTime = arduinoTime;
  }
}
