#include <ESP32_BLE_WiFi_Lib.h>

// Create library instance
ESP32_BLE_WiFi_Lib device("MyESP32_Sensor");

// WiFi credentials
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("\n=== ESP32 BLE & WiFi Library Demo ===\n");

  // Initialize BLE
  device.beginBLE();

  // Initialize WiFi
  device.beginWiFi(ssid, password);

  // Set data to send
  device.setData("Temperature: 25.5°C, Humidity: 60%");

  // Set update interval (2 seconds)
  device.setUpdateInterval(2000);

  // Print status
  device.printStatus();
}

void loop() {
  // Update library (handles auto-sending)
  device.update();

  // Manual data update example
  if (device.isConnected()) {
    static unsigned long lastManualUpdate = 0;
    if (millis() - lastManualUpdate > 10000) { // Every 10 seconds
      lastManualUpdate = millis();

      // Update with new data
      String newData = "Temp: " + String(random(20, 30)) + "°C";
      device.updateData(newData);
    }
  }

  // Send data via WiFi every 30 seconds
  static unsigned long lastWiFiSend = 0;
  if (millis() - lastWiFiSend > 30000) {
    lastWiFiSend = millis();

    if (device.isWiFiConnected()) {
      device.sendWiFiData("http://your-server.com/api/data");
    }
  }

  delay(100);
}