String input;
String r1;
void setup () {
Serial.begin (9600) ;
Serial.println("Elige un valor:");
Serial.println ( "r1 para activar el rojo" );
Serial.println ( "r0 para desactivar el rojo" );
Serial.println ( "g1 para activar el verde" );
Serial.println ( "g0 para desactivar el verde" );
Serial.println ( "b1 para activar el azul" );
Serial.println ( "b0 para desactivar el azul" );
}


void loop () {
if ( Serial.available () > 0) {
input = Serial.readStringUntil ( '\ n ');
   
  if(input = r1) {
  Serial.println("LED ROJO ENCENDIDO");

}
}



}