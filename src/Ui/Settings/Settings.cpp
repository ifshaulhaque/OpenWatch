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
    char timeBuf[16];

    bool is24 = TimeUtils::getInstance().is24Hour;

    if (is24) {
        snprintf(
            timeBuf,
            sizeof(timeBuf),
            "%02d:%02d:%02d",
            timeinfo.tm_hour,
            timeinfo.tm_min,
            timeinfo.tm_sec
        );
    } else {
        const char* period = (timeinfo.tm_hour >= 12) ? "PM" : "AM";
        int hour12 = (timeinfo.tm_hour == 0 || timeinfo.tm_hour == 12) ? 12 : timeinfo.tm_hour % 12;
        snprintf(
            timeBuf,
            sizeof(timeBuf),
            "%02d:%02d:%02d %s",
            hour12,
            timeinfo.tm_min,
            timeinfo.tm_sec,
            period
        );
    }

    time.setText(timeBuf)
      .draw(display);

    display.display();
};

Settings::Settings(Adafruit_GFX& display) : display(display) {
    display.clearDisplay();

    time.setBounds(4, 4, -1, -1);
    renderTimeDate(TimeUtils::getInstance().timeInfo);

    batteryBar.setBounds(108,4)
      .setPercentage(75)
      .draw(display);

    drawRoundedTopBorder(display, 8, 16, 112, 48, 4, 2, SSD1306_WHITE, SSD1306_BLACK);

    renderOptions();
}

void Settings::renderOptions() {
    display.fillRect(10, 18, 108, 45, SSD1306_BLACK);

    int8_t activeSlot = currentSelection - topVisibleIndex;
    int16_t boxY = 21 + (activeSlot * 18);
    display.drawRoundRect(12, boxY, 98, 16, 3, SSD1306_WHITE);

    for (int8_t i = 0; i < 2; i++) {
        int8_t optionIdx = topVisibleIndex + i;
        if (optionIdx >= settingOptions) break;

        int16_t slotBoxY = 21 + (i * 18);
        int16_t itemY = slotBoxY + 4;

        switch (optionIdx) {
            case 0:
                bluetooth.setBounds(18, itemY, -1, -1).setText("Bluetooth").draw(display);
                bluetoothSwitch.setBounds(86, itemY).setState(false).draw(display);
                break;
            case 1:
                wifi.setBounds(18, itemY, -1, -1).setText("Wifi").draw(display);
                wifiSwitch.setBounds(86, itemY).setState(true).draw(display);
                break;
            case 2:
                twentyFourHour.setBounds(18, itemY, -1, -1).setText("24 hour").draw(display);
                twentyFourHourSwitch.setBounds(86, itemY).setState(TimeUtils::getInstance().is24Hour).draw(display);
                break;
            case 3:
                memory.setBounds(18, itemY, -1, -1).setText("Memory").draw(display);
                break;
            case 4:
                about.setBounds(18, itemY, -1, -1).setText("About").draw(display);
                break;
        }
    }

    display.drawFastVLine(114, 21, 34, SSD1306_WHITE);
    int16_t maxThumbTravel = 34 - 12;
    int16_t thumbY = 21 + (topVisibleIndex * maxThumbTravel / (settingOptions - 2));
    display.fillRect(113, thumbY, 3, 12, SSD1306_WHITE);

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
    currentSelection = (currentSelection + 1) % settingOptions;

    if (currentSelection == 0) {
        topVisibleIndex = 0;
    } else if (currentSelection >= topVisibleIndex + 2) {
        topVisibleIndex = currentSelection - 1;
    } else if (currentSelection < topVisibleIndex) {
        topVisibleIndex = currentSelection;
    }

    renderOptions();
}

void Settings::toggleCurrentOption() {
    if (currentSelection == 2) {
        TimeUtils::getInstance().is24Hour = !TimeUtils::getInstance().is24Hour;
        renderTimeDate(TimeUtils::getInstance().timeInfo);
        renderOptions();
    }
}