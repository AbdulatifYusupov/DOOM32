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

#define VIEW_W 96
#define VIEW_H 64
#define VIEW_X 16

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

static uint8_t sxTable[OLED_W];
static uint8_t syTable[OLED_H];

static uint32_t renderTotalUs = 0;
static uint32_t transferTotalUs = 0;
static uint32_t measuredFrames = 0;


static const uint8_t bayer2[2][2] = {
    {0, 2},
    {3, 1}
};

static bool useBayer2 = false;

void DisplayToggleDither(void)
{
    useBayer2 = !useBayer2;

    Serial.printf(
        "[OLED] Dithering: Bayer %s\n",
        useBayer2 ? "2x2" : "4x4"
    );
}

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

    // Fullscreen 128x64 scaling
    for (int x = 0; x < OLED_W; x++) {
        sxTable[x] = (uint8_t)(x * SRC_W / OLED_W);
    }

    for (int y = 0; y < OLED_H; y++) {
        syTable[y] = (uint8_t)(y * SRC_H / OLED_H);
    }

    oled.clearDisplay();
    oled.setTextColor(SSD1306_WHITE);
    oled.setTextSize(1);
    oled.setCursor(0, 0);
    oled.println("DOOM32");
    oled.println("Initializing...");
    oled.display();

    Serial.println("[OLED] SSD1306 initialized");
    Serial.println("[OLED] Fullscreen mode: 128x64");
}

void DisplaySetPalette(const unsigned char* rgb768)
{
    if (!rgb768)
        return;

    for (int i = 0; i < 256; i++) {
        const uint32_t r = rgb768[i * 3];
        const uint32_t g = rgb768[i * 3 + 1];
        const uint32_t b = rgb768[i * 3 + 2];

        palette[i] = (uint8_t)(
            (r * 77 + g * 150 + b * 29) >> 8
        );
    }
}

void DisplayPushFrame(const unsigned char* frame)
{
    if (!frame)
        return;

    const uint32_t renderStart = micros();

    uint8_t* buffer = oled.getBuffer();
    if (!buffer)
        return;

    memset(buffer, 0, OLED_W * OLED_H / 8);

    for (int y = 0; y < OLED_H; y++) {
        const uint8_t* srcRow = frame + syTable[y] * SRC_W;

        const uint8_t bit = 1U << (y & 7);
        const int pageOffset = (y >> 3) * OLED_W;

        for (int x = 0; x < OLED_W; x++) {
            const uint8_t index = srcRow[sxTable[x]];
            const uint8_t lum = palette[index];

            const uint8_t threshold = useBayer2
                ? bayer2[y & 1][x & 1] * 64 + 32
                : bayer4[y & 3][x & 3] * 16 + 8;

            if (lum > threshold) {
                buffer[pageOffset + x] |= bit;
            }
        }
    }

    const uint32_t renderUs = micros() - renderStart;

    const uint32_t transferStart = micros();
    oled.display();
    const uint32_t transferUs = micros() - transferStart;

    renderTotalUs += renderUs;
    transferTotalUs += transferUs;
    measuredFrames++;

    if (measuredFrames >= 150) {
        Serial.printf(
            "[OLED PERF] render=%lu us, transfer=%lu us\n",
            (unsigned long)(renderTotalUs / measuredFrames),
            (unsigned long)(transferTotalUs / measuredFrames)
        );

        renderTotalUs = 0;
        transferTotalUs = 0;
        measuredFrames = 0;
    }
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
