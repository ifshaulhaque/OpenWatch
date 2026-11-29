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

        Home(Adafruit_GFX& gfx);

        void loop();

    private:
        Adafruit_GFX& display;
        uint32_t lastTickMs = 0;
        void renderTimeDate(const tm& timeinfo);
};