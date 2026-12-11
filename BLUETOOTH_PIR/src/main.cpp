#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>
#include <ESP32Servo.h>

Servo myServo; // Create a Servo object

BLEServer *pServer = NULL;
BLECharacteristic *pSensorCharacteristic = NULL;
BLECharacteristic *pMotorCharacteristic = NULL;
bool deviceConnected = false;
bool oldDeviceConnected = false;
uint32_t value = 0;

const int pirPin = 26;    // PIR sensor pin
const int servoPin = 21; // Servo motor pin

bool motionDetected = false;

// BLE UUIDs (same as before)
#define SERVICE_UUID "a3557e0f-6b4c-492e-879d-6e4c174ef06a"
#define SENSOR_CHARACTERISTIC_UUID "a3557e0f-6b4c-492e-879d-6e4c174ef06a"
#define MOTOR_CHARACTERISTIC_UUID "c29ab00e-0637-41cf-9b0e-1c621486e4a3"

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

class MyCharacteristicCallbacks : public BLECharacteristicCallbacks
{
  void onWrite(BLECharacteristic *pMotorCharacteristic)
  {
    std::string motorValue = pMotorCharacteristic->getValue();
    Serial.print("Received motor command: ");
    Serial.println(motorValue.c_str());

    if (motorValue.length() > 0)
    {
      int receivedValue = static_cast<int>(motorValue[0]);
      Serial.print("Processed value: ");
      Serial.println(receivedValue);

      if (receivedValue == 1)
      {
        myServo.write(90); // Turn servo to 90 degrees
        Serial.println("Motor activated");
      }
      else
      {
        myServo.write(0); // Turn servo to 0 degrees (default position)
        Serial.println("Motor deactivated");
      }
    }
  }
};

void setup()
{
  Serial.begin(9600);
  pinMode(pirPin, INPUT);
  myServo.attach(servoPin); // Attach the servo motor
  myServo.write(0);         // Start with servo in 0 degrees position

  // BLE Setup
  BLEDevice::init("BonyESP32");
  pServer = BLEDevice::createServer();
  pServer->setCallbacks(new MyServerCallbacks());

  BLEService *pService = pServer->createService(SERVICE_UUID);

  // Create BLE Characteristics
  pSensorCharacteristic = pService->createCharacteristic(
      SENSOR_CHARACTERISTIC_UUID,
      BLECharacteristic::PROPERTY_READ |
          BLECharacteristic::PROPERTY_NOTIFY);

  pMotorCharacteristic = pService->createCharacteristic(
      MOTOR_CHARACTERISTIC_UUID,
      BLECharacteristic::PROPERTY_WRITE);

  // Set callbacks for motor characteristic
  pMotorCharacteristic->setCallbacks(new MyCharacteristicCallbacks());

  // Add descriptors
  pSensorCharacteristic->addDescriptor(new BLE2902());
  pMotorCharacteristic->addDescriptor(new BLE2902());

  // Start the service
  pService->start();

  // Start advertising
  BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->setScanResponse(false);
  pAdvertising->setMinPreferred(0x0);
  BLEDevice::startAdvertising();
  Serial.println("Waiting for client connection...");
}

bool lastMotionState = false;

void loop()
{
  // PIR Sensor logic
  motionDetected = digitalRead(pirPin);

  // Only send notification when the motion state changes
  if (deviceConnected && motionDetected != lastMotionState)
  {
    pSensorCharacteristic->setValue(motionDetected ? "1" : "0");
    pSensorCharacteristic->notify();
    Serial.print("Motion detected: ");
    Serial.println(motionDetected ? "Yes" : "No");
    lastMotionState = motionDetected;
  }

  delay(100); // Adjust the delay as necessary

  // Handle disconnects/reconnects
  if (!deviceConnected && oldDeviceConnected)
  {
    delay(500);
    pServer->startAdvertising();
    oldDeviceConnected = deviceConnected;
    Serial.println("Restart advertising");
  }

  if (deviceConnected && !oldDeviceConnected)
  {
    oldDeviceConnected = deviceConnected;
    Serial.println("Device connected");
  }
}
