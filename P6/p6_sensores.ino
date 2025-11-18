const byte reedSwitch = 3;
int led = 4;
volatile bool imanDetectado = false;

void setup() {
  Serial.begin(9600);
  pinMode(reedSwitch, INPUT_PULLUP);
  pinMode(led, OUTPUT);
  attachInterrupt(digitalPinToInterrupt(reedSwitch), actualizarEstado, CHANGE);
  Serial.println("Medición del reed switch iniciada...");
}

void loop() {
  if(imanDetectado){
    digitalWrite(led, HIGH);
  } else {
    digitalWrite(led, LOW);
  }
  
  // Solo imprimir cuando cambie el estado para no saturar el puerto serie
  static bool estadoAnterior = imanDetectado;
  if(imanDetectado != estadoAnterior){
    if(imanDetectado){
      Serial.println("Imán detectado - LED ENCENDIDO");
    } else {
      Serial.println("Imán no detectado - LED APAGADO");
    }
    estadoAnterior = imanDetectado;
  }
  
  delay(50);
}

void actualizarEstado() {
  imanDetectado = (digitalRead(reedSwitch) == LOW);
}
