/*
  Waveshare 2.42" OLED diagnostic for ESP32
  Same wiring as Display_Test:
    DIN=23  CLK=18  CS=5  DC=27  RST=26  VCC=3V3  GND=GND

  Cycles through:
    1. I2C scan on DIN/CLK (detects a module set to I2C mode)
    2. SPI, NONAME0 variant  -> full white screen + "TEST A"
    3. SPI, NONAME2 variant  -> full white screen + "TEST B"
    4. I2C, if a device was found -> "TEST I2C"
  Open Serial Monitor at 115200 to see which step is running.
*/

#include <Arduino.h>
#include <Wire.h>
#include <U8g2lib.h>

#define PIN_DIN  23
#define PIN_CLK  18
#define PIN_CS   5
#define PIN_DC   27
#define PIN_RST  26

U8G2_SSD1309_128X64_NONAME0_F_4W_SW_SPI oledA(U8G2_R0, PIN_CLK, PIN_DIN, PIN_CS, PIN_DC, PIN_RST);
U8G2_SSD1309_128X64_NONAME2_F_4W_SW_SPI oledB(U8G2_R0, PIN_CLK, PIN_DIN, PIN_CS, PIN_DC, PIN_RST);
U8G2_SSD1309_128X64_NONAME0_F_SW_I2C    oledI2C(U8G2_R0, PIN_CLK, PIN_DIN, PIN_RST);

uint8_t i2cAddr = 0;

void resetOled() {
  pinMode(PIN_RST, OUTPUT);
  digitalWrite(PIN_RST, LOW);
  delay(20);
  digitalWrite(PIN_RST, HIGH);
  delay(100);
}

void scanI2C() {
  Serial.println("[1] I2C scan on SDA=23 SCL=18 ...");
  pinMode(PIN_CS, OUTPUT); digitalWrite(PIN_CS, LOW);
  pinMode(PIN_DC, OUTPUT); digitalWrite(PIN_DC, LOW);
  resetOled();
  Wire.begin(PIN_DIN, PIN_CLK);
  i2cAddr = 0;
  for (uint8_t a = 1; a < 127; a++) {
    Wire.beginTransmission(a);
    if (Wire.endTransmission() == 0) {
      Serial.printf("    found device at 0x%02X  -> module is in I2C mode!\n", a);
      if (!i2cAddr) i2cAddr = a;
    }
  }
  if (!i2cAddr) Serial.println("    nothing found (expected if module is in SPI mode)");
  Wire.end();
}

void fillTest(U8G2 &d, const char *label) {
  d.begin();
  d.setContrast(255);
  d.setPowerSave(0);
  d.clearBuffer();
  d.drawBox(0, 0, 128, 64);              // whole screen white
  d.setDrawColor(0);
  d.setFont(u8g2_font_ncenB14_tr);
  d.drawStr(20, 40, label);              // label punched out in black
  d.setDrawColor(1);
  d.sendBuffer();
}

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("\n=== Waveshare 2.42 OLED diagnostic ===");
}

void loop() {
  scanI2C();

  Serial.println("[2] SPI test A (NONAME0) - screen should be WHITE with 'TEST A'");
  fillTest(oledA, "TEST A");
  delay(4000);

  Serial.println("[3] SPI test B (NONAME2) - screen should be WHITE with 'TEST B'");
  fillTest(oledB, "TEST B");
  delay(4000);

  if (i2cAddr) {
    Serial.println("[4] I2C test - screen should be WHITE with 'TEST I2C'");
    oledI2C.setI2CAddress(i2cAddr << 1);
    fillTest(oledI2C, "TEST I2C");
    delay(4000);
  }
}
