#include "Settings.hpp"
#include <Adafruit_SSD1306.h>

// Draws a 3-sided (top, left, right) border with rounded top corners
// (x, y) = top-left of bounding box, w = width, h = total height, r = corner radius, t = border thickness
void drawRoundedTopBorder(Adafruit_GFX &gfx, int16_t x, int16_t y, int16_t w, int16_t h,
                          int16_t r, int16_t t, uint16_t fgColor, uint16_t bgColor) {
    // Draw outer and inner rounded rectangles for clean thickness
    for (int16_t i = 0; i < t; i++) {
        int16_t rad = (r > i) ? (r - i) : 0;
        gfx.drawRoundRect(x + i, y + i, w - 2 * i, h - 2 * i, rad, fgColor);
    }

    // Remove the bottom line (and bottom corners) so only top, left, and right remain
    gfx.fillRect(x, y + h - t, w, t, bgColor);
}

Settings::Settings(Adafruit_GFX& display) : display(display) {
    display.clearDisplay();

    time.setBounds(4, 4, -1, -1)
        .setText("18:58:34 PM")
        .draw(display);

    drawRoundedTopBorder(display, 4, 12, 120, 52, 4, 2, SSD1306_WHITE, SSD1306_BLACK);

    bluetooth.setBounds(8, 16, -1, -1)
        .setText("Bluetooth")
        .draw(display);

    bluetooth.setBounds(8, 26, -1, -1)
        .setText("Wifi")
        .draw(display);
}

void Settings::loop() {
    
}