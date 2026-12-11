#include <Arduino.h>
#include "WiFi.h"
#include <secrets.h>

void setup()
{
  Serial.begin(115200);

  WiFi.begin(SSID, PASSWORD);

  Serial.println("Setup done");
  Serial.print("Connecting to WiFi ..");
  while (WiFi.status() != WL_CONNECTED)
  {
    Serial.print('.');
    delay(1000);
  }
  Serial.println(WiFi.localIP());
}

void loop()
{

}