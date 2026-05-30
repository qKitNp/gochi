// print_hello.ino — OLED "Hello" sketch.
//
// Initialises the 128x64 SSD1306 over hardware I2C on the same pins the
// main firmware uses (PIN_SDA / PIN_SCL from src/config.h), prints
// "Hello", and leaves it on the display.

#include <Arduino.h>
#include <U8g2lib.h>

#include "../../src/config.h"

#ifdef ROTATED_DISPLAY
static U8G2_SSD1306_128X64_NONAME_F_HW_I2C oled(U8G2_R2, U8X8_PIN_NONE, PIN_SCL, PIN_SDA);
#else
static U8G2_SSD1306_128X64_NONAME_F_HW_I2C oled(U8G2_R0, U8X8_PIN_NONE, PIN_SCL, PIN_SDA);
#endif

static void drawHello() {
  oled.clearBuffer();
  oled.setFontPosCenter();
  const char* msg = "Hello";
  int x = (OLED_W - oled.getStrWidth(msg)) / 2;
  oled.drawStr(x, OLED_H / 2, msg);
  oled.sendBuffer();
}

void setup() {
  Serial.begin(115200);
  Serial.println("print_hello: bringing up SSD1306");
  oled.setBusClock(400000);
  oled.begin();
  oled.setFont(u8g2_font_ncenB14_tr);
  drawHello();
}

void loop() {}
