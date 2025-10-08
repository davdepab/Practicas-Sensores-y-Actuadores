const int redPin = 9;
const int greenPin = 11;
const int bluePin = 10;


void setup() {
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  digitalWrite(redPin, HIGH);
  digitalWrite(greenPin, HIGH);
  digitalWrite(bluePin, HIGH);
}

//Funciones para encender
void encenderColor ( int pin ) {
digitalWrite ( pin , LOW ) ;
}

void apagarColor ( int pin ) {
digitalWrite ( pin , HIGH ) ;
}

void rojoON () {
encenderColor ( redPin ) ;
}

void verdeON () {
encenderColor ( greenPin ) ;
}

void azulON () {
encenderColor ( bluePin ) ;
}

//Funciones para apagar

void rojoOFF () {
apagarColor ( redPin ) ;
}

void verdeOFF () {
apagarColor ( greenPin ) ;
}

void azulOFF () {
apagarColor ( bluePin ) ;
}

void funcionExtra1( int pin ){
analogWrite(pin, 100);

}

void funcionExtra2( int pin ){
analogWrite(pin, 200);

}

void funcionExtra3( int pin ){
analogWrite(pin, 50);

}


void rojoFuncion() {
funcionExtra1(redPin);

}

void azulFuncion() {
funcionExtra2(bluePin);

}

void verdeFuncion() {
funcionExtra2(greenPin);

}



void loop() {
  /*
  rojoON ();
  azulON();
  delay(1000);
  rojoOFF ();
  azulOFF();

  verdeON ();
  rojoON ();
  delay(1000);
  verdeOFF ();
  rojoOFF ();

  azulON ();
  verdeON ();
  delay(1000);
  azulOFF ();
  verdeOFF ();

  rojoON ();
  azulON();
  verdeON ();
  delay(1000);
  rojoOFF ();
  azulOFF();
  verdeOFF();  */

  //Funcionalidad extra
 // rojoFuncion();
  azulFuncion();
  verdeFuncion();

}