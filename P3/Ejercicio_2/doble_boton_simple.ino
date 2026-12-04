const byte boton1 = 2;
const byte boton2 = 3;
const byte led1 = 10;
const byte led2 = 11;   // Asignación de pines

bool pulsado1 = false;
bool pulsado2 = false;  // Establecemos por defecto pulsado como "falso"
int contador = 0;   // Inicializamos un contador a 0

void setup() {
  pinMode(boton1, INPUT);   
  pinMode(boton2, INPUT);  // Declaramos botones como entradas
  pinMode(led1, OUTPUT);         
  pinMode(led2, OUTPUT);   // Declaramos LEDs como salidas
  Serial.begin(9600);   // Inicialización del monitor serie
}

void loop() {

  // Lee constantemente la entrada y cumple la condición cuando se pulsa el boton1(HIGH->LOW) (POLLING)
  if (digitalRead(boton1) == LOW) {
    // Si se ha pulsado boton1, se enciende led1 y se incrementa el contador
    if (!pulsado1) { 
      contador++;  
      Serial.print("Se enciende LED 1: ");  
      Serial.println(contador);
      digitalWrite(led1, HIGH);
      pulsado1 = true;
      
    }
  } else if (digitalRead(boton1) == HIGH) {   // Si se deja de pulsar el boton o no está pulsado, el LED se apaga
    digitalWrite(led1, LOW);
    pulsado1 = false;
  }

  //  IGUAL QUE EL ANTERIOR
  if (digitalRead(boton2) == LOW) {
    if (!pulsado2) {
      contador++;
      Serial.print("Se enciende LED 2: ");
      Serial.println(contador);
      digitalWrite(led2, HIGH);
      pulsado2 = true;
      
    }
  } else if (digitalRead(boton2) == HIGH) {
    digitalWrite(led2, LOW);
    pulsado2 = false;
  }
}
