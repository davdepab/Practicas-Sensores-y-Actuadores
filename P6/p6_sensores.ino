const byte reedSwitch = 3;
int led = 4;
volatile bool iman = false;

void setup() {
  Serial.begin(9600); // Inicializamos el monitor serie a 9600 baudios
  pinMode(reedSwitch, INPUT_PULLUP); // Usar INPUT_PULLUP para evitar estado flotante
  pinMode(led, OUTPUT);
  attachInterrupt(digitalPinToInterrupt(reedSwitch), deteccion, CHANGE); // Usar CHANGE para detectar ambos estados
  Serial.println("Medición del reed switch iniciada...");
}

void loop() {
  if(iman){
    digitalWrite(led, HIGH);
    Serial.println("Imán detectado");
    iman = false; // Resetear la bandera
    delay(500); // Pequeño delay para evitar múltiples lecturas rápidas
  } else {
    digitalWrite(led, LOW);
    // No imprimir constantemente "no detectado" para no saturar el puerto serie
  }
}

void deteccion() {  
  // La interrupción simplemente actualiza la bandera
  iman = true;
}
