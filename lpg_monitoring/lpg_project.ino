#define BLYNK_PRINT Serial
#define BLYNK_TEMPLATE_ID   "TMPL32Vh_yE2H"
#define BLYNK_TEMPLATE_NAME "LPG Monitor"
#define BLYNK_AUTH_TOKEN    "WE3JPUlC2sgHyYPavL2ymrDmUkuOMfRO"
#include <BlynkSimpleEsp32.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "HX711.h"

char ssid[] = "JYOTIBEN";
char pass[] = "Toral2017";

#define DT_PIN  25
#define SCK_PIN 26
#define IR_PIN  27

#define CAL_FACTOR   411.0
#define FULL_WEIGHT  800.0
#define EMPTY_WEIGHT 0.0

Adafruit_SSD1306 display(128, 64, &Wire, -1);
HX711 scale;

float lastG = -999;
String lastStatus = "";
unsigned long lastSend = 0;
bool alerted = false;

void msg(const char* l1, const char* l2 = "", const char* l3 = "") {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("LPG Monitor");
  display.println();
  display.println(l1);
  display.println(l2);
  display.println(l3);
  display.display();
}

void sendToBlynk(float g, int pct, const char* status) {
  if (!Blynk.connected()) return;
  if (millis() - lastSend < 2000) return;
  bool changed = fabs(g - lastG) >= 5 || String(status) != lastStatus;
  if (!changed && millis() - lastSend < 60000) return;
  Blynk.virtualWrite(V0, g);
  Blynk.virtualWrite(V1, pct);
  Blynk.virtualWrite(V2, status);
  lastG = g;
  lastStatus = status;
  lastSend = millis();
}

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);
  pinMode(IR_PIN, INPUT);

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.setTextColor(SSD1306_WHITE);

  scale.begin(DT_PIN, SCK_PIN);
  scale.set_scale(CAL_FACTOR);
  msg("Taring...", "Keep platform", "EMPTY");
  delay(2000);
  scale.tare();

  msg("Connecting to", "WiFi + Blynk...");
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);   // waits until connected
  msg("Blynk connected!");
  delay(1500);
}

void loop() {
  Blynk.run();

  bool present = (digitalRead(IR_PIN) == LOW);   // LOW = detected
  float g = 0, gas = 0, pct = 0;
  const char* status = "NO CYLINDER";

  if (present) {
    g = scale.get_units(5);
    if (g < 0) g = 0;
    gas = g - EMPTY_WEIGHT;
    if (gas < 0) gas = 0;
    pct = gas / (FULL_WEIGHT - EMPTY_WEIGHT) * 100.0;
    if (pct > 100) pct = 100;

    if (pct >= 90)      status = "FULL";
    else if (pct >= 40) status = "HALF";
    else if (pct >= 15) status = "LOW";
    else                status = "EMPTY";

    if (strcmp(status, "LOW") == 0 || strcmp(status, "EMPTY") == 0) {
      if (!alerted && Blynk.connected()) {
        Blynk.logEvent("low_gas", "LPG is low! Please refill.");
        alerted = true;
      }
    } else if (pct >= 40) {
      alerted = false;
    }
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  if (!present) {
    display.println("LPG Monitor");
    display.setCursor(92, 0);
    display.print(Blynk.connected() ? "Online" : "Offline");
    display.setTextSize(2);
    display.setCursor(0, 24);
    display.println("Place");
    display.println("cylinder");
  } else {
    display.print("Weight: ");
    display.print(g, 0);
    display.print(" g");
    display.setCursor(92, 0);
    display.print(Blynk.connected() ? "Online" : "Offline");

    display.setTextSize(2);
    display.setCursor(0, 12);
    display.print(pct, 0);
    display.println(" %");

    display.setTextSize(1);
    display.setCursor(0, 34);
    display.print("Gas: ");
    display.print(gas, 0);
    display.print(" g  ");
    display.println(status);

    display.drawRect(0, 48, 128, 12, SSD1306_WHITE);
    display.fillRect(2, 50, (int)(124 * pct / 100.0), 8, SSD1306_WHITE);
  }
  display.display();

  sendToBlynk(g, (int)pct, status);
}
