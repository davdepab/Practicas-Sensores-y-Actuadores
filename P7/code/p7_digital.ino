int digital = 3; // Pin D0 del sensor al 3 de arduino

void setup() {
  // Inicialización
  pinMode(digital, INPUT);
  Serial.begin(9600);
}

void loop() {
  
  int humedad = digitalRead(digital); // Establecemos la humedad como la lectura del pin digital
  
  if (humedad == 0){ // Si la lectura es 0 significa que el sensor está detectando humedad
    Serial.print("La humedad del suelo (");
    Serial.print (humedad);
    Serial.println (") ES SUFICIENTE según al umbral establecido"); // Imprimimos valor del pin y mensaje de que la humedad es suficiente
  }else{ // Una lectura de 1 significa que no hay conexión entre los electródos y por tanto la humedad es nula
    Serial.print("La humedad del suelo (");
    Serial.print (humedad);
    Serial.println (") NO ES SUFICIENTE según al umbral establecido"); // Imprimimos valor del pin y mensaje de humedad insuficiente
  }
  delay(1000); // Delay de 1 segundo entre medidas
}
