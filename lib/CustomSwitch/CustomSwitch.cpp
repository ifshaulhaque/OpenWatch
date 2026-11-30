#include "CustomSwitch.hpp"
#include<Adafruit_SSD1306.h>

CustomSwitch& CustomSwitch::setBounds(int16_t x, int16_t y) {
    _x = x;
    _y = y;
    return *this;
}

CustomSwitch& CustomSwitch::setState(bool state) {
    CustomSwitch::state = state;
    return *this;
}

CustomSwitch& CustomSwitch::setScale(int8_t scale) {
    _scale = scale;
    return *this;
}

void CustomSwitch::draw(Adafruit_GFX& gfx) {
    int16_t width = _w * _scale;
    int16_t height = _h * _scale;

    if (state == false) {
        gfx.drawRoundRect(_x, _y, width, height, height, SSD1306_WHITE);
        gfx.drawRoundRect(_x+1, _y+1, height-2, height-2, height-2, SSD1306_BLACK);
        gfx.fillRoundRect(_x+2, _y+2, height-4, height-4, height-4, SSD1306_WHITE);
    } else {
         gfx.fillRoundRect(_x, _y, width, height, height, SSD1306_WHITE);
         gfx.drawRoundRect(_x+(width/2), _y+1, height-2, height-2, height-2, SSD1306_BLACK);
    }
}