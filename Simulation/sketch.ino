#include <DHT.h>
#include <ESP32Servo.h>

const int GAS_PIN = 34, DHT_PIN = 4, PIR_PIN = 27, CARD_PIN = 16;
const int LIGHT_PIN = 33, FAN_PIN = 26, BUZZER_PIN = 25, SERVO_PIN = 13;

const int GAS_LIMIT = 2500;               // adjust after reading normal value
const unsigned long LIGHT_TIME = 30000;   // 30 s
const unsigned long DOOR_TIME = 5000;     // 5 s

DHT dht(DHT_PIN, DHT22);
Servo door;
bool lightOn = false, fanOn = false, doorOpen = false;
unsigned long lastMotion = 0, doorStart = 0, lastRead = 0;

void beep() {
  for (int i = 0; i < 100; i++) {
    digitalWrite(BUZZER_PIN, HIGH); delayMicroseconds(250);
    digitalWrite(BUZZER_PIN, LOW);  delayMicroseconds(250);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIR_PIN, INPUT);
  pinMode(CARD_PIN, INPUT_PULLUP);
  pinMode(LIGHT_PIN, OUTPUT);
  pinMode(FAN_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  dht.begin();
  door.attach(SERVO_PIN, 500, 2400);
  door.write(0);
}

void loop() {
  unsigned long now = millis();

  if (digitalRead(PIR_PIN) == HIGH) { lastMotion = now; lightOn = true; }
  if (lightOn && now - lastMotion >= LIGHT_TIME) lightOn = false;
  digitalWrite(LIGHT_PIN, lightOn);

  if (digitalRead(CARD_PIN) == LOW && !doorOpen) {
    doorOpen = true; doorStart = now; door.write(90);
    Serial.println("Door OPEN");
  }
  if (doorOpen && now - doorStart >= DOOR_TIME) {
    doorOpen = false; door.write(0);
    Serial.println("Door LOCKED");
  }

  int gas = analogRead(GAS_PIN);
  if (gas > GAS_LIMIT) beep();

  if (now - lastRead >= 2000) {
    lastRead = now;
    float t = dht.readTemperature();
    if (isnan(t)) Serial.println("DHT read failed");
    else if (t > 28) fanOn = true;
    else if (t < 27) fanOn = false;
    digitalWrite(FAN_PIN, fanOn);
    Serial.printf("Gas %d%s | Temp %.1f | Fan %s | Light %s\n", gas,
      gas > GAS_LIMIT ? " ALARM" : "", t, fanOn ? "ON" : "OFF", lightOn ? "ON" : "OFF");
  }
  delay(20);
}
