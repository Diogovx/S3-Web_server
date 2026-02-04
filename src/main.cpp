#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <LittleFS.h>
#include <ArduinoJson.h>
#include <DHT.h>


WebServer server(80);

String ssid = "";
String password = "";

const int DHT_PIN = 5;

DHT dht(DHT_PIN, DHT11);


void loadConfig() {
  File file = LittleFS.open("/config.json", "r");
  if (!file) {
    Serial.println("Error opening config.json");
    return;
  }

  JsonDocument doc;
  DeserializationError error = deserializeJson(doc, file);
  file.close();

  if (error) {
    Serial.println("Erro ao parsear JSON");
    return;
  }

  ssid = doc["wifi_ssid"].as<String>();
  password = doc["wifi_password"].as<String>();
  
  Serial.println("Config carregado: " + ssid);
}

float getTemperature(){
  float temperature = dht.readTemperature();
  Serial.print("Temp: ");
  Serial.print(temperature);
  Serial.println(" °C ");
  return temperature;
}

float getHumidity(){
  float humidity = dht.readHumidity();
  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println(" % ");
  return humidity;
}

void setup() {
  Serial.begin(115200);

  dht.begin();

  if(!LittleFS.begin()){
  Serial.println("An Error has occurred while mounting LittleFS");
  }
  Serial.println(ssid);
  Serial.println(password);

  loadConfig();

  Serial.print("Connecting to ");
  Serial.println(ssid);
  WiFi.begin(ssid.c_str(), password.c_str());
  while(WiFi.status() != WL_CONNECTED){
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.println("Wifi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());

  server.on("/", HTTP_GET, [](){
    server.send(200, "text/html", LittleFS.open("/index.html", "r").readString());
  });
  server.on("/style.css", HTTP_GET, [](){
    server.send(200, "text/css", LittleFS.open("/style.css", "r").readString());
  });
  server.on("/temperature", HTTP_GET, [](){
    server.send(200, "text/plain", String(getTemperature()));
  });
  server.on("/humidity", HTTP_GET, [](){
    server.send(200, "text/plain", String(getHumidity()));
  });
  server.begin();

  
  
  delay(2000);
}

void loop() {
  server.handleClient();

  float temp = dht.readTemperature();
  float humidity = dht.readHumidity();

  
  
  delay(2000);
}

