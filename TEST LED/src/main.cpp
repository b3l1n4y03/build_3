#include <Arduino.h>

#define LEDGR 14
#define LEDGE 13
#define LEDRO 21
#define LEDIN 2

void setup() {
  pinMode(LEDGR, OUTPUT);
  pinMode(LEDGE, OUTPUT);
  pinMode(LEDRO, OUTPUT);
  pinMode(LEDIN, OUTPUT);
}

void loop() {
  digitalWrite(LEDGR, HIGH);
  delay(1000);
  digitalWrite(LEDGE, HIGH);
  delay(1000);
  digitalWrite(LEDRO, HIGH);
  delay(1000);
  digitalWrite(LEDIN, HIGH);
  delay(1000);
  digitalWrite(LEDGR, LOW);
  delay(1000);
  digitalWrite(LEDGE, LOW);
  delay(1000);
  digitalWrite(LEDRO, LOW);
  delay(1000);
  digitalWrite(LEDIN, LOW);
  delay(1000);
}