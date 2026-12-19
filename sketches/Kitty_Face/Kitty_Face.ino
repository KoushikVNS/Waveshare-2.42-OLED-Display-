/*
  Cute kitty face on Waveshare 2.42" OLED (SSD1309, 128x64, SPI) + ESP32
  Library: U8g2

  Wiring:
    VCC -> 3V3   GND -> GND
    DIN -> 23    CLK -> 18
    CS  -> 5     DC  -> 27    RST -> 26

  Expressions: normal (with auto-blink), look left/right, happy, wink,
  love (beating hearts), surprised, sleepy (floating Zzz).
*/

#include <Arduino.h>
#include <SPI.h>
#include <U8g2lib.h>

#define OLED_CS   5
#define OLED_DC   27
#define OLED_RST  26

U8G2_SSD1309_128X64_NONAME0_F_4W_HW_SPI u8g2(U8G2_R0, OLED_CS, OLED_DC, OLED_RST);

enum Eyes  { EYES_OPEN, EYES_BLINK, EYES_HAPPY, EYES_WINK, EYES_LOVE, EYES_SURPRISED, EYES_SLEEPY };
enum Mouth { MOUTH_W, MOUTH_OPEN, MOUTH_O };

const int EYE_L = 38;    // left eye centre x
const int EYE_R = 88;    // right eye centre x
const int EYE_Y = 28;    // eye centre y

// Mirror an x coordinate around the face centre (x = 63)
int mx(int x) { return 126 - x; }

const uint8_t LOWER = U8G2_DRAW_LOWER_LEFT | U8G2_DRAW_LOWER_RIGHT;
const uint8_t UPPER = U8G2_DRAW_UPPER_LEFT | U8G2_DRAW_UPPER_RIGHT;

// ---------- face parts ----------

void drawEars(bool twitch) {
  // left ear (tip flicks when twitching)
  int tx = twitch ? 7 : 10, ty = twitch ? 3 : 0;
  u8g2.drawLine(4, 22, tx, ty);
  u8g2.drawLine(tx, ty, 28, 8);
  u8g2.drawTriangle(9, 17, tx + 2, ty + 6, 22, 10);

  // right ear
  u8g2.drawLine(mx(4), 22, mx(10), 0);
  u8g2.drawLine(mx(10), 0, mx(28), 8);
  u8g2.drawTriangle(mx(9), 17, mx(12), 6, mx(22), 10);
}

void drawWhiskers() {
  const int w[3][4] = { {50, 46, 20, 44}, {50, 49, 18, 50}, {50, 52, 20, 57} };
  for (auto &l : w) {
    u8g2.drawLine(l[0], l[1], l[2], l[3]);
    u8g2.drawLine(mx(l[0]), l[1], mx(l[2]), l[3]);
  }
}

void drawBlush() {
  for (int i = 0; i < 3; i++) {
    int x = 24 + i * 4;
    u8g2.drawLine(x, 42, x + 3, 39);
    u8g2.drawLine(mx(x), 42, mx(x + 3), 39);
  }
}

void drawNoseAndMouth(Mouth m) {
  u8g2.drawTriangle(59, 36, 67, 36, 63, 40);   // nose

  if (m == MOUTH_O) {
    u8g2.drawCircle(63, 46, 3);
    return;
  }
  // "ω" cat mouth
  u8g2.drawVLine(63, 40, 4);
  u8g2.drawCircle(59, 43, 4, LOWER);
  u8g2.drawCircle(67, 43, 4, LOWER);

  if (m == MOUTH_OPEN)
    u8g2.drawDisc(63, 47, 4, LOWER);
}

void drawHeart(int cx, int cy, int s) {
  u8g2.drawDisc(cx - s, cy - 2, s);
  u8g2.drawDisc(cx + s, cy - 2, s);
  u8g2.drawTriangle(cx - 2 * s, cy - 1, cx + 2 * s, cy - 1, cx, cy - 1 + 2 * s);
}

