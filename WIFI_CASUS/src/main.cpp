/*
bronnen:
https://github.com/Enjoy-Mechatronics/ESP32-Joke-API/blob/main/ESP32-Joke-API.ino (07/11/2024)
https://randomnerdtutorials.com/esp32-ota-over-the-air-arduino/ (07/11/2024)
https://github.com/espressif/arduino-esp32/blob/master/libraries/HTTPUpdate/examples/httpUpdate/httpUpdate.ino (07/11/2024)
OpenAI (2024) - ChatGPT.
 */

#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <HTTPUpdate.h>
#include <secrets.h>
#include <WebServer.h>

#include <SPIFFS.h>

WebServer server(80);
String joke = "Press the button to load a joke.";

void stopProgram()
{
  while (true)
  {
    Serial.println("Failed to reconnect. Check connection details and restart");
    delay(1000);
  }
}

void reconnectWiFi()
{
  if (WiFi.status() != WL_CONNECTED)
  {
    Serial.println("Lost connection. Trying to reconnect...");
    int attempt = 0;
    while (WiFi.status() != WL_CONNECTED && attempt < 10)
    {
      WiFi.disconnect();
      WiFi.begin(SSID, PASSWORD);
      delay(1000);
      attempt++;
      Serial.print("Reconnection attempt ");
      Serial.print(attempt);
      Serial.println("...");
    }

    if (WiFi.status() != WL_CONNECTED)
    {
      stopProgram();
    }
    else
    {
      Serial.println("Reconnected successfully!");
    }
  }
}

void connectToWiFi()
{
  WiFi.mode(WIFI_AP_STA);
  WiFi.begin(SSID, PASSWORD);
  Serial.println("Connecting to WiFi...");

  delay(1000);

  int attempt = 0;
  while (WiFi.status() != WL_CONNECTED && attempt < 10)
  {
    delay(1000);
    attempt++;
    Serial.print("Attempt ");
    Serial.print(attempt);
    Serial.println(" failed...");
  }

  if (WiFi.status() == WL_CONNECTED)
  {
    Serial.println("Connected to WiFi successfully!");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
  }
  else
  {
    stopProgram();
  }
}

String getJoke()
{
  HTTPClient http;
  http.begin("https://v2.jokeapi.dev/joke/Any?format=txt");
  int httpCode = http.GET();

  String payload = "";
  if (httpCode > 0)
  {
    payload = http.getString();
    Serial.println("Joke retrieved: " + payload);
  }
  else
  {
    Serial.println("Failed to retrieve joke");
  }
  http.end();
  return payload;
}

void handleRoot()
{
  String html = "<!DOCTYPE html><html><head><title>Joke Server</title></head><body>";
  html += "<h1>ESP32 Joke Server</h1>";
  html += "<p>" + joke + "</p>";
  html += "<a href=\"/next\"><button>Next Joke</button></a>";
  html += "<button onclick=\"alert('Liked!')\">Like</button>";
  html += "<button onclick=\"alert('Disliked!')\">Dislike</button>";
  html += "</body></html>";
  server.send(200, "text/html", html);
}

void handleNextJoke()
{
  joke = getJoke();
  server.sendHeader("Location", "/");
  server.send(303);
}

void setup()
{
  Serial.begin(115200);
  connectToWiFi();

  server.on("/", handleRoot);
  server.on("/next", handleNextJoke);

  server.begin();
  Serial.println("Server started");
}

void loop()
{
  server.handleClient();
  reconnectWiFi();
  delay(5000);
}
