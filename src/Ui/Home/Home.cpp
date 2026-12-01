#include "Home.hpp"
#include <tt_lakes_neue_trial_black18.h>
#include <tt_lakes_neue_trial_black12.h>
#include "../../Utils/TimeUtils.hpp"

void Home::renderTimeDate(const tm& timeinfo) {
    char hmBuf[8];
    char secBuf[4];
    char dateBuf[12];

    bool is24 = TimeUtils::getInstance().is24Hour;

    if (is24) {
        snprintf(hmBuf, sizeof(hmBuf), "%02d:%02d ", timeinfo.tm_hour, timeinfo.tm_min);
        am_pm.setText("")
          .draw(display);
    } else {
        int hour12 = (timeinfo.tm_hour == 0 || timeinfo.tm_hour == 12) ? 12 : timeinfo.tm_hour % 12;
        snprintf(hmBuf, sizeof(hmBuf), "%02d:%02d ", hour12, timeinfo.tm_min);
        const char* period = (timeinfo.tm_hour >= 12) ? "PM" : "AM";
        am_pm.setText(period)
          .draw(display);
    }

    snprintf(secBuf, sizeof(secBuf), "%02d", timeinfo.tm_sec);
    snprintf(dateBuf, sizeof(dateBuf), "%02d-%02d-%04d",
             timeinfo.tm_mday,
             timeinfo.tm_mon + 1,
             timeinfo.tm_year + 1900);

    mTime.setText(hmBuf)
      .draw(display);

    seconds.setText(secBuf)
      .draw(display);

    date.setText(dateBuf)
      .draw(display);

    display.display();
};

Home::Home(Adafruit_GFX& gfx) : display(gfx) {
    display.clearDisplay();

    am_pm.setBounds(4, 4, -1, -1)
      .setText("PM")
      .draw(display);

    batteryBar.setBounds(108,4)
      .setPercentage(75)
      .draw(display);

    mTime.setBounds(-1, -1, 90, 56)
      .setFontFamily(&tt_lakes_neue_trial_black12pt7b)
      .setText("19:48 ")
      .draw(display);

    seconds.setBounds(95, 30, -1, -1)
      .setFontFamily(&tt_lakes_neue_trial_black8pt7b)
      .setText("58")
      .draw(display);

    countryCode.setBounds(4, 56, -1, -1)
      .setText("IND")
      .draw(display);
    
    date.setBounds(-1 , -1, 124, 63)
      .setText("26-11-2026")
      .draw(display);
}

void Home::loop() {
    uint32_t now = millis();
    if (now - lastTickMs >= 1000) {
        lastTickMs = now;
        renderTimeDate(TimeUtils::getInstance().timeInfo);
    }
}