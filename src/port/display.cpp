#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <string.h>
#include "doomport.h"

#define OLED_W 128
#define OLED_H 64

#define SRC_W 240
#define SRC_H 160

static Adafruit_SSD1306 oled(
    OLED_W,
    OLED_H,
    &Wire,
    -1
);

static uint8_t palette[256];

static const uint8_t bayer4[4][4] = {
    {  0,  8,  2, 10 },
    { 12,  4, 14,  6 },
    {  3, 11,  1,  9 },
    { 15,  7, 13,  5 }
};

void DisplayInit(void)
{
    Wire.begin(21, 22);
    Wire.setClock(400000);

    if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println("OLED INIT FAILED");
        while (true) {
            delay(1000);
        }
    }

    oled.clearDisplay();
    oled.setTextColor(SSD1306_WHITE);
    oled.setTextSize(1);
    oled.setCursor(0, 0);
    oled.println("DOOM32");
    oled.println("Initializing...");
    oled.display();

    Serial.println("[OLED] SSD1306 initialized");
}

void DisplaySetPalette(const unsigned char* rgb768)
{
    for (int i = 0; i < 256; i++) {
        uint8_t r = rgb768[i * 3];
        uint8_t g = rgb768[i * 3 + 1];
        uint8_t b = rgb768[i * 3 + 2];

        palette[i] = (uint8_t)(
            (r * 77 + g * 150 + b * 29) >> 8
        );
    }
}

void DisplayPushFrame(const unsigned char* frame)
{
    if (!frame)
        return;

    oled.clearDisplay();

    for (int y = 0; y < OLED_H; y++) {
        int sy = y * SRC_H / OLED_H;

        for (int x = 0; x < OLED_W; x++) {
            int sx = x * SRC_W / OLED_W;

            uint8_t index = frame[sy * SRC_W + sx];
            uint8_t lum = palette[index];

            uint8_t threshold =
                bayer4[y & 3][x & 3] * 16 + 8;

            if (lum > threshold) {
                oled.drawPixel(x, y, SSD1306_WHITE);
            }
        }
    }

    oled.display();
}

void DisplayDrawText(const char* msg)
{
    oled.clearDisplay();
    oled.setTextSize(1);
    oled.setTextColor(SSD1306_WHITE);
    oled.setCursor(0, 0);
    oled.println("DOOM ERROR:");
    oled.println(msg);
    oled.display();
}

void DisplaySetMadctl(unsigned char v)
{
    (void)v;
}

void DisplayFillRect(
    int x,
    int y,
    int w,
    int h,
    unsigned short rgb565
)
{
    if (w <= 0 || h <= 0)
        return;

    int ox = x * OLED_W / 320;
    int oy = y * OLED_H / 240;
    int ow = max(1, w * OLED_W / 320);
    int oh = max(1, h * OLED_H / 240);

    bool white = rgb565 != 0;

    oled.fillRect(
        ox,
        oy,
        ow,
        oh,
        white ? SSD1306_WHITE : SSD1306_BLACK
    );

    oled.display();
}
