#include <Arduino.h>
#include <ESP32Servo.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include "arduino_secrets_huis.h"

// WiFi en MQTT-instellingen
const char *ssid = SECRET_SSID;
const char *password = SECRET_PASS;
const char *mqtt_server = MQTT_SERVER;

WiFiClient espClient;
PubSubClient client(espClient);

// Servo en hardware pinnen
#define LEDGR 14
#define LEDGE 13
#define LEDRO 21
#define PIN_SERVO 22
#define SENSOR_PIN 26
#define BUTTON_PIN 12

Servo servoMotor;

bool isLocked = false; // Status van het slot
bool motionDetected = false;
bool buttonState = false;     // Huidige button status
bool lastButtonState = false; // Vorige button status
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50; // Debounce-tijd in ms

void lockDoor()
{
  isLocked = true;
  servoMotor.write(0);       // Slot dicht
  digitalWrite(LEDRO, HIGH); // Rode LED aan
  digitalWrite(LEDGR, LOW);  // Groene LED uit
  client.publish("slot/status", "locked");
  Serial.println("Slot is gesloten");
}

void unlockDoor()
{
  isLocked = false;
  servoMotor.write(90);      // Slot open
  digitalWrite(LEDRO, LOW);  // Rode LED uit
  digitalWrite(LEDGR, HIGH); // Groene LED aan
  client.publish("slot/status", "unlocked");
  Serial.println("Slot is geopend");
}

void toggleLock()
{
  if (isLocked)
  {
    unlockDoor();
  }
  else
  {
    lockDoor();
  }
}

void callback(char *topic, byte *payload, unsigned int length)
{
  String message;
  for (int i = 0; i < length; i++)
  {
    message += (char)payload[i];
  }

  Serial.print("Bericht ontvangen: ");
  Serial.println(message);

  if (String(topic) == "slot/command")
  {
    if (message == "lock")
    {
      lockDoor();
    }
    else if (message == "unlock")
    {
      unlockDoor();
    }
  }
}

void setup()
{
  // Hardware instellen
  servoMotor.setPeriodHertz(50);
  servoMotor.attach(PIN_SERVO, 500, 2400);
  pinMode(SENSOR_PIN, INPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP); // Button met interne pull-up
  pinMode(LEDGR, OUTPUT);
  pinMode(LEDGE, OUTPUT);
  pinMode(LEDRO, OUTPUT);

  // Verbinden met Wi-Fi
  Serial.begin(115200);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(1000);
    Serial.println("Verbinden met WiFi...");
  }
  Serial.println("WiFi Verbonden!");

  // MQTT instellen
  client.setServer(mqtt_server, 1883);
  client.setCallback(callback);

  while (!client.connected())
  {
    Serial.print("Verbinden met MQTT...");
    if (client.connect("ESP32_Deurslot"))
    {
      Serial.println("Verbonden!");
      client.subscribe("slot/command"); // Ontvang commando's om slot te bedienen
    }
    else
    {
      Serial.print("Foutcode: ");
      Serial.println(client.state());
      delay(5000);
    }
  }
}

void loop()
{
  client.loop();

  // Controleer beweging alleen als het slot ontgrendeld is
  if (!isLocked)
  {
    int motionState = digitalRead(SENSOR_PIN);
    if (motionState == HIGH && !motionDetected)
    {
      motionDetected = true;
      client.publish("slot/motion", "detected");
      servoMotor.write(90); // Servo opent (alleen bij ontgrendeld)
      digitalWrite(LEDGE, HIGH);
      Serial.println("Beweging gedetecteerd!");
    }
    else if (motionState == LOW && motionDetected)
    {
      motionDetected = false;
      client.publish("slot/motion", "none");
      servoMotor.write(0); // Servo sluit (alleen bij ontgrendeld)
      digitalWrite(LEDGE, LOW);
      Serial.println("Geen beweging meer.");
    }
  }

  // Controleer button
  int reading = digitalRead(BUTTON_PIN);

  // Debounce de knop
  if (reading != lastButtonState)
  {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > debounceDelay)
  {
    if (reading != buttonState)
    {
      buttonState = reading;

      // Als knop wordt ingedrukt (LOW vanwege pull-up)
      if (buttonState == LOW)
      {
        toggleLock();
      }
    }
  }

  lastButtonState = reading;
}
