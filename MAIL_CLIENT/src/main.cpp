/*********
  Rui Santos
  Complete project details at https://RandomNerdTutorials.com/esp32-email-alert-temperature-threshold/

  Permission is hereby granted, free of charge, to any person obtaining a copy
  of this software and associated documentation files.
*********/

#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <HTTPClient.h>
#include <Arduino_JSON.h>
#include <ESP_Mail_Client.h>
#include <secrets.h>

#define SSID SSID_NAME
#define PASSWORD PASSWORD
#define API API
#define emailSenderAccount MAIL
#define emailSenderPassword PASSWROD
#define smtpServer "smtp.gmail.com"
#define smtpServerPort 465
#define emailSubject "[ALERT] ESP32 Temperature"

const char *ssid = SSID;
const char *password = PASSWORD;

// Your Domain name with URL path or IP address with path
String openWeatherMapApiKey = API;

// Default Recipient Email Address
String inputMessage = MAIL;
String enableEmailChecked = "checked";
String inputMessage2 = "true";
// Default Threshold Temperature Value
String inputMessage3 = "25.0";
String lastTemperature;

// HTML web page to handle 3 input fields (email_input, enable_email_input, threshold_input)
const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE HTML><html><head>
  <title>Email Notification with Temperature</title>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  </head><body>
  <h2>OpenWeather Temperature</h2> 
  <h3>%TEMPERATURE% &deg;C</h3>
  <h2>ESP Email Notification</h2>
  <form action="/get">
    Email Address <input type="email" name="email_input" value="%EMAIL_INPUT%" required><br>
    Enable Email Notification <input type="checkbox" name="enable_email_input" value="true" %ENABLE_EMAIL%><br>
    Temperature Threshold <input type="number" step="0.1" name="threshold_input" value="%THRESHOLD%" required><br>
    <input type="submit" value="Submit">
  </form>
</body></html>)rawliteral";

void notFound(AsyncWebServerRequest *request)
{
  request->send(404, "text/plain", "Not found");
}

AsyncWebServer server(80);

// Replaces placeholder with OpenWeather API temperature values
String processor(const String &var)
{
  if (var == "TEMPERATURE")
  {
    return lastTemperature;
  }
  else if (var == "EMAIL_INPUT")
  {
    return inputMessage;
  }
  else if (var == "ENABLE_EMAIL")
  {
    return enableEmailChecked;
  }
  else if (var == "THRESHOLD")
  {
    return inputMessage3;
  }
  return String();
}

// Flag variable to keep track if email notification was sent or not
bool emailSent = false;

const char *PARAM_INPUT_1 = "email_input";
const char *PARAM_INPUT_2 = "enable_email_input";
const char *PARAM_INPUT_3 = "threshold_input";

// Interval between sensor readings and API calls
unsigned long previousMillis = 0;
const long interval = 5000;

String jsonBuffer;

SMTPData smtpData;

void sendCallback(SendStatus msg)
{
  Serial.println(msg.info());
  if (msg.success())
  {
    Serial.println("----------------");
  }
}

bool sendEmailNotification(String emailMessage)
{
  smtpData.setLogin(smtpServer, smtpServerPort, emailSenderAccount, emailSenderPassword);
  smtpData.setSender("ESP32", emailSenderAccount);
  smtpData.setPriority("High");
  smtpData.setSubject(emailSubject);
  smtpData.setMessage(emailMessage, true);
  smtpData.addRecipient(inputMessage);
  smtpData.setSendCallback(sendCallback);

  if (!MailClient.sendMail(smtpData))
  {
    Serial.println("Error sending Email, " + MailClient.smtpErrorReason());
    return false;
  }
  smtpData.empty();
  return true;
}

void setup()
{
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  if (WiFi.waitForConnectResult() != WL_CONNECTED)
  {
    Serial.println("WiFi Failed!");
    return;
  }
  Serial.println();
  Serial.print("ESP IP Address: http://");
  Serial.println(WiFi.localIP());

  // Send web page to client
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request)
            { request->send_P(200, "text/html", index_html, processor); });

  // Receive an HTTP GET request at <ESP_IP>/get?email_input=<inputMessage>&enable_email_input=<inputMessage2>&threshold_input=<inputMessage3>
  server.on("/get", HTTP_GET, [](AsyncWebServerRequest *request)
            {
    if (request->hasParam(PARAM_INPUT_1)) {
      inputMessage = request->getParam(PARAM_INPUT_1)->value();
      if (request->hasParam(PARAM_INPUT_2)) {
        inputMessage2 = request->getParam(PARAM_INPUT_2)->value();
        enableEmailChecked = "checked";
      }
      else {
        inputMessage2 = "false";
        enableEmailChecked = "";
      }
      if (request->hasParam(PARAM_INPUT_3)) {
        inputMessage3 = request->getParam(PARAM_INPUT_3)->value();
      }
    }
    else {
      inputMessage = "No message sent";
    }
    Serial.println(inputMessage);
    Serial.println(inputMessage2);
    Serial.println(inputMessage3);
    request->send(200, "text/html", "HTTP GET request sent to your ESP.<br><a href=\"/\">Return to Home Page</a>"); });
  server.onNotFound(notFound);
  server.begin();
}

void loop()
{
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= interval)
  {
    previousMillis = currentMillis;

    // Fetch temperature data from OpenWeather API
    if (WiFi.status() == WL_CONNECTED)
    {
      String serverPath = "http://api.openweathermap.org/data/2.5/weather?q=" + city + "," + countryCode + "&APPID=" + openWeatherMapApiKey + "&units=metric";

      HTTPClient http;
      http.begin(serverPath);
      int httpResponseCode = http.GET();

      if (httpResponseCode > 0)
      {
        jsonBuffer = http.getString();
        JSONVar myObject = JSON.parse(jsonBuffer);

        if (JSON.typeof(myObject) != "undefined")
        {
          float temperature = double(myObject["main"]["temp"]);
          lastTemperature = String(temperature);
          Serial.print("Temperature: ");
          Serial.print(temperature);
          Serial.println(" Â°C");

          // Check if temperature is above threshold and if it needs to send the Email alert
          if (temperature > inputMessage3.toFloat() && inputMessage2 == "true" && !emailSent)
          {
            String emailMessage = String("Temperature above threshold. Current temperature: ") +
                                  String(temperature) + String("C");
            if (sendEmailNotification(emailMessage))
            {
              Serial.println(emailMessage);
              emailSent = true;
            }
            else
            {
              Serial.println("Email failed to send");
            }
          }
          else if ((temperature < inputMessage3.toFloat()) && inputMessage2 == "true" && emailSent)
          {
            String emailMessage = String("Temperature below threshold. Current temperature: ") +
                                  String(temperature) + String(" C");
            if (sendEmailNotification(emailMessage))
            {
              Serial.println(emailMessage);
              emailSent = false;
            }
            else
            {
              Serial.println("Email failed to send");
            }
          }
        }
        else
        {
          Serial.println("Failed to parse JSON");
        }
      }
      else
      {
        Serial.print("Error code: ");
        Serial.println(httpResponseCode);
      }
      http.end();
    }
    else
    {
      Serial.println("WiFi Disconnected");
    }
  }
}