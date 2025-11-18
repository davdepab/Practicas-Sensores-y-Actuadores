const byte reedSwitch = 3;
int led = 4;
volatile bool imanDetectado = false;
int ledR = 5;
int ledB = 6; 

void setup() {
  Serial.begin(9600);
  pinMode(reedSwitch, INPUT);
  pinMode(led, OUTPUT);
  attachInterrupt(digitalPinToInterrupt(reedSwitch), actualizarEstado, CHANGE);
  Serial.println("Medición del reed switch iniciada...");
}

void loop() {

  
  // Solo imprimir cuando cambie el estado para no saturar el puerto serie
  static bool estadoAnterior = imanDetectado;
  if(imanDetectado != estadoAnterior){
    if(imanDetectado){
      Serial.println("Imán detectado");
    } else {
      Serial.println("Imán no detectado");
      alarma();
    }
    estadoAnterior = imanDetectado;
  }
  
  delay(50);
}

void actualizarEstado() {
  imanDetectado = (digitalRead(reedSwitch) == LOW);
}

void alarma(){
  digitalWrite(ledR, HIGH);
  delay(50);
  digitalWrite(ledB, HIGH);
  delay(50);
}