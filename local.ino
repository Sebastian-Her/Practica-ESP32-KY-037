const int PIN_AO = 34;      // Salida analógica del KY-037 (ADC1)
const int PIN_DO = 27;      // Salida digital del KY-037
const int LED_INTERNO = 2;  // LED integrado en la mayoría de placas ESP32

// Ajusta este valor según el nivel de silencio y la fuerza del aplauso
int umbralSonido = 30;
const unsigned long TIEMPO_ENCENDIDO = 400; // ms que permanece encendido el LED

unsigned long finEncendido = 0;

void setup() {
  Serial.begin(115200);
  pinMode(PIN_DO, INPUT);
  pinMode(LED_INTERNO, OUTPUT);
  digitalWrite(LED_INTERNO, LOW);
  Serial.println("Detector de aplausos listo. Aplaude cerca del KY-037...");
}

void loop() {
  int nivelSonido = analogRead(PIN_AO);
  int umbralDigital = digitalRead(PIN_DO);
  unsigned long ahora = millis();

  // Detecta pico de sonido en AO (o flanco/activación en DO si ya lo calibraste)
  if (nivelSonido > umbralSonido) {
    finEncendido = ahora + TIEMPO_ENCENDIDO;
    Serial.print("¡Aplauso detectado! AO: ");
    Serial.print(nivelSonido);
    Serial.print(" | DO: ");
    Serial.println(umbralDigital);
  }

  // Mantiene el LED encendido durante TIEMPO_ENCENDIDO sin bloquear el programa
  if (ahora < finEncendido) {
    digitalWrite(LED_INTERNO, HIGH);
  } else {
    digitalWrite(LED_INTERNO, LOW);
  }

  delay(20); // Muestreo rápido para no perder picos cortos de un aplauso
}
