int digital = 3;

void setup() {
  pinMode(digital, INPUT);
  Serial.begin(9600);
}

void loop() {
  
  int humedad = digitalRead(digital);
  
  if (humedad == 0){
    Serial.print("La humedad del suelo (");
    Serial.print (humedad);
    Serial.println (") ES SUFICIENTE según al umbral establecido");
  }else{
    Serial.print("La humedad del suelo (");
    Serial.print (humedad);
    Serial.println (") NO ES SUFICIENTE según al umbral establecido");
  }
  delay(1000);
}
