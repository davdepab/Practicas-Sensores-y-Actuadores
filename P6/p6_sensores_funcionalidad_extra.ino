const byte reedSwitch = 3;      // Pin del sensor magnético (reed switch)
int led = 4;                    // Pin de LED principal (no se usa en la alarma)
volatile bool imanDetectado = false;  // Bandera ATÓMICA que indica si el imán está detectado
                                     // 'volatile' porque se modifica en una interrupción
volatile bool alarmaActivada = false; // Bandera para controlar si la alarma debe estar activa
int ledR = 5;                   // Pin del LED rojo
int ledB = 6;                   // Pin del LED azul  
int buzzer = 9;                 // Pin del buzzer

unsigned long tiempoAnterior = 0;      // Marca de tiempo para el último cambio de estado
const unsigned long intervaloAlarma = 100; // Intervalo de parpadeo: 100ms (0.1 segundos)
bool estadoLedAlarma = false;          // Estado actual de los LEDs (true=rojo, false=azul)


void setup() {
  Serial.begin(9600);           // Inicia comunicación serial para monitoreo
  // Configuramos todos los pines como salidas o entradas
  pinMode(reedSwitch, INPUT);   // Sensor como entrada
  pinMode(led, OUTPUT);         // LED principal como salida
  pinMode(ledR, OUTPUT);        // LED rojo como salida  
  pinMode(ledB, OUTPUT);        // LED azul como salida
  pinMode(buzzer, OUTPUT);      // Buzzer como salida
  
  // Configuración interrupción
  // Cuando el pin 3 cambia de estado (HIGH→LOW o LOW→HIGH), ejecuta actualizarEstado()
  attachInterrupt(digitalPinToInterrupt(reedSwitch), actualizarEstado, CHANGE);
  
  Serial.println("Medición del reed switch iniciada...");
}


void loop() {
  // Control de cambios de estado del imán
  static bool estadoAnterior = imanDetectado;  // Guarda el último estado conocido
  
  // Si el estado del imán cambió desde la última verificación
  if(imanDetectado != estadoAnterior){
    
    if(imanDetectado){
      // IMÁN DETECTADO (reed switch activado)
      Serial.println("Imán detectado");
      apagarAlarma();  // Desactiva toda la alarma y apaga LEDs/buzzer
    } else {
      // IMÁN NO DETECTADO (reed switch desactivado)  
      Serial.println("Imán no detectado");
      alarmaActivada = true;    // Activa el sistema de alarma
      tiempoAnterior = millis(); // Reinicia el contador de tiempo para el parpadeo
    }
    
    estadoAnterior = imanDetectado;  // Actualiza el estado anterior
  }

// Esta función se ejecuta AUTOMÁTICAMENTE cuando el reed switch cambia de estado
// Es MUY RÁPIDA y no debe tener delays ni operaciones lentas
void actualizarEstado() {
  // Si el reed switch está en LOW, significa que el imán está cerca
  // Si está en HIGH, el imán se alejó
  imanDetectado = (digitalRead(reedSwitch) == LOW);
}


// Si la alarma está activada se ejecuta la función de alarma
  if(alarmaActivada){
    alarma();  // Esta función se llama repetidamente pero NO BLOQUEA
  }
  
  delay(50);  // Pequeña pausa para estabilidad (NO bloquea la alarma)
}


// FUNCIÓN DE ENCENDIDO DE ALARMA 
// Controla el parpadeo alternado entre LED rojo y azul + buzzer
void alarma(){
  unsigned long tiempoActual = millis();  // Obtiene el tiempo actual
  
  // Verifica si ha pasado el intervalo de tiempo definido (100ms)
  if(tiempoActual - tiempoAnterior >= intervaloAlarma){
    
    // Se alterna entre dos estados
    estadoLedAlarma = !estadoLedAlarma;  // Cambia true a false
    
    if(estadoLedAlarma){
      // ESTADO 1: LED ROJO ENCENDIDO + BUZZER SONANDO
      digitalWrite(ledR, HIGH);
      digitalWrite(buzzer, HIGH);
      digitalWrite(ledB, LOW);
    } else {
      // ESTADO 2: LED AZUL ENCENDIDO + BUZZER APAGADO  
      digitalWrite(ledR, LOW);
      digitalWrite(buzzer, LOW);
      digitalWrite(ledB, HIGH);
    }
    
    // Actualiza el tiempo del último cambio
    tiempoAnterior = tiempoActual;
  }
}

// FUNCIÓN DE APAGADO DE ALARMA
// Se llama cuando el imán vuelve a ser detectado
void alarmaOFF(){
  alarmaActivada = false;     // Desactiva la bandera de alarma
  
  // Apaga todos los elementos de la alarma
  digitalWrite(ledR, LOW);    // LED rojo apagado
  digitalWrite(ledB, LOW);    // LED azul apagado  
  digitalWrite(buzzer, LOW);  // Buzzer silenciado
}
