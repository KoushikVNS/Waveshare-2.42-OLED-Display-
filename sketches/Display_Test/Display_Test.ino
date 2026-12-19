/*
  Waveshare 2.42" OLED (SSD1309, 128x64, 4-wire SPI) on ESP32 Dev Module
  Library: U8g2 (Library Manager -> "U8g2" by olikraus)

  Wiring (ESP32 hardware VSPI):
    OLED VCC -> 3V3
    OLED GND -> GND
    OLED DIN -> GPIO 23  (MOSI)
    OLED CLK -> GPIO 18  (SCK)
    OLED CS  -> GPIO 5
    OLED DC  -> GPIO 27
    OLED RST -> GPIO 26

  Module must be jumpered to SPI (factory default).
*/

#include <Arduino.h>
#include <SPI.h>
#include <U8g2lib.h>

#define OLED_CS   5
#define OLED_DC   27
#define OLED_RST  26

// Full-buffer mode, hardware SPI (CLK=18, DIN=23 on ESP32 VSPI).
// If the picture is shifted/garbled, try U8G2_SSD1309_128X64_NONAME2_F_4W_HW_SPI.
U8G2_SSD1309_128X64_NONAME0_F_4W_HW_SPI u8g2(U8G2_R0, OLED_CS, OLED_DC, OLED_RST);

void showSplash() {
  u8g2.clearBuffer();
  u8g2.drawFrame(0, 0, 128, 64);
  u8g2.setFont(u8g2_font_ncenB12_tr);
  u8g2.drawStr(14, 26, "Waveshare");
  u8g2.setFont(u8g2_font_6x10_tr);
  u8g2.drawStr(16, 42, "2.42\" OLED SSD1309");
  u8g2.drawStr(34, 56, "ESP32 ready");
  u8g2.sendBuffer();
}

void showShapes() {
  u8g2.clearBuffer();
  u8g2.drawBox(4, 4, 30, 20);
  u8g2.drawFrame(40, 4, 30, 20);
  u8g2.drawDisc(92, 14, 10);
  u8g2.drawCircle(116, 14, 9);
  u8g2.drawTriangle(4, 60, 24, 32, 44, 60);
  u8g2.drawRFrame(52, 32, 72, 28, 6);
  u8g2.setFont(u8g2_font_6x10_tr);
  u8g2.drawStr(64, 50, "Shapes!");
  u8g2.sendBuffer();
}

// Live screen: uptime counter + bouncing ball + progress bar
void showLive(unsigned long durationMs) {
  int x = 10, y = 30, dx = 2, dy = 1;
  unsigned long start = millis();

  while (millis() - start < durationMs) {
    u8g2.clearBuffer();

    u8g2.setFont(u8g2_font_6x10_tr);
    u8g2.drawStr(0, 9, "Uptime:");
    u8g2.setCursor(48, 9);
    u8g2.print(millis() / 1000);
    u8g2.print(" s");
    u8g2.drawHLine(0, 12, 128);

    // Bouncing ball inside the area between the header and the bar
    x += dx;
    y += dy;
    if (x <= 4 || x >= 123) dx = -dx;
    if (y <= 18 || y >= 49) dy = -dy;
    u8g2.drawDisc(x, y, 4);

    // Progress bar for this screen
    int w = map(millis() - start, 0, durationMs, 0, 124);
    u8g2.drawFrame(0, 55, 128, 9);
    u8g2.drawBox(2, 57, w, 5);

    u8g2.sendBuffer();
    delay(20);
  }
}

void setup() {
  Serial.begin(115200);
  u8g2.begin();
  u8g2.setContrast(200);   // 0..255
  Serial.println("OLED initialised (SPI)");
}

void loop() {
  showSplash();
  delay(2500);

  showShapes();
  delay(2500);

  showLive(6000);
}