void drawEye(int cx, int cy, Eyes e, int dx, int frame) {
  switch (e) {
    case EYES_OPEN:
      cx += dx;
      u8g2.drawDisc(cx, cy, 10);
      u8g2.setDrawColor(0);                 // sparkly highlights
      u8g2.drawDisc(cx - 3, cy - 4, 3);
      u8g2.drawDisc(cx + 4, cy + 4, 1);
      u8g2.setDrawColor(1);
      break;

    case EYES_BLINK:
      u8g2.drawBox(cx - 9, cy, 19, 2);
      break;

    case EYES_HAPPY:                        // ^ ^
      u8g2.drawCircle(cx, cy + 5, 9, UPPER);
      u8g2.drawCircle(cx, cy + 5, 8, UPPER);
      break;

    case EYES_SLEEPY:                       // u u
      u8g2.drawCircle(cx, cy - 3, 8, LOWER);
      u8g2.drawCircle(cx, cy - 3, 7, LOWER);
      break;

    case EYES_LOVE:                         // beating hearts
      drawHeart(cx, cy, (frame / 8) % 2 ? 6 : 5);
      break;

    case EYES_SURPRISED:
      u8g2.drawCircle(cx, cy, 10);
      u8g2.drawCircle(cx, cy, 9);
      u8g2.drawDisc(cx, cy, 4);
      u8g2.setDrawColor(0);
      u8g2.drawDisc(cx - 1, cy - 2, 1);
      u8g2.setDrawColor(1);
      break;

    default:
      break;
  }
}

void drawZzz(int frame) {
  u8g2.setFont(u8g2_font_6x10_tr);
  for (int i = 0; i < 3; i++) {
    int p = (frame + i * 20) % 60;          // 0..59 rising phase
    int x = 56 + i * 5 + p / 12;
    int y = 18 - p / 4;
    u8g2.drawStr(x, y, i == 2 ? "Z" : "z");
  }
}

// ---------- one frame ----------

void drawFace(Eyes e, Mouth m, bool blush, int dx, int frame) {
  u8g2.clearBuffer();

  drawEars(frame % 100 < 3);
  drawWhiskers();
  drawNoseAndMouth(m);
  if (blush) drawBlush();

  if (e == EYES_WINK) {
    drawEye(EYE_L, EYE_Y, EYES_OPEN, 0, frame);
    drawEye(EYE_R, EYE_Y, EYES_HAPPY, 0, frame);
  } else {
    drawEye(EYE_L, EYE_Y, e, dx, frame);
    drawEye(EYE_R, EYE_Y, e, dx, frame);
  }

  if (e == EYES_SLEEPY) drawZzz(frame);

  u8g2.sendBuffer();
}

// Show an expression for `ms` milliseconds (~30 fps). autoBlink adds natural blinks.
void play(Eyes e, Mouth m, bool blush, int dx, unsigned long ms, bool autoBlink = false) {
  static int frame = 0;
  unsigned long start = millis();
  while (millis() - start < ms) {
    Eyes shown = e;
    if (autoBlink && (millis() - start) % 2600 > 2450) shown = EYES_BLINK;
    drawFace(shown, m, blush, dx, frame++);
    delay(30);
  }
}

void blink(int times = 1) {
  for (int i = 0; i < times; i++) {
    play(EYES_BLINK, MOUTH_W, false, 0, 120);
    play(EYES_OPEN,  MOUTH_W, false, 0, 150);
  }
}

void setup() {
  Serial.begin(115200);
  u8g2.begin();
  u8g2.setContrast(200);
  Serial.println("Kitty ready =^.^=");
}

void loop() {
  play(EYES_OPEN, MOUTH_W, false, 0, 3000, true);   // idle, blinking
  play(EYES_OPEN, MOUTH_W, false, -5, 1200);        // look left
  play(EYES_OPEN, MOUTH_W, false,  5, 1200);        // look right
  play(EYES_OPEN, MOUTH_W, false,  0, 600);
  blink(2);

  play(EYES_HAPPY,     MOUTH_OPEN, true,  0, 2200); // ^ω^
  play(EYES_WINK,      MOUTH_W,    true,  0, 1600); // wink
  play(EYES_LOVE,      MOUTH_W,    true,  0, 2800); // heart eyes
  play(EYES_SURPRISED, MOUTH_O,    false, 0, 1600); // :O
  blink();

  play(EYES_OPEN,   MOUTH_W, false, 0, 1500, true);
  play(EYES_SLEEPY, MOUTH_W, false, 0, 4500);       // zzz
  blink();
}
