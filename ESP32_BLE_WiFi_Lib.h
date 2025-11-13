#ifndef ESP32_BLE_WIFI_LIB_H
#define ESP32_BLE_WIFI_LIB_H

#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>
#include <WiFi.h>
#include <HTTPClient.h>

class ESP32_BLE_WiFi_Lib {
  
private:
  // BLE Variables
  BLEServer* pServer;
  BLEService* pService;
  BLECharacteristic* pCharacteristic;
  bool deviceConnected;
  String deviceName;
  
  // WiFi Variables
  String wifiSSID;
  String wifiPassword;
  bool wifiConnected;
  
  // Service UUIDs
  String serviceUUID;
  String charUUID;
  
  // Data
  String dataToSend;
  unsigned long lastUpdateTime;
  unsigned long updateInterval;
  
  // Callback class for BLE
  class MyServerCallbacks: public BLEServerCallbacks {
    private:
      ESP32_BLE_WiFi_Lib* parent;
    public:
      MyServerCallbacks(ESP32_BLE_WiFi_Lib* p) : parent(p) {}
      void onConnect(BLEServer* pServer);
      void onDisconnect(BLEServer* pServer);
  };
  
  MyServerCallbacks* callbacks;
  
public:
  // Constructor
  ESP32_BLE_WiFi_Lib(String deviceName = "ESP32_Device");
  
  // Initialization
  bool beginBLE(String serviceUUID = "4fafc201-1fb5-459e-8fcc-c5c9c331914b",
                String charUUID = "beb5483e-36e1-4688-b7f5-ea07361b26a8");
  
  bool beginWiFi(String ssid, String password);
  
  // Data Management
  void setData(String data);
  String getData();
  void updateData(String data);
  
  // BLE Operations
  void sendBLEData();
  bool isConnected();
  String getConnectedDeviceName();
  
  // WiFi Operations
  bool isWiFiConnected();
  bool sendWiFiData(String url, String data = "");
  bool sendWiFiDataJSON(String url, String jsonData);
  String getWiFiIP();
  
  // Configuration
  void setUpdateInterval(unsigned long interval);
  void autoSend(bool enable);
  
  // Status
  void printStatus();
  
  // Utilities
  void update();
};

#endif