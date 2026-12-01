#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "./NavGraph/NavGraph.hpp"
#include "./Ui/Home/Home.hpp"
#include "./Ui/Settings/Settings.hpp"
#include "./Ui/Memory/Memory.hpp"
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
constexpr int CENTER_BTN = 2;

uint32_t lastTickMs = 0;

const unsigned long DEBOUNCE_MS = 100;

int selectBtnState = HIGH;
int selectBtnLastReading = HIGH;
unsigned long lastSelectBtnDebounce = 0;

int backBtnState = HIGH;
int backBtnLastReading = HIGH;
unsigned long lastBackBtnDebounce = 0;

int centerBtnState = HIGH;
int centerBtnLastReading = HIGH;
unsigned long lastCenterBtnDebounce = 0;

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

NavGraph navGraph;
Home *homeScreen = nullptr;
Settings *settingsScreen = nullptr;
Memory *memoryScreen = nullptr;

void pageRefresh()
{
  if (navGraph.currentRoute == Route::Home)
  {
    delete settingsScreen;
    settingsScreen = nullptr;

    delete memoryScreen;
    memoryScreen = nullptr;

    delete homeScreen;
    homeScreen = new Home(display);
  }
  else if (navGraph.currentRoute == Route::Settings)
  {
    delete homeScreen;
    homeScreen = nullptr;

    delete memoryScreen;
    memoryScreen = nullptr;

    delete settingsScreen;
    settingsScreen = new Settings(display);
  }
  else if (navGraph.currentRoute == Route::Memory)
  {
    delete homeScreen;
    homeScreen = nullptr;

    delete settingsScreen;
    settingsScreen = nullptr;

    delete memoryScreen;
    memoryScreen = new Memory(display);
  }

  display.display();
}

void setup()
{
  Serial.begin(115200);
  pinMode(SELECT_BTN, INPUT_PULLUP);
  pinMode(BACK_BTN, INPUT_PULLUP);
  pinMode(CENTER_BTN, INPUT_PULLUP);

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

  // --- SELECT button ---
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
      if (selectBtnState == LOW)
      {
        if (navGraph.currentRoute == Route::Home)
        {
          navGraph.navigateTo(display, Route::Settings);
          pageRefresh();
        }
        else if (navGraph.currentRoute == Route::Settings && settingsScreen != nullptr)
        {
          settingsScreen->moveDown();
        }
        else if (navGraph.currentRoute == Route::Memory && memoryScreen != nullptr)
        {
          memoryScreen->scrollDown();
        }
      }
    }
  }

  // --- CENTER button (pin 2) ---
  int centerBtnReading = digitalRead(CENTER_BTN);
  if (centerBtnReading != centerBtnLastReading)
  {
    lastCenterBtnDebounce = now;
  }
  centerBtnLastReading = centerBtnReading;

  if ((now - lastCenterBtnDebounce) > DEBOUNCE_MS)
  {
    if (centerBtnReading != centerBtnState)
    {
      centerBtnState = centerBtnReading;
      if (centerBtnState == LOW)
      {
        if (navGraph.currentRoute == Route::Settings && settingsScreen != nullptr)
        {
          int8_t sel = settingsScreen->getSelectedOption();
          if (sel == 3) // Memory option selected
          {
            navGraph.navigateTo(display, Route::Memory);
            pageRefresh();
          }
          else
          {
            settingsScreen->toggleCurrentOption();
          }
        }
        else if (navGraph.currentRoute == Route::Memory && memoryScreen != nullptr)
        {
          memoryScreen->scrollDown();
        }
      }
    }
  }

  // --- BACK button (hierarchical back: Memory -> Settings -> Home) ---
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
      if (backBtnState == LOW)
      {
        if (navGraph.currentRoute == Route::Memory)
        {
          navGraph.navigateTo(display, Route::Settings);
          pageRefresh();
        }
        else if (navGraph.currentRoute == Route::Settings)
        {
          navGraph.navigateTo(display, Route::Home);
          pageRefresh();
        }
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
  else if (navGraph.currentRoute == Route::Memory && memoryScreen != nullptr)
  {
    memoryScreen->loop();
  }
}