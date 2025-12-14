// ===== Blynk 2.0 Template Info =====
#define BLYNK_TEMPLATE_ID "TMPL3SvLhHQrs"
#define BLYNK_TEMPLATE_NAME "Smart Water Controller"
#define BLYNK_AUTH_TOKEN "2zNnJDJ80YLsM8ROaajDyqf0c1SN--fG"

// ===== Libraries =====
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

// ===== Hardware Pins =====
#define SENSOR_PIN 14   // Water level sensor
#define RELAY_PIN 26    // Relay controlling pump

// ===== WiFi Credentials =====
char ssid[] = "Munnu";
char pass[] = "munnukutty";

// ===== Blynk Virtual Pins =====
#define VPIN_WATER_LEVEL V0
#define VPIN_PUMP_CONTROL V1
#define VPIN_STATUS V2

// ===== Variables =====
enum State { MOTOR_OFF, MOTOR_ON };
State currentState = MOTOR_OFF;

unsigned long motorTimer = 0;
unsigned long lastStableTime = 0;
int lastWaterLevel = HIGH;     // Assume tank full at start (no water = HIGH)
bool manualControl = false;
String lastStatusText = "";

// ===== Blynk Manual Control =====
BLYNK_WRITE(VPIN_PUMP_CONTROL) {
  manualControl = param.asInt() == 1;

  if (manualControl) {
    digitalWrite(RELAY_PIN, LOW); // Motor ON
    lastStatusText = "Manual: Pump ON";
  } else {
    digitalWrite(RELAY_PIN, HIGH); // Motor OFF
    currentState = MOTOR_OFF;      // Reset auto state
    lastStatusText = "Manual: Pump OFF";
  }

  Blynk.virtualWrite(VPIN_STATUS, lastStatusText);
}

// ===== Setup =====
void setup() {
  Serial.begin(115200);
  pinMode(SENSOR_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH); // Motor OFF initially

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  Serial.println("Connected to Blynk Cloud!");
}

// ===== Main Loop =====
void loop() {
  Blynk.run();

  int waterLevel = digitalRead(SENSOR_PIN); // HIGH = no water, LOW = water present
  unsigned long now = millis();

  // --- Stable reading check (to avoid bouncing) ---
  if (waterLevel != lastWaterLevel) {
    lastStableTime = now;
    lastWaterLevel = waterLevel;
  }

  if (now - lastStableTime > 1000) { // stable >1 sec
    int levelPercent = (waterLevel == LOW) ? 100 : 0;
    Blynk.virtualWrite(VPIN_WATER_LEVEL, levelPercent);

    if (!manualControl) {
      String statusText = "";

      switch (currentState) {
        case MOTOR_OFF:
          if (waterLevel == HIGH) { // No water detected
            digitalWrite(RELAY_PIN, LOW); // Pump ON
            currentState = MOTOR_ON;
            motorTimer = 0; // reset timer
            statusText = "Auto: No Water → Pump ON";
          } else {
            digitalWrite(RELAY_PIN, HIGH); // Water present
            statusText = "Auto: Tank Full → Pump OFF";
          }
          break;

        case MOTOR_ON:
          if (waterLevel == LOW) { // Water detected again
            if (motorTimer == 0) {
              motorTimer = now; // start 5s timer
              statusText = "Auto: Water detected → 5s Top-up";
            }

            if (now - motorTimer < 5000) {
              digitalWrite(RELAY_PIN, LOW); // keep pump ON for 5s
              statusText = "Auto: Top-up running (5s)";
            } else {
              digitalWrite(RELAY_PIN, HIGH); // turn OFF pump
              currentState = MOTOR_OFF;
              motorTimer = 0;
              statusText = "Auto: Top-up done → Pump OFF";
            }
          } else { // Still no water
            digitalWrite(RELAY_PIN, LOW); // keep pump ON
            motorTimer = 0; // reset timer
            statusText = "Auto: Pump ON → Filling tank";
          }
          break;
      }

      // Update status only if changed
      static String previousStatus = "";
      if (statusText != previousStatus) {
        previousStatus = statusText;
        lastStatusText = statusText;
        Blynk.virtualWrite(VPIN_STATUS, statusText);
        Serial.println(statusText);
      }
    }
  }
}
