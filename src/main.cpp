#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "./NavGraph/NavGraph.hpp"
#include "./Ui/Home/Home.hpp"

constexpr int SCREEN_WIDTH = 128;
constexpr int SCREEN_HEIGHT = 64;
constexpr int OLED_RESET = -1;
constexpr uint8_t OLED_ADDR = 0x3C;

// Adjust I2C pins to match your ESP32-C3 wiring
constexpr int I2C_SDA = 4;
constexpr int I2C_SCL = 5;

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

NavGraph navGraph;
Home* homeScreen = nullptr;

void setup() {
    Serial.begin(115200);

    Wire.begin(I2C_SDA, I2C_SCL);
    if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
        Serial.println("SSD1306 allocation failed");
        for (;;) {}
    }

    display.ssd1306_command(SSD1306_SETCONTRAST);
    display.ssd1306_command(30);

    if (homeScreen == nullptr && navGraph.currentRoute == Route::Home) {
        homeScreen = new Home(display);
    } else if (navGraph.currentRoute == Route::Settings) {

    }

    display.display();
}

void loop() {
    if (homeScreen != nullptr && navGraph.currentRoute == Route::Home) {
         homeScreen->loop();
    } else if (navGraph.currentRoute == Route::Settings) {

    }
}