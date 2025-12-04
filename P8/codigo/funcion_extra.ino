int analogPin = A0; // Pin del sensor de Fuerza (Analógico)
int PIR = 8; // Pin del sensor de presencia

int ledG = 4;
int ledR_RGB = 5;
int ledG_RGB = 6;
int ledB_RGB = 7; // LEDs

bool sistemaActivo = false; // Indica si el sistema está funcionando
unsigned long tiempoInicio;
unsigned long ultimaDeteccion;

bool movimientoDetectado = false;
bool iluminacionEncendida = false;
bool seleccionMenu = false;
int modoSeleccionado = 0; // 0=no seleccionado, 1=ahorro, 2=normal, 3=permanente
int tiempoApagadoModo = 0; // Tiempo de apagado según modo (ms)

String input;

void setup() {
  pinMode(ledG, OUTPUT);
  pinMode(ledR_RGB, OUTPUT);
  pinMode(ledG_RGB, OUTPUT);
  pinMode(ledB_RGB, OUTPUT);
  pinMode(PIR, INPUT);
  
  Serial.begin(9600);
  Serial.println("\nPresione el sensor de presión para activar el sistema de iluminación");
}

void loop() {
  int analog = analogRead(analogPin); // Lectura del sensor de fuerza
  int digital = digitalRead(PIR); // Lectura del sensor PIR

  // Si el sensor de presión detecta una fuerza razonable y el sistema está inactivo
  if (analog >= 500 && !sistemaActivo && !seleccionMenu){
    seleccionMenu = true;
    Serial.println("\nSeleccione modo (1/2/3):");
    Serial.println("1. Modo de ahorro de energÍa (apagado a los 3 segundos)");
    Serial.println("2. Modo Normal (apagado a los 10 segundos)");
    Serial.println("3. Modo permanente (siempre encendido con movimiento)");
    delay(1000); // Pequeño delay para evitar lecturas múltiples
  }

  // Selección de menú
  if(seleccionMenu && !sistemaActivo){
    if (Serial.available() > 0) {
      input = Serial.readStringUntil('\n');
      input.trim(); // Eliminar espacios y saltos de línea
      
      if(input == "1"){
        modoSeleccionado = 1;
        tiempoApagadoModo = 3000; // 3 segundos
        iniciarSistema();
      } else if (input == "2"){
        modoSeleccionado = 2;
        tiempoApagadoModo = 10000; // 10 segundos
        iniciarSistema();
      } else if (input == "3"){
        modoSeleccionado = 3;
        tiempoApagadoModo = 0; // Nunca se apaga automáticamente
        iniciarSistema();
      } else {
        Serial.println("Opcion no valida. Seleccione 1, 2 o 3.");
      }
    }
  }

  // Lógica principal del sistema cuando está activo
  if(sistemaActivo){
    // Verificar si ha pasado el tiempo de 30 segundos
    if (millis() - tiempoInicio >= 30000){
      finalizarSistema();
    }
    
    // Lógica según el modo seleccionado
    if(digital == HIGH){
      ultimaDeteccion = millis(); // Actualizar última detección
      
      if (!movimientoDetectado) {
        Serial.println("Movimiento detectado, encendiendo iluminacion");
        movimientoDetectado = true;
      }
      
      if (!iluminacionEncendida) {
        rgb(HIGH, HIGH, HIGH); // Encender iluminación blanca
        iluminacionEncendida = true;
      }
    } 
    else {
      // Modos 1 y 2: Apagar después de X segundos sin movimiento
      if((modoSeleccionado == 1 || modoSeleccionado == 2) && 
         iluminacionEncendida && 
         (millis() - ultimaDeteccion >= tiempoApagadoModo)){
        
        Serial.println("Apagando iluminacion hasta nueva deteccion");
        rgb(LOW, LOW, LOW);
        movimientoDetectado = false;
        iluminacionEncendida = false;
      }
      // Modo 3: Mantener siempre encendido si hay movimiento reciente
      // (no hace nada aquí porque en modo 3 siempre está encendido si hubo movimiento)
    }
    
    // Modo 3: Si no hay movimiento, mantener encendido igual (no se apaga automáticamente)
    // Para modo 3, solo se apaga cuando terminen los 30 segundos
  }
}

void iniciarSistema(){
  sistemaActivo = true;
  seleccionMenu = false;
  tiempoInicio = millis();
  ultimaDeteccion = millis(); // Inicializar para evitar problemas
  movimientoDetectado = false;
  iluminacionEncendida = false;
  
  digitalWrite(ledG, HIGH);
  Serial.println("\nSistema de iluminación inteligente ACTIVADO");
  Serial.print("Modo seleccionado: ");
  switch(modoSeleccionado){
    case 1: Serial.println("Ahorro de energia (3s)"); break;
    case 2: Serial.println("Normal (10s)"); break;
    case 3: Serial.println("Permanente"); break;
  }
}

void finalizarSistema(){
  Serial.println("\nSistema de iluminación inteligente DESACTIVADO (30 segundos transcurridos)");
  sistemaActivo = false;
  modoSeleccionado = 0;
  digitalWrite(ledG, LOW);
  rgb(LOW, LOW, LOW);
  movimientoDetectado = false;
  iluminacionEncendida = false;
  
  Serial.println("\nPresione el sensor de presión para activar el sistema nuevamente");
}

// Función para controlar los LEDs RGB
void rgb(int R, int G, int B){
  digitalWrite(ledR_RGB, R);
  digitalWrite(ledG_RGB, G);
  digitalWrite(ledB_RGB, B);
}
