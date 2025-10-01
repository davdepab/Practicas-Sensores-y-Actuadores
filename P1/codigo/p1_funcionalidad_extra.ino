
const int ledPin1 = 13, ledPin2 = 12; // Asignamos los pines 12 y 13 de PWM a los LEDs

void setup() {
  
  // Declaramos los pines asignados a los LEDs como salidas
  pinMode(ledPin1, OUTPUT);
  pinMode(ledPin2, OUTPUT);
}

void loop(){
  
  // La intensidad lumínica va desde 0 (valor mínimo) hasta 255 (valor máximo) en el ledPin1
  for(int i=0; i<=255; i++){
    analogWrite(ledPin1, i);
    delay(10); // Poco retraso para que el aumento de intensidad sea fluido
  }

  // La intensidad lumínica va desde 255 (valor máximo) hasta 0 (valor mínimo) en el ledPin1
  for(int i=255; i>=0; i--){
    analogWrite(ledPin1, i);
    delay(10); // Poco retraso para que la disminución de intensidad sea fluida
  }

  // La intensidad lumínica va desde 0 (valor mínimo) hasta 255 (valor máximo) en el ledPin2
  for(int i=0; i<=255; i++){
    analogWrite(ledPin2, i);
    delay(10); // Poco retraso para que el aumento de intensidad sea fluido
  }

  // La intensidad lumínica va desde 255 (valor máximo) hasta 0 (valor mínimo) en el ledPin2
  for(int i=255; i>=0; i--){
    analogWrite(ledPin2, i);
    delay(10); // Poco retraso para que la disminución de intensidad sea fluida
  }
}
