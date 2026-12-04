const int redPin = 9;
const int bluePin = 10;
const int greenPin = 11;  // Declaramos y asignamos como constante los pines PWM 9, 10 y 11 a los LEDs 

String input; // Declaramos la entrada como un string (R1, R0, G1, B0...)

void setup () {
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT); // Declaramos los LEDs como salida
  digitalWrite(redPin, HIGH);
  digitalWrite(greenPin, HIGH);
  digitalWrite(bluePin, HIGH); // Asignamos el valor HIGH (5V) de partida ya que al ser un LED RGB de ánodo común la referencia de 5V apaga el LED
  Serial.begin (9600); // Iniciamos el monitor serial a 9600 baudios
  Serial.println ( "\n" );
  Serial.println("ELIGE UN VALOR:");
  Serial.println ( "\n" );
  Serial.println ( "ROJO" );
  Serial.println ( "ENCENDIDO : R1" );
  Serial.println ( "APAGADO : R0" );
  Serial.println ( "\n" );
  Serial.println ( "AZUL" );
  Serial.println ( "ENCENDIDO : B1" );
  Serial.println ( "APAGADO : B0" );
  Serial.println ( "\n" );
  Serial.println ( "VERDE" );
  Serial.println ( "ENCENDIDO : G1" );
  Serial.println ( "APAGADO : G0" ); // Instrucciones que le indican al usuario como actuar con la interfaz
}

// Función para encender
void encenderColor(int pin){
digitalWrite(pin, LOW); // Como habiamos dicho, el valor LOW (0V) enciende el LED
}

// Función para apagar
void apagarColor(int pin){
digitalWrite(pin, HIGH); // Y el valor HIGH (5V) lo apaga
}

// Funciones para encender 

void rojoON(){
encenderColor(redPin);
}

void verdeON(){
encenderColor(greenPin); 
}

void azulON(){
encenderColor(bluePin);  // Llaman a las funciones de encendido y se les asigna en cada caso un LED (rojo, verde o azul)
}

// Funciones para apagar

void rojoOFF(){
apagarColor(redPin); //
}

void verdeOFF(){
apagarColor(greenPin); 
}

void azulOFF(){
apagarColor(bluePin);  // Llaman a las funciones de apagado y se les asigna en cada caso un LED (rojo, verde o azul)
}

void loop(){

  if ( Serial.available() > 0) {
    input = Serial.readStringUntil ('\n'); // Lee la entrada hasta que haya un salto de línea, es decir, introducimos la instrucción ej : R1 y será cuando le demos a enter cuando relice la acción (encender el LED rojo)
   
    if(input == "R1"){
      Serial.println("LED ROJO ENCENDIDO");
      rojoON();
    }
    if(input == "R0"){
      Serial.println("LED ROJO APAGADO");
      rojoOFF();
    }
    if(input == "B1"){
      Serial.println("LED AZUL ENCENDIDO");
      azulON();
    }
    if(input == "B0"){
      Serial.println("LED AZUL APAGADO");
      azulOFF();
    }
    if(input == "G1"){
      Serial.println("LED VERDE ENCENDIDO");
      verdeON();
    }
    if(input == "G0"){
      Serial.println("LED VERDE APAGADO");
      verdeOFF();
    }
  }
}
