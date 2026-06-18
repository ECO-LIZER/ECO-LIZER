// Pines
SoftwareSerial miBluetooth(10, 11); // RX, TX
Servo miServo;
const int PIN_SENSOR = 4;
const int PIN_SERVO = 9; 

// Configuración del Servo
const int POS_ABIERTO = 90;
const int POS_CERRADO = 0; 

void setup() {
  Serial.begin(9600);
  miBluetooth.begin(9600);
  
  pinMode(PIN_SENSOR, INPUT);
  
  miServo.attach(PIN_SERVO);
  
  // 1. "Inicia el activity, se abre el servo"
  Serial.println("Iniciando sistema... Abriendo compuerta.");
  miServo.write(POS_ABIERTO); 
}
void loop() {
  // Leemos el sensor (Normalmente LOW significa que detectó algo en sensores IR)
  int deteccion = digitalRead(PIN_SENSOR);

  // Ajusta esto: Si tu sensor da HIGH al detectar, cambia !deteccion por deteccion
  if (deteccion == LOW) { 
    
    Serial.println("Objeto detectado!");
    
    // 2. "En Android cambie un TextView" -> Enviamos un '1' a la App
    miBluetooth.write('1'); 
    
    // Pequeña espera para asegurar que el objeto pasó
    delay(500); 
    
    // 3. "Se cierra el servo"
    miServo.write(POS_CERRADO);
    delay(1500); // Tiempo cerrado (procesando basura)
    
    // 4. "Se vuelve a abrir"
    miServo.write(POS_ABIERTO);
    
    // Limpiamos el buffer por si acaso
    while(miBluetooth.available()) { miBluetooth.read(); }
  }
}
