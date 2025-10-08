const int redPin = 9;
const int bluePin = 10;
const int greenPin = 11;  // Declaramos y asignamos como constante los pines PWM 9, 10 y 11 a los LEDs 

int intensidad;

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
  Serial.println("INSTRUCCIONES DE USO:");
  Serial.println ( "\n" );
  Serial.println ( "· Introduzca una de las instrucciones en el teclado y pulse enter para interactuar" );
  Serial.println ( "\n" );
  Serial.println ( "ROJO" );
  Serial.println ( "SELECCIONAR : R" );
  Serial.println ( "APAGADO : R0" );
  Serial.println ( "\n" );
  Serial.println ( "AZUL" );
  Serial.println ( "SELECCIONAR : B" );
  Serial.println ( "APAGADO : B0" );
  Serial.println ( "\n" );
  Serial.println ( "VERDE" );
  Serial.println ( "SELECCIONAR : G" );
  Serial.println ( "APAGADO : G0" ); // Instrucciones que le indican al usuario como actuar con la interfaz
}

// Función de conversión de brillo (255 a 0) --> (0 a 100)
void convertirBrillo(int pin, int brillo) {
  // Aplica directamente el PWM al pin
  analogWrite(pin, 255 - (brillo * 255 / 100));
}

// Función para apagar
void apagarColor(int pin){
digitalWrite(pin, HIGH); // Y el valor HIGH (5V) lo apaga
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

  if (Serial.available() > 0) { // Cuando haya datos que leer (>0)...
    input = Serial.readStringUntil ('\n'); // Lee la entrada hasta que haya un salto de línea, es decir, introducimos la instrucción ej : R1 y será cuando le demos a enter cuando relice la acción (encender el LED rojo)
   
    if(input == "R"){
      Serial.println("\n");
      Serial.println("LED ROJO SELECCIONADO");
      Serial.println("AJUSTE LA INTENSIDAD A SU GUSTO (0 a 100)");
      while (Serial.available() == 0){} // Espera a que haya datos que leer, mientras el buffer esté a 0 no hace nada
      intensidad = Serial.parseInt(); // Lee el valor introducido como intensidad
      if(intensidad>=0 && intensidad<=100) // Si la intensidad tiene un valor entre 0 y 100
      convertirBrillo(redPin, intensidad); // Utiliza la función que convierte los valores (255 a 0) a (0 a 100)  y los aplica al pin del LED seleccionado
      Serial.print("INTENSIDAD ESTABLECDIA A : ");
      Serial.println(intensidad); // Escribe por pantalla la intensidad seleccionada
    }
    if(input == "R0"){
      Serial.println("LED ROJO APAGADO");
      rojoOFF(); // Apaga el LED rojo
    }
    if(input == "B"){
      Serial.println("\n");
      Serial.println("LED AZUL SELECCIONADO");
      Serial.println("AJUSTE LA INTENSIDAD A SU GUSTO (0 a 100)");
      while (Serial.available() == 0){} // Espera a que haya datos que leer, mientras el buffer esté a 0 no hace nada
      intensidad = Serial.parseInt(); // Lee el valor introducido como intensidad
      if(intensidad>=0 && intensidad<=100) // Si la intensidad tiene un valor entre 0 y 100
      convertirBrillo(bluePin, intensidad); // Utiliza la función que convierte los valores (255 a 0) a (0 a 100)  y los aplica al pin del LED seleccionado
      Serial.print("INTENSIDAD ESTABLECDIA A : ");
      Serial.println(intensidad); // Escribe por pantalla la intensidad seleccionada
    }
    if(input == "B0"){
      Serial.println("LED AZUL APAGADO");
      azulOFF(); // Apaga el LED azul
    }
    if(input == "G"){
      Serial.println("\n");
      Serial.println("LED VERDE SELECCIONADO");
      Serial.println("AJUSTE LA INTENSIDAD A SU GUSTO(0 a 100)");
      while (Serial.available() == 0){} // Espera a que haya datos que leer, mientras el buffer esté a 0 no hace nada
      intensidad = Serial.parseInt(); // Lee el valor introducido como intensidad
      if(intensidad>=0 && intensidad<=100) // Si la intensidad tiene un valor entre 0 y 100
      convertirBrillo(greenPin, intensidad); // Utiliza la función que convierte los valores (255 a 0) a (0 a 100)  y los aplica al pin del LED seleccionado
      Serial.print("INTENSIDAD ESTABLECDIA A : ");
      Serial.println(intensidad); // Escribe por pantalla la intensidad seleccionada
    }
    if(input == "G0"){
      Serial.println("LED VERDE APAGADO");
      verdeOFF(); // Apaga el LED verde
    } 
  }
}
