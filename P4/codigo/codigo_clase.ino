const byte sensorPin = 2;   // Pin de entrada del optointerruptor al colector (cable azul)
volatile unsigned long pulsos = 0;  // Contador de pulsos 
const int muescas = 1;      // Número de muescas del disco
const unsigned long tiempoMedicion = 10000; // 10 segundos
unsigned long t = 0;
const unsigned long tiempoMin = 50;

void setup() {
  Serial.begin(9600);
  pinMode(sensorPin, INPUT);  // Activamos resistencia pull-up interna
  attachInterrupt(digitalPinToInterrupt(sensorPin), contarPulso, CHANGE);
  Serial.println("Medición de velocidad angular iniciada...");

}

void loop() {
  pulsos = 0;  // Reiniciamos el contador
  unsigned int tiempoInicio = millis();
  while (millis() - tiempoInicio < tiempoMedicion);
  // Cálculo de RPM
  float vueltas = (float)pulsos / (2.0 * muescas); 
  float rpm = (vueltas * 60.0 * 1000.0) / tiempoMedicion;

  Serial.print("Pulsos detectados: ");
  Serial.println(pulsos);
  Serial.print("Velocidad angular: ");
  Serial.print(rpm);
  Serial.println(" RPM");
  
}


void contarPulso() {
  pulsos = true; 

  if(millis() - t > tiempoMin){
  pulsos++; // Cada cambio de flanco aumenta el contador
  t  = millis();
  }
}




  //unsigned long tInicio = millis();
  
  // Esperamos 10 segundos (o el tiempo que quieras medir)
 // while (millis() - tInicio < tiempoMedicion);

  // Desactivamos interrupciones para leer con seguridad
  //noInterrupts();
  //unsigned long totalPulsos = pulsos;
  //interrupts();
