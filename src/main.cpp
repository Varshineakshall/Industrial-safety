#define BLYNK_TEMPLATE_ID "TMPL3R9ufViDv"
#define BLYNK_TEMPLATE_NAME "IOT Smart Industrial safety Monitoring System"
#define BLYNK_AUTH_TOKEN "tfMcjIC3UuoYJRy09GXU6tsz724A8gwf"

#include <Arduino.h>
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>

char ssid[] = "ESP32";
char pass[] = "12345678";

void sendSensor();

#define DHT_PIN 4
#define DHT_TYPE DHT22

#define GAS_PIN 34
#define VIB_PIN 35
#define BUZZER_PIN 25
#define RELAY_PIN 26

DHT dht(DHT_PIN, DHT_TYPE);
BlynkTimer timer;

int gasThreshold = 2500;
float tempThreshold = 50.0;

void setup() {

  Serial.begin(115200);

  pinMode(GAS_PIN, INPUT);
  pinMode(VIB_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(RELAY_PIN, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(RELAY_PIN, LOW);

  dht.begin();

  Serial.println("Connecting to Blynk...");

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  timer.setInterval(1000L, sendSensor);  

  Serial.println("SYSTEM STARTED");
}

void sendSensor() {

  int gas = analogRead(GAS_PIN);
  int vibration = digitalRead(VIB_PIN);
  float temp = dht.readTemperature();

  if (isnan(temp)) temp = 0;

  bool danger = false;

  if (gas > gasThreshold) danger = true;
  if (vibration == 1) danger = true;
  if (temp > tempThreshold) danger = true;

  Serial.println("---------------");
  Serial.print("Gas: "); Serial.println(gas);
  Serial.print("Vibration: "); Serial.println(vibration);
  Serial.print("Temp: "); Serial.println(temp);
  Serial.print("Danger: "); Serial.println(danger);

  Blynk.virtualWrite(V0, temp);
  Blynk.virtualWrite(V1, gas);
  Blynk.virtualWrite(V2, vibration);
  Blynk.virtualWrite(V3, danger);

  if (danger) {
    digitalWrite(BUZZER_PIN, HIGH);
    digitalWrite(RELAY_PIN, HIGH);
    Serial.println("🚨 ALERT ON");
  } else {
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(RELAY_PIN, LOW);
    Serial.println("✅ SYSTEM NORMAL");
  }
}

void loop() {
  Blynk.run();
  timer.run();
}