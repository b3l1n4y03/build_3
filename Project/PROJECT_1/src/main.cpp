
/* Bronvermelding:
- https://wiki.dfrobot.com/PIR_Motion_Sensor_V1.0_SKU_SEN0171#target_0
- https://dronebotworkshop.com/esp32-servo/
*/

#include <Arduino.h>
#include <ESP32Servo.h>

#define LEDGR 14
#define LEDGE 13
#define LEDRO 21
#define PIN_SERVO 22
#define SENSOR_PIN 26
#define INDICATOR 2
#define BUTTON_PIN 12

Servo servoMotor;
int pos = 0;

void setup()
{
  // Servo instellen
  servoMotor.setPeriodHertz(50);           // Standaard 50 Hz servo
  servoMotor.attach(PIN_SERVO, 500, 2400); // Servo op GPIO 13
  pinMode(SENSOR_PIN, INPUT);
  pinMode(INDICATOR, OUTPUT);
  pinMode(LEDGR, OUTPUT);
  pinMode(LEDGE, OUTPUT);
  pinMode(LEDRO, OUTPUT);
  pinMode(BUTTON_PIN, INPUT); // Knop als input met interne pull-up

  // Seriële monitor starten
  Serial.begin(9600);
  Serial.println("Start..."); // Debug start
}

void loop()
{
  byte state = digitalRead(SENSOR_PIN);
  digitalWrite(INDICATOR, state);
  if (state == 1)
  {
    Serial.println("Somebody is in this area!");
    servoMotor.write(90);
    delay(10);
  }
  else if (state == 0)
  {
    Serial.println("No one!");
    servoMotor.write(0);
    delay(10);
  }
  delay(500);
}
