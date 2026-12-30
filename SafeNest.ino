#define BLYNK_TEMPLATE_ID   "TMPL6BMeP7E8g"
#define BLYNK_TEMPLATE_NAME "SafeNest"
#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32_SSL.h>
#include "secrets.h"
BlynkTimer timer;
bool lastMotion = false;

void checkMotion() {
  static int n = 0;
  if (++n % 25 == 0) Serial.println(WiFi.status() == WL_CONNECTED ? "WiFi OK" : "WiFi NOT connected");
  bool motion = digitalRead(27) == HIGH;
  digitalWrite(33, motion);
  if (motion != lastMotion) {
    lastMotion = motion;
    Blynk.virtualWrite(V0, motion ? 1 : 0);
    Serial.println(motion ? "MOTION" : "no motion");
  }
}

BLYNK_CONNECTED() {
  Blynk.virtualWrite(V0, lastMotion ? 1 : 0);
}

void setup() {
  Serial.begin(115200);
  pinMode(27, INPUT);
  pinMode(33, OUTPUT);
  WiFi.begin(ssid, pass);
  Blynk.config(BLYNK_AUTH_TOKEN);
  timer.setInterval(200L, checkMotion);
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) Blynk.run();
  timer.run();
}
