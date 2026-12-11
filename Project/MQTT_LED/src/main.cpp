#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>

const char *ssid = "IoT";
const char *password = "KdGIoT0!";
const char *mqtt_server = "10.6.121.217";

WiFiClient espClient;
PubSubClient client(espClient);

#define LED_PIN 25

void callback(char *topic, byte *payload, unsigned int length)
{
  String message;
  for (int i = 0; i < length; i++)
  {
    message += (char)payload[i];
  }
  Serial.print("Bericht ontvangen: ");
  Serial.println(message);
  if (message == "on")
  {
    Serial.println("LED aanzetten");
    digitalWrite(LED_PIN, HIGH);
  }
  else if (message == "off")
  {
    Serial.println("LED uitzetten");
    digitalWrite(LED_PIN, LOW);
  }
}

void setup()
{
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(115200);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(1000);
    Serial.println("Verbinden met WiFi...");
  }

  Serial.println("WiFi Verbonden!");
  Serial.print("IP-adres: ");
  Serial.println(WiFi.localIP());

  client.setServer(mqtt_server, 1883);
  client.setCallback(callback);

  while (!client.connected())
  {
    Serial.print("Probeer verbinding te maken met MQTT-broker...");
    if (client.connect("ESP32Client"))
    {
      Serial.println("Verbonden!");
      client.subscribe("esp32/led");
      Serial.println("Geabonneerd op topic 'esp32/led'");
    }
    else
    {
      Serial.print("Foutcode: ");
      Serial.println(client.state());
      Serial.println("MQTT-verbinding mislukt. Opnieuw proberen...");
      delay(5000);
    }
  }
}

void loop()
{
  // client.loop();
  Serial.println("LED aanzetten");
  digitalWrite(LED_PIN, HIGH);
  delay(1000);
  Serial.println("LED uitzetten");
  digitalWrite(LED_PIN, LOW);
}
