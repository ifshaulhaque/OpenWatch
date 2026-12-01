#include "Memory.hpp"
#include <Adafruit_SSD1306.h>
#include <Esp.h>
#include <esp_partition.h>
#include "../../Utils/TimeUtils.hpp"

extern void drawRoundedTopBorder(Adafruit_GFX &gfx, int16_t x, int16_t y, int16_t w, int16_t h,
                                  int16_t r, int16_t t, uint16_t fgColor, uint16_t bgColor);

void Memory::renderTimeDate(const tm& timeinfo) {
    char timeBuf[16];

    bool is24 = TimeUtils::getInstance().is24Hour;

    if (is24) {
        snprintf(
            timeBuf,
            sizeof(timeBuf),
            "%02d:%02d:%02d",
            timeinfo.tm_hour,
            timeinfo.tm_min,
            timeinfo.tm_sec
        );
    } else {
        const char* period = (timeinfo.tm_hour >= 12) ? "PM" : "AM";
        int hour12 = (timeinfo.tm_hour == 0 || timeinfo.tm_hour == 12) ? 12 : timeinfo.tm_hour % 12;
        snprintf(
            timeBuf,
            sizeof(timeBuf),
            "%02d:%02d:%02d %s",
            hour12,
            timeinfo.tm_min,
            timeinfo.tm_sec,
            period
        );
    }

    time.setText(timeBuf)
      .draw(display);

    display.display();
}

void Memory::renderMemoryData() {
    uint32_t flashSizeKB = ESP.getFlashChipSize() / 1024;

    uint32_t freeHeapKB = ESP.getFreeHeap() / 1024;
    uint32_t totalHeapKB = ESP.getHeapSize() / 1024;
    uint32_t minHeapKB = ESP.getMinFreeHeap() / 1024;

    const esp_partition_t* partApp0 = esp_partition_find_first(ESP_PARTITION_TYPE_APP, ESP_PARTITION_SUBTYPE_APP_OTA_0, NULL);
    if (!partApp0) {
        partApp0 = esp_partition_find_first(ESP_PARTITION_TYPE_APP, ESP_PARTITION_SUBTYPE_APP_FACTORY, NULL);
    }
    uint32_t app0TotalKB = partApp0 ? (partApp0->size / 1024) : 0;
    uint32_t app0UsedKB = partApp0 ? (ESP.getSketchSize() / 1024) : 0;

    const esp_partition_t* partApp1 = esp_partition_find_first(ESP_PARTITION_TYPE_APP, ESP_PARTITION_SUBTYPE_APP_OTA_1, NULL);
    uint32_t app1TotalKB = partApp1 ? (partApp1->size / 1024) : 0;
    uint32_t app1UsedKB = 0;

    const esp_partition_t* partSpiffs = esp_partition_find_first(ESP_PARTITION_TYPE_DATA, ESP_PARTITION_SUBTYPE_DATA_SPIFFS, NULL);
    if (!partSpiffs) {
        partSpiffs = esp_partition_find_first(ESP_PARTITION_TYPE_DATA, ESP_PARTITION_SUBTYPE_DATA_FAT, NULL);
    }
    uint32_t spiffsTotalKB = partSpiffs ? (partSpiffs->size / 1024) : 0;
    uint32_t spiffsUsedKB = 0;

    char buffer[14][22];
    snprintf(buffer[0],  sizeof(buffer[0]),  "Flash: %u KB", (unsigned int)flashSizeKB);
    snprintf(buffer[1],  sizeof(buffer[1]),  "[ HEAP ]");
    snprintf(buffer[2],  sizeof(buffer[2]),  "  Free : %u KB", (unsigned int)freeHeapKB);
    snprintf(buffer[3],  sizeof(buffer[3]),  "  Total: %u KB", (unsigned int)totalHeapKB);
    snprintf(buffer[4],  sizeof(buffer[4]),  "  Min  : %u KB", (unsigned int)minHeapKB);
    snprintf(buffer[5],  sizeof(buffer[5]),  "[ APP 0 ]");
    snprintf(buffer[6],  sizeof(buffer[6]),  "  Total: %u KB", (unsigned int)app0TotalKB);
    snprintf(buffer[7],  sizeof(buffer[7]),  "  Used : %u KB", (unsigned int)app0UsedKB);
    snprintf(buffer[8],  sizeof(buffer[8]),  "[ APP 1 ]");
    snprintf(buffer[9],  sizeof(buffer[9]),  "  Total: %u KB", (unsigned int)app1TotalKB);
    snprintf(buffer[10], sizeof(buffer[10]), "  Used : %u KB", (unsigned int)app1UsedKB);
    snprintf(buffer[11], sizeof(buffer[11]), "[ SPIFFS ]");
    snprintf(buffer[12], sizeof(buffer[12]), "  Total: %u KB", (unsigned int)spiffsTotalKB);
    snprintf(buffer[13], sizeof(buffer[13]), "  Used : %u KB", (unsigned int)spiffsUsedKB);

    constexpr int totalLines = 14;

    display.fillRect(10, 18, 108, 45, SSD1306_BLACK);

    for (int8_t i = 0; i < 4; i++) {
        int8_t lineIdx = scrollOffset + i;
        if (lineIdx >= totalLines) break;

        int16_t lineY = 21 + (i * 10);
        lines[i].setBounds(14, lineY, -1, -1)
                .setText(buffer[lineIdx])
                .draw(display);
    }

    display.drawFastVLine(114, 21, 38, SSD1306_WHITE);
    int16_t maxOffset = totalLines - 4;
    int16_t maxThumbTravel = 38 - 10;
    int16_t thumbY = 21 + (scrollOffset * maxThumbTravel / maxOffset);
    display.fillRect(113, thumbY, 3, 10, SSD1306_WHITE);

    display.display();
}

Memory::Memory(Adafruit_GFX& display) : display(display) {
    display.clearDisplay();

    time.setBounds(4, 4, -1, -1);
    renderTimeDate(TimeUtils::getInstance().timeInfo);

    batteryBar.setBounds(108, 4)
      .setPercentage(75)
      .draw(display);

    drawRoundedTopBorder(display, 8, 16, 112, 48, 4, 2, SSD1306_WHITE, SSD1306_BLACK);

    renderMemoryData();
}

void Memory::loop() {
    uint32_t now = millis();
    if (now - lastTickMs >= 1000) {
        lastTickMs = now;
        renderTimeDate(TimeUtils::getInstance().timeInfo);
        renderMemoryData();
    }
}

void Memory::scrollDown() {
    constexpr int totalLines = 14;
    int8_t maxOffset = totalLines - 4;
    scrollOffset = scrollOffset + 1;
    if (scrollOffset > maxOffset) {
        scrollOffset = 0;
    }
    renderMemoryData();
}