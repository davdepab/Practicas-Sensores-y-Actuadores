const byte reedSwitch = 3;
int led = 4;
volatile bool iman = false;

void setup() {
  Serial.begin(9600); // Inicializamos el monitor serie a 9600 baudios
  pinMode(reedSwitch, INPUT); // Establecemos el reedswitch como entrada
  pinMode(led, OUTPUT);
  attachInterrupt(digitalPinToInterrupt(reedSwitch), deteccion, LOW); // Configuración de las interrupciones
  Serial.println("Medición del reed switch iniciada...");
}

void loop() {
  while(iman){
    digitalWrite(led, HIGH);
    Serial.println("Imán detectado");
    iman = false;
  }
  while(digitalRead(reedSwitch)==LOW){
    digitalWrite(led, LOW);
    Serial.println("Imán no detectado");
  }
}

void deteccion() {  
  iman = true;
}