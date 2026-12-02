#include <WiFi.h>
#include <WiFiClient.h>
#include <WebServer.h>
#include <DHT.h>                          
#include "index.h"
#include "ThingSpeak.h"

WebServer server(80);

#define DHTPIN 32
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

#define TRIG_PIN 26
#define ECHO_PIN 27 // Corrigido: movido do GPIO 32 para evitar conflito com o DHT22

#include "secrets.h"

WiFiClient client;

unsigned long lastThingSpeakUpdate = 0;
const unsigned long thingSpeakInterval = 20000; // 20 s (mínimo 15 s no plano gratuito)

unsigned long lastSensorRead = 0;
const unsigned long sensorInterval = 2000; // 2 s (respeita taxa de amostragem do DHT22)

float lastTemp = NAN;
float lastHum = NAN;
int lastDistanceCm = -1;

int readUltrasonicCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Timeout de 30000 us (~5 m) evita travamento do loop
  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) {
    return -1;
  }
  return (unsigned int)(duration / 58);
}

void updateSensors() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();

  lastTemp = t;
  lastHum = h;

  lastDistanceCm = readUltrasonicCm();
}

void handleRoot() {
  server.send(200, "text/html", MAIN_page);
}

void dataResponse() {
  String content = "{\"temperature\":";
  content += isnan(lastTemp) ? String("null") : String(lastTemp, 1);
  content += ",\"humidity\":";
  content += isnan(lastHum) ? String("null") : String(lastHum, 1);
  content += ",\"distance\":";
  content += lastDistanceCm < 0 ? String("null") : String(lastDistanceCm);
  content += "}";
  server.sendHeader("Cache-Control", "no-cache");
  server.send(200, "application/json", content);
}

void setupWiFiNonBlocking(unsigned long timeoutMs = 15000) {
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(ssid, password);

  Serial.print("Conectando ao Wi-Fi ");
  Serial.println(ssid);

  unsigned long startAttempt = millis();
  while (WiFi.status() != WL_CONNECTED && (millis() - startAttempt < timeoutMs)) {
    delay(250);
    Serial.print(".");
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWi-Fi conectado! IP: " + WiFi.localIP().toString());
  } else {
    Serial.println("\nAviso: Wi-Fi ainda nao conectou. Servidor local iniciara mesmo assim.");
  }
}

void setup() {
  Serial.begin(115200);
  Serial.println("\nInicializando Sketch...");

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, LOW);

  dht.begin();
  setupWiFiNonBlocking();
  ThingSpeak.begin(client);

  server.on("/", handleRoot);
  server.on("/data", dataResponse);
  server.begin();
  Serial.println("HTTP server started");

  updateSensors();
}

void loop() {
  server.handleClient();

  unsigned long now = millis();

  if (now - lastSensorRead >= sensorInterval) {
    lastSensorRead = now;
    updateSensors();
  }

  if (channelNumber != 0 && !isnan(lastTemp) && !isnan(lastHum) && lastDistanceCm >= 0 && WiFi.status() == WL_CONNECTED && (now - lastThingSpeakUpdate >= thingSpeakInterval)) {
    lastThingSpeakUpdate = now;

    ThingSpeak.setField(1, lastTemp);
    ThingSpeak.setField(2, lastHum);
    ThingSpeak.setField(3, (int)lastDistanceCm);

    int statusCode = ThingSpeak.writeFields(channelNumber, writeAPIKey);
    if (statusCode == 200) {
      Serial.println("Dados enviados com sucesso ao ThingSpeak!");
    } else {
      Serial.println("Erro ao enviar para o ThingSpeak. Codigo HTTP: " + String(statusCode));
    }
  }
}