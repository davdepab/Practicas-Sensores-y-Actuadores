const int ledPin = 13;  // We chose pin number 13

void setup() {
  pinMode(ledPin, OUTPUT);
}
void loop() {

  // Light intensity goes from 0 (min value) to 255 (max value)
  for (int i = 0; i <= 255; i++){
    analogWrite(ledPin, i);
    delay(10);
  }
  
  // Light intensity goes from 255 (max value) to 0 (min value)
    for (int i = 255; i >= 0; i--){
    analogWrite(ledPin, i);
    delay(10);
  }

}
