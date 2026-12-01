#pragma once

#include<Adafruit_GFX.h>
#include "CustomTextView.hpp"
#include "CustomBatterybar.hpp"
#include "CustomSwitch.hpp"

class Settings {
    public:
        CustomBatteryBar batteryBar;
        CustomTextView time;
        CustomTextView wifi;
        CustomSwitch wifiSwitch;
        CustomTextView bluetooth;
        CustomSwitch bluetoothSwitch;
        CustomTextView memory;

        void moveDown();
        Settings(Adafruit_GFX& display);
        void loop();

    private:
        Adafruit_GFX& display;
        uint32_t lastTickMs = 0;
        void renderTimeDate(const tm& timeInfo);
        int8_t currentSelection = 0;
        int8_t settingOptions = 3;
};