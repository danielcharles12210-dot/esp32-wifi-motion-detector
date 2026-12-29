#include <WiFi.h>
#include "secrets.h"

float mean, var, limit = 1.0;         // limit = minimum variance threshold
int n = 0;

void setup() {
  Serial.begin(115200);
  pinMode(2, OUTPUT);                 // onboard LED on most boards

  WiFi.begin(SSID, PASS);
  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected! Calibrating, stay still...");

  WiFi.setSleep(false);
  mean = WiFi.RSSI();
}

void loop() {
  float d = WiFi.RSSI() - mean;
  mean += 0.1 * d;
  var = 0.9 * (var + 0.1 * d * d);

  if (n < 150) {                      // 15 s calibration
    if (++n > 50) limit = max(limit, var * 2);
    if (n == 150) Serial.println("Ready!");
  } else {
    bool motion = var > limit;
    digitalWrite(2, motion);
    Serial.printf("var:%.2f limit:%.2f %s\n", var, limit, motion ? "MOTION" : "");
  }
  delay(100);
}
