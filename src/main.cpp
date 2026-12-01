#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "./NavGraph/NavGraph.hpp"
#include "./Ui/Home/Home.hpp"
#include "./Ui/Settings/Settings.hpp"
#include "./Utils/TimeUtils.hpp"

constexpr int SCREEN_WIDTH = 128;
constexpr int SCREEN_HEIGHT = 64;
constexpr int OLED_RESET = -1;
constexpr uint8_t OLED_ADDR = 0x3C;

// Adjust I2C pins to match your ESP32-C3 wiring
constexpr int I2C_SDA = 4;
constexpr int I2C_SCL = 5;

constexpr int SELECT_BTN = 1;
constexpr int BACK_BTN = 0;

uint32_t lastTickMs = 0;

const unsigned long DEBOUNCE_MS = 100;

int selectBtnState = HIGH;
int selectBtnLastReading = HIGH;
unsigned long lastSelectBtnDebounce = 0;

int backBtnState = HIGH;
int backBtnLastReading = HIGH;
unsigned long lastBackBtnDebounce = 0;

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

NavGraph navGraph;
Home *homeScreen = nullptr;
Settings *settingsScreen = nullptr;

void pageRefresh()
{
  if (navGraph.currentRoute == Route::Home)
  {
    delete settingsScreen;
    settingsScreen = nullptr;

    delete homeScreen;
    homeScreen = new Home(display);
  }
  else if (navGraph.currentRoute == Route::Settings)
  {
    delete homeScreen;
    homeScreen = nullptr;

    delete settingsScreen;
    settingsScreen = new Settings(display);
  }

  display.display();
}

void setup()
{
  Serial.begin(115200);
  pinMode(SELECT_BTN, INPUT_PULLUP);
  pinMode(BACK_BTN, INPUT_PULLUP);

  TimeUtils::getInstance().init();

  Wire.begin(I2C_SDA, I2C_SCL);
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR))
  {
    Serial.println("SSD1306 allocation failed");
    for (;;)
    {
    }
  }

  display.ssd1306_command(SSD1306_SETCONTRAST);
  display.ssd1306_command(30);

  display.display();

  pageRefresh();
}

void loop()
{
  uint32_t now = millis();
  if (now - lastTickMs >= 1000)
  {
    lastTickMs = now;
    TimeUtils::getInstance().update();
  }

  // --- SELECT button (go to Settings) ---
  int selectBtnReading = digitalRead(SELECT_BTN);
  if (selectBtnReading != selectBtnLastReading)
  {
    lastSelectBtnDebounce = now;
  }
  selectBtnLastReading = selectBtnReading;

  if ((now - lastSelectBtnDebounce) > DEBOUNCE_MS)
  {
    if (selectBtnReading != selectBtnState)
    {
      selectBtnState = selectBtnReading;
      if (selectBtnState == LOW && navGraph.currentRoute != Route::Settings)
      {
        navGraph.navigateTo(display, Route::Settings);
        pageRefresh();
      } else if (selectBtnState == LOW && navGraph.currentRoute == Route::Settings) {
        if (settingsScreen != nullptr) {
          settingsScreen->moveDown();
        }
      }
    }
  }

  // --- BACK button (go to Home) ---
  int backBtnReading = digitalRead(BACK_BTN);
  if (backBtnReading != backBtnLastReading)
  {
    lastBackBtnDebounce = now;
  }
  backBtnLastReading = backBtnReading;

  if ((now - lastBackBtnDebounce) > DEBOUNCE_MS)
  {
    if (backBtnReading != backBtnState)
    {
      backBtnState = backBtnReading;
      if (backBtnState == LOW && navGraph.currentRoute != Route::Home)
      {
        navGraph.navigateTo(display, Route::Home);
        pageRefresh();
      }
    }
  }

  // --- Active screen loop ---
  if (navGraph.currentRoute == Route::Home && homeScreen != nullptr)
  {
    homeScreen->loop();
  }
  else if (navGraph.currentRoute == Route::Settings && settingsScreen != nullptr)
  {
    settingsScreen->loop();
  }
}