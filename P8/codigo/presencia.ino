int ledG = 4;
int ledR = 6; // LEDs
int PIR = 7; 

void setup() {
  // Inicialización y E/S 
  pinMode(ledG, OUTPUT);
  pinMode(ledR, OUTPUT);
  pinMode (PIR, INPUT);

  // No es necesario declarar el pin análogico como E/S ya que es únicamente un INPUT
  Serial.begin(9600);
}

void loop() {

  int digital = digitalRead(PIR); 
  Serial.print("| Digital: ");
  Serial.print(digital);
  Serial.print(" | Presencia: ");
  if (digital == 1) {
    Serial.println("SE DETECTA PRESENCIA");
    digitalWrite(ledG, HIGH);
    digitalWrite(ledR, LOW);

  }else {
    Serial.println("NO SE DETECTA PRESENCIA");
    digitalWrite(ledG, LOW);
    digitalWrite(ledR, HIGH);

  }
}
// Función sencilla que puede cambiar el usuario para encender unos u otros LEDs
int led(int G, int Y, int R){
  digitalWrite(ledG, G);
  digitalWrite(ledR, R);
}

// Calcula el delay con los valores de la función alarma para que el delay dure siempre 2 segundos
int delayCalculado(int t, int f){
  int d = (t*2+f);
  delay(2000-d);
}