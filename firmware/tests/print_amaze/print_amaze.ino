// print_amaze.ino — OLED multiline "amaze" sketch.
//
// Initialises the 128x64 SSD1306 over hardware I2C on the same pins the
// main firmware uses (PIN_SDA / PIN_SCL from src/config.h), prints
// "amaze" on three lines, and leaves it on the display.

#include <Arduino.h>
#include <U8g2lib.h>

#include "../../src/config.h"

#ifdef ROTATED_DISPLAY
static U8G2_SSD1306_128X64_NONAME_F_HW_I2C oled(U8G2_R2, U8X8_PIN_NONE, PIN_SCL, PIN_SDA);
#else
static U8G2_SSD1306_128X64_NONAME_F_HW_I2C oled(U8G2_R0, U8X8_PIN_NONE, PIN_SCL, PIN_SDA);
#endif

static void drawAmaze() {
  static const char* LINE = "amaze";
  static const int LINE_Y[] = {16, 32, 48};

  oled.clearBuffer();
  oled.setFontPosCenter();
  for (int y : LINE_Y) {
    int x = (OLED_W - oled.getStrWidth(LINE)) / 2;
    oled.drawStr(x, y, LINE);
  }
  oled.sendBuffer();
}

void setup() {
  Serial.begin(115200);
  Serial.println("print_amaze: bringing up SSD1306");
  oled.setBusClock(400000);
  oled.begin();
  oled.setFont(u8g2_font_ncenB14_tr);
  drawAmaze();
}

void loop() {}
