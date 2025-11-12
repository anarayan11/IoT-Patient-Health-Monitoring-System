#define BLYNK_TEMPLATE_ID "TMPL3HmDK0tnj"
#define BLYNK_TEMPLATE_NAME "MAX30102 Pukse Oximeter"
#define BLYNK_AUTH_TOKEN "aJvHwZFJKWA2TN0E-K_ydVsvmiqEe8z_"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <Wire.h>
#include "MAX30105.h"
#include "spo2_algorithm.h"

char ssid[] = "atmikha";      // replace with your hotspot name
char pass[] = "stfubropls";  // replace with your hotspot password

MAX30105 particleSensor;
#define REPORTING_PERIOD_MS 1000
uint32_t tsLastReport = 0;

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("Connecting to WiFi and Blynk...");
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // Force I2C pin mapping
  Wire.begin(21, 22);

  // Initialize MAX30102 sensor
  if (!particleSensor.begin(Wire, I2C_SPEED_STANDARD)) {
    Serial.println("MAX30102 not found. Check wiring!");
    while (1);
  }

  // Setup sensor with safe LED power levels
  particleSensor.setup();
  particleSensor.setPulseAmplitudeRed(0x0A);
  particleSensor.setPulseAmplitudeIR(0x0A);
  particleSensor.setPulseAmplitudeGreen(0x00); // disable green LED

  Serial.println("MAX30102 ready. Place finger on sensor.");
}

void loop() {
  Blynk.run();
  measureAndSend();
}

void measureAndSend() {
  long irValue = particleSensor.getIR();
  long redValue = particleSensor.getRed();

  if (irValue > 50000) { // Finger detected
    float spo2 = 0;
    float hr = 0;

    // Basic SPO2 estimation (for demo)
    float ratio = (float)redValue / (float)irValue;
    spo2 = 110 - 25 * ratio;
    if (spo2 > 100) spo2 = 100;
    if (spo2 < 70) spo2 = 70;

    // Simulated HR range for demo
    hr = random(70, 95);

    if (millis() - tsLastReport > REPORTING_PERIOD_MS) {
      tsLastReport = millis();

      Serial.print("Heart Rate: ");
      Serial.print(hr);
      Serial.print(" bpm | SpO2: ");
      Serial.print(spo2);
      Serial.println(" %");

      // Send to Blynk
      Blynk.virtualWrite(V0, hr);
      Blynk.virtualWrite(V1, spo2);
    }
  } else {
    Serial.println("Place finger on sensor...");
    delay(500);
  }
}
