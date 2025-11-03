// --- Configuración del sensor ---
const byte OPTOINTERRUPTOR = 2;  // Pin digital (usa pin con interrupción: 2 o 3 en Arduino UNO)
volatile unsigned int CONTADOR = 0;

const int MUESCAS = 1;   // Número de ranuras del disco
const int SEGUNDOS = 2;  // Intervalo de medición (en segundos)

unsigned long tiempoAnterior = 0;

void setup() {
  Serial.begin(9600);
  pinMode(OPTOINTERRUPTOR, INPUT);

  // Asociamos la interrupción al pin 2 (INT0)
  attachInterrupt(digitalPinToInterrupt(OPTOINTERRUPTOR), contarPulso, FALLING);

  Serial.println("Medidor de RPM iniciado...");
}

// --- Interrupción: se ejecuta cada vez que el sensor detecta un pulso ---
void contarPulso() {
  CONTADOR++;
}

// --- Función para calcular las RPM ---
void calcularRPM(unsigned int pulsos) {
  float rpm = (pulsos * 60.0) / (MUESCAS * SEGUNDOS);
  Serial.print(rpm);
  Serial.println(" revoluciones por minuto (RPM)");
  Serial.print("Pulsos: ");
  Serial.println(pulsos);
}

void loop() {
  unsigned long tiempoActual = millis();

  // Cada SEGUNDOS segundos, calcula y muestra las RPM
  if (tiempoActual - tiempoAnterior >= SEGUNDOS * 1000) {
    noInterrupts();  // Evita que cambie CONTADOR mientras lo copiamos
    unsigned int aux = CONTADOR;
    CONTADOR = 0;
    Serial.println(CONTADOR);
    interrupts();

    calcularRPM(aux);
    tiempoAnterior = tiempoActual;
  }
}
