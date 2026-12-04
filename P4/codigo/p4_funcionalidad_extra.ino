const byte colector = 2; // Pin al colector del optointerruptor
volatile unsigned long pulsos = 0; // Inicializamos el número de pulsos a 0
const int muescas = 1; // Número de muescas
const unsigned long tiempoMedicion = 10000; // 10 segundos

// Variables para antirrebote
volatile unsigned long ultimoTiempoPulso = 0;
const unsigned long tiempoMinimoEntrePulsos = 50; // 50ms mínimo entre pulsos válidos

void setup() {
  Serial.begin(9600); // Inicializamos el monitor serie a 9600 baudios
  pinMode(colector, INPUT); // Establecemos el colector como entrada
  attachInterrupt(digitalPinToInterrupt(colector), contarPulso, FALLING); // Configuración de las interrupciones
  Serial.println("Medición de velocidad angular iniciada...");
  ultimoTiempoPulso = millis(); // Inicializamos el temporizador
}

void loop() {
  pulsos = 0;
  ultimoTiempoPulso = millis(); // Reiniciar el temporizador para nueva medición
  unsigned long tiempoInicio = millis(); // Establecemos el tiempoInicio como el tiempo actual en ese momento
  
  while (millis() - tiempoInicio < tiempoMedicion); // Espera 10 segundos

  calcularRPM(pulsos); // Llamamos a la función que calcula el RPM y muestra los pulsos
  delay(100); // Pequeño delay entre mediciones
}

void contarPulso() {
  unsigned long tiempoActual = millis();
  
// Antirrebote: solo contar si ha pasado el tiempo mínimo desde el último pulso
  if (tiempoActual - ultimoTiempoPulso > tiempoMinimoEntrePulsos) {
    pulsos++; // El pulso es válido -> añadimos uno al contador
    ultimoTiempoPulso = tiempoActual; // Actualizar el tiempo del último pulso válido
  }
// Si no cumple la condición, se ignora el pulso (rebote)
}

void calcularRPM(unsigned long pulsos) { // Declaramos los pulsos como argumento de la función
  float rpm = (pulsos * 60.0 * 1000.0) / (muescas * tiempoMedicion); // nº de pulsos * 60 segundos * 1000(porque el tiempoMedicion está en milisegundos) / nº muescas * tiempo de medición
  Serial.print("Pulsos: ");
  Serial.println(pulsos);
  Serial.print("Velocidad: ");
  Serial.print(rpm);
  Serial.println(" RPM");
  Serial.println("----------------------"); // Mostrar por pantalla el número de pulsos detectados y el RPM
}
