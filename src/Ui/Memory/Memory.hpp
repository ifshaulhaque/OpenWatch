#pragma once

#include <Adafruit_GFX.h>
#include "CustomBatteryBar.hpp"
#include "CustomTextView.hpp"

class Memory {
    public:
        CustomBatteryBar batteryBar;
        CustomTextView time;
        CustomTextView lines[4];

        Memory(Adafruit_GFX& display);
        void loop();
        void scrollDown();
        void renderMemoryData();

    private:
        Adafruit_GFX& display;
        uint32_t lastTickMs = 0;
        int8_t scrollOffset = 0;
        void renderTimeDate(const tm& timeInfo);
};