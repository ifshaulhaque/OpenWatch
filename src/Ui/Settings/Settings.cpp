#include "Settings.hpp"
#include <Adafruit_SSD1306.h>
#include "../../Utils/TimeUtils.hpp"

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

void Settings::renderTimeDate(const tm& timeinfo) {
    char timeBuf[13];

    const char* period = (timeinfo.tm_hour >= 12) ? "PM" : "AM";
    snprintf(
        timeBuf, 
        sizeof(timeBuf),
        "%02d:%02d:%02d %s", 
        timeinfo.tm_hour, 
        timeinfo.tm_min,
        timeinfo.tm_sec,
        period
    );

    time.setText(timeBuf)
      .draw(display);

    display.display();
};

Settings::Settings(Adafruit_GFX& display) : display(display) {
    display.clearDisplay();

    time.setBounds(4, 4, -1, -1)
        .setText("18:58:34 PM")
        .draw(display);

    batteryBar.setBounds(108,4)
      .setPercentage(75)
      .draw(display);

    drawRoundedTopBorder(display, 8, 16, 112, 52, 4, 2, SSD1306_WHITE, SSD1306_BLACK);

    bluetooth.setBounds(18, 25, -1, -1)
        .setText("Bluetooth")
        .draw(display);

    bluetoothSwitch.setBounds(94, 25)
        .setState(false)
        .draw(display);

    wifi.setBounds(18, 41, -1, -1)
        .setText("Wifi")
        .draw(display);

    wifiSwitch.setBounds(94, 41)
        .setState(true)
        .draw(display);

    memory.setBounds(18, 57, -1, -1)
        .setText("Memory")
        .draw(display);

    int16_t boxY = (16 * currentSelection) + 21;
    display.drawRoundRect(14, boxY, 100, 16, 4, SSD1306_WHITE);
    display.display();
}

void Settings::loop() {
    uint32_t now = millis();
    if (now - lastTickMs >= 1000) {
        lastTickMs = now;
        renderTimeDate(TimeUtils::getInstance().timeInfo);
    }
}

void Settings::moveDown() {
    int16_t oldY = (16 * currentSelection) + 21;
    display.drawRoundRect(14, oldY, 100, 16, 4, SSD1306_BLACK);

    currentSelection = (currentSelection + 1) % settingOptions;

    int16_t newY = (16 * currentSelection) + 21;
    display.drawRoundRect(14, newY, 100, 16, 4, SSD1306_WHITE);
    display.display();
}