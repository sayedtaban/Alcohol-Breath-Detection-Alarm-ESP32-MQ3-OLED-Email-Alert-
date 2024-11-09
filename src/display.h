#pragma once

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "config.h"

namespace ui {
class Display {
public:
    static void begin();
    static void showBootAnimation();
    static void showStandby();
    static void showDetected();
    static void showSendingMail();
    static void showMailSent();
private:
    static Adafruit_SSD1306& screen();
};
}



