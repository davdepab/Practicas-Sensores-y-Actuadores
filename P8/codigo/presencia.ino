int ledG = 4;
int ledR = 6; // LEDs
int PIR = 7; // Pin de entrada de señal digital PIR

void setup() {
  // Inicialización y E/S 
  pinMode(ledG, OUTPUT);
  pinMode(ledR, OUTPUT);
  pinMode (PIR, INPUT);
  Serial.begin(9600);
}

void loop() {
  // Imprimimos por pantalla si se detecta presencia o no según el valor de entrada
  int digital = digitalRead(PIR); 
  Serial.print("| Digital: ");
  Serial.print(digital);
  Serial.print(" | Presencia: ");
  if (digital == 1) {
    Serial.println("SE DETECTA PRESENCIA");
    led(HIGH, LOW); // Presencia detectada -> LED verde encendido, LED rojo apagado
  }else {
    Serial.println("NO SE DETECTA PRESENCIA");
    led(LOW, HIGH); // Presencia detectada -> LED verde apagado, LED rojo encendido
  }
}

// Función sencilla que puede cambiar el usuario para encender unos u otros LEDs
int led(int G, int R){
  digitalWrite(ledG, G);
  digitalWrite(ledR, R);
}
