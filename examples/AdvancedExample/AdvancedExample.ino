#include <ESP32_BLE_WiFi_Lib.h>

ESP32_BLE_WiFi_Lib device("Advanced_ESP32");

const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

void setup() {
  Serial.begin(115200);
  
  // Initialize with custom UUIDs
  device.beginBLE("12345678-1234-1234-1234-123456789abc",
                  "87654321-4321-4321-4321-cba987654321");
  
  device.beginWiFi(ssid, password);
  
  // Set fast update interval
  device.setUpdateInterval(1000); // 1 second
}

void loop() {
  device.update();
  
  // Check connection status
  if (device.isConnected()) {
    // Send different data types
    
    // 1. Simple string
    device.setData("Sensor Reading: " + String(analogRead(34)));
    
    // 2. JSON format
    String jsonData = "{\"temp\":25.5,\"humidity\":60}";
    
    // 3. Send via WiFi as JSON
    if (device.isWiFiConnected()) {
      device.sendWiFiDataJSON("http://your-server.com/api/sensor", jsonData);
    }
  }
  
  // Print status every 30 seconds
  static unsigned long lastStatus = 0;
  if (millis() - lastStatus > 30000) {
    lastStatus = millis();
    device.printStatus();
  }
  
  delay(100);
}