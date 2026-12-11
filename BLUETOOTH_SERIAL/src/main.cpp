#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>
#include <UUID.h>

BLECharacteristic *pCharacteristic;
bool deviceConnected = false;
uint32_t value = 0;

void setup()
{
  Serial.begin(9600);

  // Create the BLE Device
  BLEDevice::init("BonyESP32");

  // Create the BLE Server
  BLEServer *pServer = BLEDevice::createServer();
  pServer->setCallbacks(new MyServerCallbacks());

  // Create the BLE Service
  BLEService *pService = pServer->createService(SERVICE_UUID);

  // Create a BLE Characteristic
  pCharacteristic = pService->createCharacteristic(
      CHARACTERISTIC_UUID,
      BLECharacteristic::PROPERTY_READ |
          BLECharacteristic::PROPERTY_WRITE);

  // Start the service
  pService->start();

  // Start advertising
  BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->start();
  Serial.println("Waiting for a client to connect...");
}

void loop()
{
  // Simulate sending data via BLE characteristic
  if (deviceConnected)
  {
    pCharacteristic->setValue((uint8_t *)&value, sizeof(value));
    pCharacteristic->notify();
    value++;
    delay(1000);
  }
}

// Server callback class to handle client connection/disconnection
class MyServerCallbacks : public BLEServerCallbacks
{
  void onConnect(BLEServer *pServer)
  {
    deviceConnected = true;
  };

  void onDisconnect(BLEServer *pServer)
  {
    deviceConnected = false;
  }
};
