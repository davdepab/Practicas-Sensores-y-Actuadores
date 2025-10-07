const int redPin = 9;
const int bluePin = 10;
const int greenPin = 11; // Declaramos y asignamos como constante los pines 9, 10 y 11 a los LEDs 


void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT); // Declaramos los LEDs como salida
  digitalWrite(redPin, HIGH);
  digitalWrite(greenPin, HIGH);
  digitalWrite(bluePin, HIGH); // Asignamos el valor HIGH (5V) de partida ya que al ser un LED RGB de ánodo común la referencia de 5V apaga el LED
}

// Función para encender
void encenderColor ( int pin ) {
digitalWrite ( pin , LOW ); // Como habiamos dicho, el valor LOW (0V) enciende el LED
}

// Función para apagar
void apagarColor (int pin) {
digitalWrite (pin , HIGH); // Y el valor HIGH (5V) lo apaga
}

// Funciones para encender 

void rojoON () {
encenderColor (redPin);
}

void verdeON () {
encenderColor (greenPin); 
}

void azulON () {
encenderColor (bluePin);  // Llaman a las funciones de encendido y se les asigna en cada caso un LED (rojo, verde o azul)
}

// Funciones para apagar

void rojoOFF () {
apagarColor (redPin); //
}

void verdeOFF () {
apagarColor (greenPin); 
}

void azulOFF () {
apagarColor (bluePin);  // Llaman a las funciones de apagado y se les asigna en cada caso un LED (rojo, verde o azul)
}

void loop() {

// Demostración del encendido de cada uno de los colores primarios

  rojoON ();
  delay(1000);
  rojoOFF (); // Encendido y apagado LED rojo con breve delay

  verdeON ();
  delay(1000);
  verdeOFF (); // Encendido y apagado LED verde con breve delay

  azulON ();
  delay(1000);
  azulOFF (); // Encendido y apagado LED azul con breve delay
}
