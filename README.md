# Waveshare 2.42" OLED + ESP32

Simple, tested Arduino code for the **Waveshare 2.42 inch OLED Module** (128 × 64 pixels, SSD1309 chip) on an **ESP32 Dev Module**.

There are three sketches:

| Sketch | What it does |
|---|---|
| [`Display_Test`](sketches/Display_Test/Display_Test.ino) | Checks the screen works: a splash screen, some shapes, a counter and a bouncing ball |
| [`Kitty_Face`](sketches/Kitty_Face/Kitty_Face.ino) | A cute animated cat face with 8 expressions 🐱 |
| [`OLED_Diagnostic`](sketches/OLED_Diagnostic/OLED_Diagnostic.ino) | Helps you find the problem if the screen stays black |

---

## 1. What you need

- ESP32 Dev Module (any common 30-pin or 38-pin ESP32 board)
- Waveshare 2.42" OLED Module (it comes with a 7-wire cable)
- USB cable that can carry data, not just charge
- A computer with the **Arduino IDE** installed ([download it here](https://www.arduino.cc/en/software))

---

## 2. Wiring

![Wiring diagram](docs/wiring.svg)

| OLED pin | Connect to ESP32 | What it does |
|---|---|---|
| **VCC** | **3V3** | Power (+) |
| **GND** | **GND** | Power (−) |
| **DIN** | **GPIO 23** | Data from the ESP32 to the screen |
| **CLK** | **GPIO 18** | Clock (keeps the data in time) |
| **CS** | **GPIO 5** | "Chip select": tells the screen it's being talked to |
| **DC** | **GPIO 27** | Tells the screen if it's getting a picture or a command |
| **RST** | **GPIO 26** | Reset |

**Good to know:**

- **Use 3V3, not 5V or VIN.** The ESP32's pins work at 3.3 V, so power the screen from 3.3 V as well.
- **Unplug the USB cable while you wire.** Plug it back in when everything is connected.
- **Pin names on your board:** they may be printed as `D23`, `G23`, `IO23` or just `23`. They all mean GPIO 23.
- **Why GPIO 26 and 27?** Many ESP32 boards don't have GPIO 16 and 17 on their pins, so this project uses 26 and 27, which almost every board has. You can use other pins by changing the `#define` lines at the top of each sketch.

### SPI or I2C? Check the back of the module

This module can talk in two ways: **SPI** (the factory setting) or **I2C**. On the back, near the top-left, there's a small box labelled **SPI | I2C** with two tiny resistors or solder blobs.

- **These sketches use SPI.** Both parts need to sit on the **SPI** side, which is how the module comes from the factory.
- If both are on the **I2C** side, either move them back to SPI with a soldering iron, or use I2C mode (see [Using I2C mode](#using-i2c-mode-optional) below).
- If one is on each side, the screen won't work at all.

---

## 3. Set up the Arduino IDE (one time only)

### a) Add ESP32 support

1. Open the Arduino IDE.
2. Go to **Tools → Board → Boards Manager**.
3. Search for **esp32** and install **"esp32" by Espressif Systems**.

> **Can't find it?** Go to **File → Preferences** (on a Mac: **Arduino IDE → Settings**). In **Additional boards manager URLs**, paste
> `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
> then click OK and search again.

### b) Install the screen library

1. Go to **Tools → Manage Libraries** (or **Sketch → Include Library → Manage Libraries**).
2. Search for **U8g2**.
3. Install **"U8g2" by oliver** (olikraus).

That's the only extra library you need. `SPI`, `Wire` and `Arduino` come built in with the ESP32 support.

---

## 4. Upload a sketch

1. **Download this project:** click the green **Code** button at the top of this page → **Download ZIP**, then unzip it.
2. In the Arduino IDE, go to **File → Open** and open
   `sketches/Display_Test/Display_Test.ino`.
3. **Tools → Board → esp32 → ESP32 Dev Module**.
4. **Tools → Port:** pick the port that appears when you plug in the ESP32. On a Mac it looks like `/dev/cu.usbserial-…`, on Windows `COM3`, `COM4`, etc.
5. Click **Upload** (the ➡️ arrow button).
6. Wait for **"Done uploading"** at the bottom.

**What you should see:** a "Waveshare" splash screen, then shapes, then a screen with a counter, a bouncing ball and a progress bar. It repeats forever.

Once that works, open and upload **`Kitty_Face`** the same way. 🐱

> **No port shows up?** Your board probably needs a USB driver. Look at the small chip next to the USB socket:
> - If it says **CP2102**, install the [CP210x driver](https://www.silabs.com/developer-tools/usb-to-uart-bridge-vcp-drivers).
> - If it says **CH340**, install the CH340 driver from the chip maker, WCH ([wch-ic.com](https://www.wch-ic.com)). They have versions for Windows and Mac.
>
> Then unplug and replug the board.

---

## 5. The Kitty Face 🐱

The kitty has pointy ears (one twitches now and then), big sparkly eyes, a nose, an "ω" cat mouth and whiskers. It loops through these expressions, taking about 20 seconds for a full loop:

| Expression | What it looks like |
|---|---|
| Idle | Big shiny eyes that blink on their own |
| Looking around | Eyes glance left, then right |
| Happy | `^ ^` eyes, open mouth, blushing cheeks |
| Wink | One shiny eye and one `^` |
| Love | Heart eyes that beat like a heart |
| Surprised | Wide ring eyes and a small `o` mouth |
| Sleepy | Closed `u u` eyes with floating "z z Z" |

**Change the order or timing:** look at `loop()` at the bottom of `Kitty_Face.ino`. Each `play(...)` line is one expression:

```cpp
//   eyes        mouth        blush  look  time (ms)
play(EYES_LOVE,  MOUTH_OPEN,  true,  0,    3000);   // heart eyes + open mouth for 3 seconds
```

- **Eyes:** `EYES_OPEN`, `EYES_BLINK`, `EYES_HAPPY`, `EYES_WINK`, `EYES_LOVE`, `EYES_SURPRISED`, `EYES_SLEEPY`
- **Mouths:** `MOUTH_W` (cat mouth), `MOUTH_OPEN`, `MOUTH_O`
- **Look:** `0` = straight ahead, `-5` = left, `5` = right

---

## 6. Screen is black? Fix it step by step

| Problem | What to try |
|---|---|
| **Screen stays black** | 1. Check the SPI/I2C parts on the back are on the **SPI** side. 2. Check every wire against the table above. 3. Measure **VCC to GND on the module** with a multimeter: it should read about **3.3 V**. 4. Gently push the orange ribbon fully into the white connector on the back of the module. |
| **Still black** | Upload **`OLED_Diagnostic`** and open **Tools → Serial Monitor** at **115200** baud. Watch the screen: if it shows **TEST A** or **TEST B** in white, your wiring works. See the next row. |
| **Diagnostic shows TEST B, not TEST A** | In your sketch, change `U8G2_SSD1309_128X64_NONAME0_F_4W_HW_SPI` to `U8G2_SSD1309_128X64_NONAME2_F_4W_HW_SPI`. Some batches of this module need it. |
| **Picture is shifted or garbled** | Same fix as above: switch `NONAME0` to `NONAME2`. |
| **Upload fails with "Failed to connect"** | Hold the **BOOT** button on the ESP32 when "Connecting…" appears, and let go when it starts writing. |
| **Upload fails with "port busy"** | Close the **Serial Monitor** tab first. Only one program can use the port at a time. |
| **Too dim or too bright** | Change `u8g2.setContrast(200);`. It goes from `0` to `255`. |
| **Upside down** | Change `U8G2_R0` to `U8G2_R2` in the line that sets up the display. |
| **Diagnostic says "found device at 0x3C"** | Your module is in **I2C** mode. See below. |

---

## 7. Using I2C mode (optional)

If the parts on the back are on the **I2C** side, the pins change meaning:

| OLED pin | In I2C mode | Connect to |
|---|---|---|
| DIN | SDA (data) | GPIO 23 |
| CLK | SCL (clock) | GPIO 18 |
| DC | Address select: **GND → address 0x3C** | GND (or GPIO 27 set LOW) |
| CS | Not used | Leave it, or GND |
| RST | Reset | GPIO 26 |
| VCC / GND | Power | 3V3 / GND |

In the sketch, replace the display line with:

```cpp
#include <Wire.h>
U8G2_SSD1309_128X64_NONAME0_F_HW_I2C u8g2(U8G2_R0, /* reset=*/ 26, /* clock=*/ 18, /* data=*/ 23);
```

> ⚠️ The SPI setup above was tested on a real module. I2C mode was **not** confirmed: the I2C module we tried turned out to be faulty. SPI is the safer choice.

---

## 8. Draw your own stuff (U8g2 cheat sheet)

```cpp
u8g2.clearBuffer();                     // start a new frame (blank)
u8g2.setFont(u8g2_font_6x10_tr);        // choose a font
u8g2.drawStr(0, 10, "Hello!");          // text at x=0, y=10 (y is the bottom of the letters)
u8g2.setCursor(0, 30); u8g2.print(42);  // print numbers or variables
u8g2.drawFrame(10, 10, 30, 20);         // empty rectangle: x, y, width, height
u8g2.drawBox(10, 10, 30, 20);           // filled rectangle
u8g2.drawCircle(64, 32, 10);            // empty circle: centre x, centre y, radius
u8g2.drawDisc(64, 32, 10);              // filled circle
u8g2.drawLine(0, 0, 127, 63);           // line from one point to another
u8g2.sendBuffer();                      // show the frame on the screen
```

- The screen is **128 pixels wide** (x = 0 to 127) and **64 pixels tall** (y = 0 to 63). The point (0, 0) is the **top-left** corner.
- Fonts: see the [U8g2 font list](https://github.com/olikraus/u8g2/wiki/fntlistall).
- All drawing commands: see the [U8g2 reference](https://github.com/olikraus/u8g2/wiki/u8g2reference).

---

## Tested with

- ESP32 Dev Module board
- Waveshare 2.42" OLED Module in SPI mode
- Arduino IDE 2 · esp32 board package 3.3.12 · U8g2 2.36.19
