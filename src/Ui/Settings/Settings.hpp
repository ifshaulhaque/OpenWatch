#pragma once

#include<Adafruit_GFX.h>
#include "CustomTextView.hpp"
#include "CustomBatterybar.hpp"

class Settings {
    public:
        CustomBatteryBar batteryBar;
        CustomTextView time;
        CustomTextView wifi;
        CustomTextView bluetooth;

        Settings(Adafruit_GFX& display);
        void loop();

    private:
        Adafruit_GFX& display;
};