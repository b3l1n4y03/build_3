/*bronnen:
https://www.vdrelectronics.com/tutorial-servomotor-aansturen-met-arduino 08/10/2024
*/

#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>
#include <ESP32Servo.h>

Servo servoMotor;
int servoPin = 22;
int positionOpen = 65;
int positionClosed = 0;

BLEServer *pServer = NULL;
BLECharacteristic *pCharacteristic = NULL;
bool deviceConnected = false;

#define SERVICE_UUID "aa6bce92-3c8d-4b40-9e19-1825d7aa47a3"
#define CHARACTERISTIC_UUID "0edcfc6b-b1c0-4001-b83c-2f797ccb5c5a"

void setup()
{
  Serial.begin(9600);

  // Attach servo
  servoMotor.attach(servoPin);
  servoMotor.write(positionClosed);
  Serial.println("Servo initialized to closed position");

  // Initialize BLE
  BLEDevice::init("BonyESP32");
  pServer = BLEDevice::createServer();
  BLEService *pService = pServer->createService(SERVICE_UUID);

  pCharacteristic = pService->createCharacteristic(
      CHARACTERISTIC_UUID,
      BLECharacteristic::PROPERTY_READ |
          BLECharacteristic::PROPERTY_WRITE);

  pCharacteristic->setValue("0");
  pService->start();

  BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->start();
  Serial.println("BLE service started. Waiting for client connection...");
}

void loop()
{
  if (deviceConnected)
  {
    Serial.println("Client connected");

    std::string rxValue = pCharacteristic->getValue();
    Serial.print("Received BLE value: ");
    Serial.println(rxValue.c_str());

    if (rxValue == "1")
    {
      servoMotor.write(positionOpen);
      Serial.println("Servo Activated (Open)");
    }
    else if (rxValue == "0")
    {
      servoMotor.write(positionClosed);
      Serial.println("Servo Deactivated (Closed)");
    }
  }
  else
  {
    Serial.println("No client connected");
  }
  delay(1000);
}
