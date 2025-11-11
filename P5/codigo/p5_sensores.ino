const byte PIN_TRIGGER = 3;
const byte PIN_ECHO = 4;
const float V_SOUND_AIR = 0.0343f; // cm / us
// Definimos los pines de los LEDs
int ledG =5; // LED verde
int ledY = 6; // LED amarillo
int ledR = 7; // LED rojo


float distance = 0.0f;
long duration = 0;

void setup() {
  Serial.begin(9600); // Start serial communication
  pinMode(PIN_TRIGGER, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  pinMode(ledG, OUTPUT);
  pinMode(ledY, OUTPUT);
  pinMode(ledR, OUTPUT); // Establecemos los LEDs como salida

  // Ensure LOW in trigger at start
  digitalWrite(PIN_TRIGGER, LOW);
  Serial.println("Waiting 2 seconds to stabilize ultrasonic sensor...");
  delay(2000);
}

void loop() {
  
  medicion(); // Necesitamos una primera medición para entrar a uno de los bucles 

  while (distance >= 30 && distance <= 50) { // Mientras haya una distancia >=30 Cm y <=50 Cm:
    funcionLed(ledG); // Llamamos al LED verde en la función de encendido de LED
    medicion(); // Llamamos a la función de medición de distancia
  }

  while (distance >= 10 && distance < 30) { // Mientras haya una distancia >=10 Cm y <30 Cm:
    funcionLed(ledY); // Llamamos al LED amarillo en la función de encendido de LED
    medicion(); // Llamamos a la función de medición de distancia
  }

  while (distance >= 2 && distance < 10) { // Mientras haya una distancia >=2 Cm (Aprox. distancia mínima medida) y <10 Cm:
    funcionLed(ledR); // Llamamos al LED rojo en la función de encendido de LED
    medicion(); // Llamamos a la función de medición de distancia
  }
}

int medicion() {  // Mide la distancia del sensor de ultrasónido a un objeto 
  // Pulse generation in trigger
  digitalWrite(PIN_TRIGGER, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIGGER, LOW); // Emisión de un pulso ultrasónico durante 10 microsegundos

  // Read pulse duration and compute distance
  duration = pulseIn(PIN_ECHO, HIGH); // Medición de la duración desde que el pulso sale del Trigger y llega al Echo
  distance = duration * V_SOUND_AIR / 2.0f; // Medición de la distancia en función de la duración y la velocidad del sonido en el aire
}

int funcionLed(int led) { // Muestra por pantalla la distancia al objeto y según el argumento que se le de enciende un LED u otro
  digitalWrite(led, HIGH); // Encendido de (ledG, ledY, ledR) dependiendo del argumento de la función
  Serial.print("Distance: ");
  Serial.print(distance, 2); // show 2 decimals
  Serial.println(" cm");
  delay(500); // Wait 0.5 s before next measurement
  digitalWrite(led, LOW); // Aprovechamos el delay de medición de distancia para que solo el LED correspondiente 
  // permanezca encendido hasta que cambiemos de intervalo de distancias
}