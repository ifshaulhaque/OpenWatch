#pragma once

#include<Adafruit_GFX.h>

class CustomSwitch {
    public:
        bool state = false;
        
        CustomSwitch& setBounds(int16_t x, int16_t y);
        CustomSwitch& setState(bool state);
        CustomSwitch& setScale(int8_t scale);

        void draw(Adafruit_GFX& gfx);

    private:
     int16_t _x;
     int16_t _y;
     int16_t _w = 16;
     int16_t _h = 8;
     int8_t _scale = 1;
};