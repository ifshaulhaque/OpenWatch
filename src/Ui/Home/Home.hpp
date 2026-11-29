#pragma once

#include<Adafruit_GFX.h>
#include "CustomBatteryBar.hpp"
#include "CustomTextView.hpp"

class Home {
    public:
        CustomBatteryBar batteryBar;
        CustomTextView mTime;
        CustomTextView seconds;
        CustomTextView am_pm;
        CustomTextView countryCode;
        CustomTextView date;

        uint32_t lastTickMs = 0;

        Home(Adafruit_GFX& gfx);

        void loop();

    private:
        Adafruit_GFX& display;
        void renderTimeDate(const tm& timeinfo);
        void seedInitialTime(int year, int month, int day, int hour, int min, int sec);
};