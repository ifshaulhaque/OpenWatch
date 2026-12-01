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
        CustomTextView twentyFourHour;
        CustomSwitch twentyFourHourSwitch;
        CustomTextView memory;
        CustomTextView about;

        void moveDown();
        void toggleCurrentOption();
        int8_t getSelectedOption() const { return currentSelection; }
        Settings(Adafruit_GFX& display);
        void loop();
        void renderOptions();

    private:
        Adafruit_GFX& display;
        uint32_t lastTickMs = 0;
        void renderTimeDate(const tm& timeInfo);
        int8_t currentSelection = 0;
        int8_t topVisibleIndex = 0;
        int8_t settingOptions = 5;
};