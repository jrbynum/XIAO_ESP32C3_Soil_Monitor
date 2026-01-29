#include <WiFi.h>
#include <WebServer.h>
#include <WiFiManager.h>
#include <Preferences.h> // For saving calibration
#include <ArduinoJson.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>
#include "index_html.h"

// ================= HARDWARE CONFIG =================
#define PIN_SOIL        2    // A0 (GPIO 2)
#define PIN_DHT         3    // D1 (GPIO 3)
#define PIN_SDA         6    // D4 (GPIO 6)
#define PIN_SCL         7    // D5 (GPIO 7)

#define DHTTYPE         DHT11

// OLED Config
#define SCREEN_WIDTH    128
#define SCREEN_HEIGHT   64
#define OLED_RESET      -1 

// ================= GLOBALS =================
DHT dht(PIN_DHT, DHTTYPE);
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
WebServer server(80);
WiFiManager wifiManager;
Preferences prefs;

// Variables
int soilRaw = 0;
int soilPercent = 0;
float tempC = 0.0;
float humidity = 0.0;
unsigned long lastUpdate = 0;

// Calibration Defaults (Loaded from Prefs)
int cal_dry = 2800;
int cal_wet = 1300; 

// ================= HELPERS =================
int readSoilMoisture() {
  soilRaw = analogRead(PIN_SOIL);
  // Constrain and map
  int percent = map(soilRaw, cal_dry, cal_wet, 0, 100);
  percent = constrain(percent, 0, 100);
  return percent;
}

void updateDisplay() {
  display.clearDisplay();
  
  // Header
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.print("IP:");
  display.println(WiFi.localIP());
  
  // Data Grid
  display.drawLine(0, 10, 128, 10, SSD1306_WHITE);
  
  // Soil
  display.setCursor(0, 15);
  display.print("Soil: ");
  display.print(soilPercent);
  display.println("%");
  
  // Raw (Debug)
  display.setCursor(64, 15);
  display.print("R:"); display.println(soilRaw);

  // Temp
  display.setCursor(0, 30);
  display.print("Temp: ");
  display.print(tempC, 1);
  display.println(" C");

  // Hum
  display.setCursor(0, 45);
  display.print("Hum:  ");
  display.print(humidity, 1);
  display.println(" %");

  display.display();
}

// ================= WEB HANDLERS =================
void handleRoot() {
  server.send(200, "text/html", index_html);
}

void handleData() {
  JsonDocument doc;
  doc["soil"] = soilPercent;
  doc["raw"]  = soilRaw; // Send raw for calibration reference
  doc["temp"] = tempC;
  doc["hum"]  = humidity;
  
  String json;
  serializeJson(doc, json);
  server.send(200, "application/json", json);
}

void handleGetCal() {
  JsonDocument doc;
  doc["dry"] = cal_dry;
  doc["wet"] = cal_wet;
  
  String json;
  serializeJson(doc, json);
  server.send(200, "application/json", json);
}

void handleSetCal() {
  if (server.hasArg("dry")) {
    cal_dry = server.arg("dry").toInt();
    prefs.putInt("dry", cal_dry);
  }
  if (server.hasArg("wet")) {
    cal_wet = server.arg("wet").toInt();
    prefs.putInt("wet", cal_wet);
  }
  server.send(200, "text/plain", "OK");
}

// ================= SETUP =================
void setup() {
  Serial.begin(115200);

  // Preferences
  prefs.begin("soilmon", false); // Namespace "soilmon"
  cal_dry = prefs.getInt("dry", 2800); // Default if not set
  cal_wet = prefs.getInt("wet", 1300);

  // Hardware Init
  analogReadResolution(12);
  dht.begin();
  Wire.begin(PIN_SDA, PIN_SCL);
  
  // Display Init
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }
  display.display(); 
  delay(1000);
  display.clearDisplay();
  
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0,0);
  display.println("Connecting WiFi...");
  display.display();

  // WiFi Manager
  if(!wifiManager.autoConnect("SoilMonitor_Setup")) {
    Serial.println("failed to connect and hit timeout");
    ESP.restart();
    delay(1000);
  }

  // Web Server
  server.on("/", handleRoot);
  server.on("/api/data", handleData);
  server.on("/api/cal", handleGetCal);
  server.on("/api/setcal", HTTP_POST, handleSetCal);
  server.begin();

  Serial.println("Setup Complete");
}

// ================= LOOP =================
void loop() {
  server.handleClient();
  
  // Update every 2 seconds
  if (millis() - lastUpdate > 2000) {
    lastUpdate = millis();
    
    // Read Sensors
    soilPercent = readSoilMoisture();
    float newT = dht.readTemperature();
    float newH = dht.readHumidity();
    
    if (!isnan(newT)) tempC = newT;
    if (!isnan(newH)) humidity = newH;

    // Debug
    Serial.printf("Raw: %d, Soil: %d%%, Temp: %.1fC\n", soilRaw, soilPercent, tempC);

    // Update Local Display
    updateDisplay();
  }
}