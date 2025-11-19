const byte reedSwitch = 3; // Pin reed switch
volatile bool imanDetectado = false;  // Establecemos por defecto la detección del imán como falsa
volatile bool alarmaActivada = true; // Y la activación de la alarma como verdadera para partir de una alarma encendida y no tener que provocar el cambio de estado manualmente
int ledR = 5; // Pin LED rojo
int ledB = 6; // Pin LED azul  
int buzzer = 7; // Pin buzzer

unsigned long tiempoAnterior = 0; // Tiempo del último cambio de estado (inicializado a cero)
const unsigned long intervaloAlarma = 100; // Intervalo de parpadeo = 100ms
bool estadoLedAlarma = false; // Estado actual de los LEDs (true=rojo, false=azul) -> según la función que hemos definido

// Para debouncing
unsigned long ultimaInterrupcion = 0;
const unsigned long tiempoAntirrebote = 50;

void setup() {
  Serial.begin(9600); // Inicialización monitor serie a 9600 baudios
  pinMode(reedSwitch, INPUT); // Reedswitch entrada
  pinMode(ledR, OUTPUT);       
  pinMode(ledB, OUTPUT);       
  pinMode(buzzer, OUTPUT); // LEDs y buzzer salidas 

  attachInterrupt(digitalPinToInterrupt(reedSwitch), actualizarEstado, CHANGE); // Configuración de inerrupción

  Serial.println("\nINTRUSIÓN DETECTADA - ACTIVANDO ALARMA"); // Mensaje inicial
}

void loop() {
  // Control de cambios de estado del imán
  static bool estadoAnterior = imanDetectado;  // Guarda el último estado conocido
  // Si el estado del imán cambió desde la última verificación
  if(imanDetectado != estadoAnterior){
    
    if(imanDetectado){
      // IMÁN DETECTADO (reed switch activado)
      Serial.println("Inhibidor de alarma detectado - ALARMA DESACTIVADA");
      alarmaOFF();  // Desactiva toda la alarma y apaga LEDs/buzzer
    } else {
      // IMÁN NO DETECTADO (reed switch desactivado)  
      Serial.println("ALARMA ACTIVADA");
      alarmaActivada = true;    // Activa el sistema de alarma
      tiempoAnterior = millis(); // Reinicia el contador de tiempo para el parpadeo
    }
    
    estadoAnterior = imanDetectado;  // Actualiza el estado anterior
  }

  // Si la alarma está activada se ejecuta la función de alarma
  if(alarmaActivada){
    alarmaON();  // Esta función se llama repetidamente pero NO BLOQUEA
  }
  delay(50);  // Pequeña pausa para estabilidad (NO bloquea la alarma)
}

void actualizarEstado(){
  // Antirrebote
  if(millis() - ultimaInterrupcion > tiempoAntirrebote){
    // Si el reed switch está en LOW, significa que el imán está cerca
    // Si está en HIGH, el imán se alejó
    imanDetectado = (digitalRead(reedSwitch) == HIGH);
    ultimaInterrupcion = millis();
  }
}

// FUNCIÓN DE ENCENDIDO DE ALARMA 
// Controla el parpadeo alternado entre LED rojo y azul + buzzer
void alarmaON(){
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
  alarmaActivada = false; // Desactiva la bandera de alarma
  // Apaga todos los elementos de la alarma
  digitalWrite(ledR, LOW); 
  digitalWrite(ledB, LOW);  
  digitalWrite(buzzer, LOW); 
}
