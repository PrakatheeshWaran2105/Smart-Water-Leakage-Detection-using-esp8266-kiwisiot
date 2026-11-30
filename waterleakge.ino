
#include <KiwisIoT.h>

// WiFi Credentials
const char* ssid = "wifiname";
const char* pass = "wifipassword";

// KiwisIoT Topic ID
const char* topic = "dash id";

// Initialize KiwisIoT
KiwisIoT kiwisiot(ssid, pass, topic);

// Pin Configuration
#define RAIN_SENSOR A0
#define LED_PIN D6
#define BUZZER_PIN D7

// Sensor Threshold
#define WATER_THRESHOLD 700

int previousStatus = -1;

void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  kiwisiot.begin();

  Serial.println("Smart Water Leakage Detection Started");
}

void loop() {
  kiwisiot.run();

  int sensorValue = analogRead(RAIN_SENSOR);

  Serial.print("Sensor Value: ");
  Serial.println(sensorValue);

  int waterStatus;

  if (sensorValue < WATER_THRESHOLD) {
    waterStatus = 1;  // Water Leakage
  } else {
    waterStatus = 0;  // Normal
  }

  digitalWrite(LED_PIN, waterStatus ? HIGH : LOW);
  digitalWrite(BUZZER_PIN, waterStatus ? HIGH : LOW);

  // Send numeric value to KiwisIoT
  kiwisiot.send("WaterLeakage", waterStatus);

  if (waterStatus != previousStatus) {
    if (waterStatus == 1) {
      Serial.println("WATER LEAK DETECTED - VALUE: 1");
    } else {
      Serial.println("NORMAL - VALUE: 0");
    }

    previousStatus = waterStatus;
  }

  delay(2000);
}
