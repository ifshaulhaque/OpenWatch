#pragma once

#include <time.h>
#include <sys/time.h>
#include <stdlib.h>

class TimeUtils {
public:
    tm timeInfo{};
    bool is24Hour = false;

    static TimeUtils& getInstance() {
        static TimeUtils instance;
        return instance;
    }

    TimeUtils(const TimeUtils&) = delete;
    TimeUtils& operator=(const TimeUtils&) = delete;

    void init() {
        setenv("TZ", "IST-5:30", 1);
        tzset();

        tm t = {};
        t.tm_year = 1999 - 1900; // Years since 1900
        t.tm_mon  = 11;          // 0 = Jan, 11 = Dec
        t.tm_mday = 25;
        t.tm_hour = 22;
        t.tm_min  = 54;
        t.tm_sec  = 44;
        t.tm_isdst = -1;

        time_t epoch = mktime(&t);
        
        if (epoch != (time_t)-1) {
            timeval tv = { .tv_sec = epoch, .tv_usec = 0 };
            settimeofday(&tv, nullptr);
        }

        update();
    }

    void update() {
        time_t now;
        time(&now);
        localtime_r(&now, &timeInfo);
    }

    void loop(const tm& newTm) {
        timeInfo = newTm;
    }

private:
    TimeUtils() = default;
};