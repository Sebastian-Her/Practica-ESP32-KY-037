#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "sebas";
const char* password = "123456789";

const int PIN_AO = 34;      // ADC1 (seguro junto con Wi-Fi)
const int PIN_DO = 27;
const int LED_INTERNO = 2;

int umbralSonido = 35;
const unsigned long TIEMPO_ENCENDIDO = 400;

unsigned long finEncendido = 0;

// Valores guardados únicamente cuando se activa el LED
bool hayEventoActivo = false;
int nivelCapturado = 0;
int digitalCapturado = 0;
unsigned long totalEventos = 0;

WebServer server(80);

void manejarRaiz() {
  bool ledEncendido = (millis() < finEncendido);

  String html = "<!DOCTYPE html><html><head><meta charset='UTF-8'>";
  html += "<meta http-equiv='refresh' content='1'>";
  html += "<meta name='viewport' content='width=device-width, initial-scale=1.0'>";
  html += "<title>Eventos KY-037</title></head>";
  html += "<body style='font-family: Arial, sans-serif; text-align: center; margin-top: 40px;'>";
  html += "<h1>Monitor KY-037 (Solo con LED encendido)</h1>";

  if (!hayEventoActivo) {
    html += "<p style='font-size: 22px; color: #555;'>Sin datos enviados aún. Aplaude para encender el LED.</p>";
  } else {
    html += "<p style='font-size: 20px;'>Estado del LED: <strong>" + String(ledEncendido ? "ENCENDIDO" : "APAGADO") + "</strong></p>";
    html += "<p style='font-size: 28px;'>Nivel AO capturado: <strong>" + String(nivelCapturado) + "</strong></p>";
    html += "<p style='font-size: 20px;'>Estado DO capturado: <strong>" + String(digitalCapturado) + "</strong></p>";
    html += "<p style='font-size: 18px;'>Detecciones totales: <strong>" + String(totalEventos) + "</strong></p>";
  }

  html += "</body></html>";
  server.send(200, "text/html", html);
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_DO, INPUT);
  pinMode(LED_INTERNO, OUTPUT);
  digitalWrite(LED_INTERNO, LOW);

  WiFi.begin(ssid, password);
  Serial.print("Conectando a Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConectado!");
  Serial.print("IP del ESP32: http://");
  Serial.println(WiFi.localIP());

  server.on("/", manejarRaiz);
  server.begin();
}

void loop() {
  server.handleClient();

  int lecturaAO = analogRead(PIN_AO);
  int lecturaDO = digitalRead(PIN_DO);
  unsigned long ahora = millis();

  // Solo al superar el umbral se enciende el LED y se actualiza la información a reportar
  if (lecturaAO > umbralSonido) {
    finEncendido = ahora + TIEMPO_ENCENDIDO;
    nivelCapturado = lecturaAO;
    digitalCapturado = lecturaDO;
    hayEventoActivo = true;
    totalEventos++;

    Serial.print("LED ENCENDIDO -> Enviando dato | AO: ");
    Serial.print(nivelCapturado);
    Serial.print(" | DO: ");
    Serial.println(digitalCapturado);
  }

  digitalWrite(LED_INTERNO, (ahora < finEncendido) ? HIGH : LOW);

  delay(20);
}
