const byte botonPin1 = 2;
const byte botonPin2 = 3;
const byte ledPin1 = 11;
const byte ledPin2 = 10;

bool pulsado1 = false;
bool pulsado2 = false;
int contador = 0;

unsigned long tiempoDebounce = 50; // milisegundos
unsigned long ultimoTiempo1 = 0;
unsigned long ultimoTiempo2 = 0;

void setup() {
  pinMode(botonPin1, INPUT_PULLUP);
  pinMode(botonPin2, INPUT_PULLUP);
  pinMode(ledPin1, OUTPUT);         
  pinMode(ledPin2, OUTPUT);   
  Serial.begin(9600);
}

void loop() {
  unsigned long tiempoActual = millis();

  // Botón 1 con debounce
  if (digitalRead(botonPin1) == LOW && (tiempoActual - ultimoTiempo1 > tiempoDebounce)) {
    if (!pulsado1) {
      contador++;
      Serial.print("Se enciende LED 1: ");
      Serial.println(contador);
      digitalWrite(ledPin1, HIGH);
      pulsado1 = true;
      ultimoTiempo1 = tiempoActual;
    }
  } else if (digitalRead(botonPin1) == HIGH) {
    digitalWrite(ledPin1, LOW);
    pulsado1 = false;
  }

  // Botón 2 con debounce
  if (digitalRead(botonPin2) == LOW && (tiempoActual - ultimoTiempo2 > tiempoDebounce)) {
    if (!pulsado2) {
      contador++;
      Serial.print("Se enciende LED 2: ");
      Serial.println(contador);
      digitalWrite(ledPin2, HIGH);
      pulsado2 = true;
      ultimoTiempo2 = tiempoActual;
    }
  } else if (digitalRead(botonPin2) == HIGH) {
    digitalWrite(ledPin2, LOW);
    pulsado2 = false;
  }
}