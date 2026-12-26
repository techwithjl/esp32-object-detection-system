// ---- Libraries ----
#include <stdbool.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ---- OLED screen Size ----
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// ---- Pins ----
#define OLED_SDA 21
#define OLED_SCL 22
#define TRIG 5
#define ECHO 18
#define LED 25

// ---- Initialize OLED display ----
Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  -1
);


void setup() {
  Serial.begin(115200);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(LED, OUTPUT);
  digitalWrite(TRIG, LOW);
  digitalWrite(LED, LOW);

  Wire.begin(OLED_SDA, OLED_SCL);

  if (!display.begin(
    SSD1306_SWITCHCAPVCC, 0x3C
  )) {
    Serial.println("OLED not detected!");
    while (true);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
}

void loop() {
  // ---- Measure distance ----
  display.clearDisplay();
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  unsigned long duration = pulseIn(ECHO, HIGH, 30000);

  bool invalid = (duration == 0);

  float distance = duration * 0.0343 / 2;

  // ---- Print distance, angle and status on the OLED screen ----
  display.setCursor(10, 10);
  display.println("JL OBJECT SYSTEM");

  display.setCursor(10, 30);
  display.print("Distance: ");
  Serial.print("Distance: ");

  if (invalid) {
    Serial.println("No echo detected.");
    display.print("N/A");
  }
  else {
    Serial.print(distance);
    Serial.println("cm.");
    display.print(distance);
    display.println(" cm");
  }

  display.setCursor(10, 40);
  display.print("Angle: ");
  display.println("N/A");
  // display.print("0");
  // display.println(" deg");

  display.setCursor(10, 50);
  if (invalid) {
    digitalWrite(LED, LOW); 
    display.println("Status: N/A");
  }
  else if (distance <= 10) {
    digitalWrite(LED, HIGH); 
    display.println("Status: OBJECT!");
  } 
  else {
    digitalWrite(LED, LOW);
    display.println("Status: Clear");
  }

  display.display();

  delay(300);
}
