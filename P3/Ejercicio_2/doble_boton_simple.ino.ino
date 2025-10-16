const byte botonPin1 = 2;
const byte botonPin2 = 3;
const byte ledPin1 = 11;
const byte ledPin2 = 10;

bool pulsado1 = false;
bool pulsado2 = false;
int contador = 0;
unsigned long debounceTime = 50;   // Tiempo de rebote

void setup() {
  pinMode(botonPin1, INPUT_PULLUP);   // Usamos INPUT_PULLUP porque hacemos uso de la resistencia interna de Arduino
  pinMode(botonPin2, INPUT_PULLUP);
  pinMode(ledPin1, OUTPUT);         
  pinMode(ledPin2, OUTPUT);   
  Serial.begin(9600);
}

void loop() {
  unsigned long actualTime = millis();  // Tiempo en milisegundos desde que se enciende el Arduino

  // Entra al bloque sólo si el botón está pulsado y ha pasado el tiempo mínimo para considerarlo una pulsación válida
  if (digitalRead(botonPin1) == LOW && (actualTime > debouncetime)) {
    // Si el pulsado es falso, se enciende el LED 1 y se incrementa el contador
    if (!pulsado1) { 
      contador++;  
      Serial.print("Se enciende LED 1: ");  
      Serial.println(contador);
      digitalWrite(ledPin1, HIGH);
      pulsado1 = true;
      
    }
  } else if (digitalRead(botonPin1) == HIGH) {   // Si no se pulsa el botón, el LED se apaga
    digitalWrite(ledPin1, LOW);
    pulsado1 = false;
  }

  //  IGUAL QUE EL ANTERIOR
  if (digitalRead(botonPin2) == LOW && (actualTime > debounceTime)) {
    if (!pulsado2) {
      contador++;
      Serial.print("Se enciende LED 2: ");
      Serial.println(contador);
      digitalWrite(ledPin2, HIGH);
      pulsado2 = true;
      
    }
  } else if (digitalRead(botonPin2) == HIGH) {
    digitalWrite(ledPin2, LOW);
    pulsado2 = false;
  }
}
