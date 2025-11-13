#include "ESP32_BLE_WiFi_Lib.h"

// Constructor
ESP32_BLE_WiFi_Lib::ESP32_BLE_WiFi_Lib(String deviceName) {
  this->deviceName = deviceName;
  this->deviceConnected = false;
  this->wifiConnected = false;
  this->lastUpdateTime = 0;
  this->updateInterval = 2000; // Default 2 seconds
  this->dataToSend = "No data";
  this->serviceUUID = "4fafc201-1fb5-459e-8fcc-c5c9c331914b";
  this->charUUID = "beb5483e-36e1-4688-b7f5-ea07361b26a8";
  
  callbacks = new MyServerCallbacks(this);
}

// BLE Callback Methods
void ESP32_BLE_WiFi_Lib::MyServerCallbacks::onConnect(BLEServer* pServer) {
  parent->deviceConnected = true;
  Serial.println("[BLE] Device Connected");
}

void ESP32_BLE_WiFi_Lib::MyServerCallbacks::onDisconnect(BLEServer* pServer) {
  parent->deviceConnected = false;
  Serial.println("[BLE] Device Disconnected");
  pServer->startAdvertising();
}

// Initialize BLE
bool ESP32_BLE_WiFi_Lib::beginBLE(String serviceUUID, String charUUID) {
  this->serviceUUID = serviceUUID;
  this->charUUID = charUUID;
  
  // Initialize BLE
  BLEDevice::init(deviceName.c_str());
  
  // Create BLE Server
  pServer = BLEDevice::createServer();
  pServer->setCallbacks(callbacks);
  
  // Create BLE Service
  pService = pServer->createService(serviceUUID.c_str());
  
  // Create BLE Characteristic
  pCharacteristic = pService->createCharacteristic(
                      charUUID.c_str(),
                      BLECharacteristic::PROPERTY_READ |
                      BLECharacteristic::PROPERTY_NOTIFY
                    );
  
  pCharacteristic->addDescriptor(new BLE2902());
  
  // Start service
  pService->start();
  
  // Start advertising
  pServer->getAdvertising()->start();
  
  Serial.println("[BLE] Server started: " + deviceName);
  return true;
}

// Initialize WiFi
bool ESP32_BLE_WiFi_Lib::beginWiFi(String ssid, String password) {
  this->wifiSSID = ssid;
  this->wifiPassword = password;
  
  WiFi.begin(ssid.c_str(), password.c_str());
  Serial.print("[WiFi] Connecting to ");
  Serial.println(ssid);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    wifiConnected = true;
    Serial.println("\n[WiFi] Connected!");
    Serial.print("[WiFi] IP: ");
    Serial.println(WiFi.localIP());
    return true;
  } else {
    wifiConnected = false;
    Serial.println("\n[WiFi] Connection failed!");
    return false;
  }
}

// Set Data
void ESP32_BLE_WiFi_Lib::setData(String data) {
  this->dataToSend = data;
}

// Get Data
String ESP32_BLE_WiFi_Lib::getData() {
  return this->dataToSend;
}

// Update Data
void ESP32_BLE_WiFi_Lib::updateData(String data) {
  this->dataToSend = data;
  sendBLEData();
}

// Send BLE Data
void ESP32_BLE_WiFi_Lib::sendBLEData() {
  if (deviceConnected && pCharacteristic != nullptr) {
    pCharacteristic->setValue(dataToSend.c_str());
    pCharacteristic->notify();
    Serial.println("[BLE] Data sent: " + dataToSend);
  }
}

// Check if BLE Connected
bool ESP32_BLE_WiFi_Lib::isConnected() {
  return deviceConnected;
}

// Check if WiFi Connected
bool ESP32_BLE_WiFi_Lib::isWiFiConnected() {
  return wifiConnected;
}

// Send WiFi Data
bool ESP32_BLE_WiFi_Lib::sendWiFiData(String url, String data) {
  if (!wifiConnected) {
    Serial.println("[WiFi] Not connected!");
    return false;
  }
  
  HTTPClient http;
  http.begin(url.c_str());
  http.addHeader("Content-Type", "text/plain");
  
  String payload = data.length() > 0 ? data : dataToSend;
  int httpResponseCode = http.POST(payload);
  
  if (httpResponseCode > 0) {
    Serial.println("[WiFi] Data sent successfully!");
    Serial.println("[WiFi] Response: " + String(httpResponseCode));
    http.end();
    return true;
  } else {
    Serial.println("[WiFi] Error: " + String(httpResponseCode));
    http.end();
    return false;
  }
}

// Send WiFi JSON Data
bool ESP32_BLE_WiFi_Lib::sendWiFiDataJSON(String url, String jsonData) {
  if (!wifiConnected) {
    Serial.println("[WiFi] Not connected!");
    return false;
  }
  
  HTTPClient http;
  http.begin(url.c_str());
  http.addHeader("Content-Type", "application/json");
  
  int httpResponseCode = http.POST(jsonData);
  
  if (httpResponseCode > 0) {
    Serial.println("[WiFi] JSON Data sent successfully!");
    Serial.println("[WiFi] Response: " + String(httpResponseCode));
    http.end();
    return true;
  } else {
    Serial.println("[WiFi] Error: " + String(httpResponseCode));
    http.end();
    return false;
  }
}

// Get WiFi IP
String ESP32_BLE_WiFi_Lib::getWiFiIP() {
  if (wifiConnected) {
    return WiFi.localIP().toString();
  }
  return "Not connected";
}

// Set Update Interval
void ESP32_BLE_WiFi_Lib::setUpdateInterval(unsigned long interval) {
  this->updateInterval = interval;
}

// Auto Send
void ESP32_BLE_WiFi_Lib::autoSend(bool enable) {
  if (enable) {
    Serial.println("[System] Auto-send enabled");
  } else {
    Serial.println("[System] Auto-send disabled");
  }
}

// Print Status
void ESP32_BLE_WiFi_Lib::printStatus() {
  Serial.println("\n========== Device Status ==========");
  Serial.println("Device Name: " + deviceName);
  Serial.println("BLE Connected: " + String(deviceConnected ? "Yes" : "No"));
  Serial.println("WiFi Connected: " + String(wifiConnected ? "Yes" : "No"));
  
  if (wifiConnected) {
    Serial.println("IP Address: " + getWiFiIP());
  }
  
  Serial.println("Data: " + dataToSend);
  Serial.println("Update Interval: " + String(updateInterval) + "ms");
  Serial.println("===================================\n");
}

// Update Loop
void ESP32_BLE_WiFi_Lib::update() {
  unsigned long currentMillis = millis();
  
  if (currentMillis - lastUpdateTime >= updateInterval) {
    lastUpdateTime = currentMillis;
    sendBLEData();
  }
}
