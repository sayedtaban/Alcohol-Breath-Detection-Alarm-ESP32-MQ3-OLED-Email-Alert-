#pragma once

#include <Arduino.h>
#include "config.h"

namespace alert {
class Buzzer {
public:
    static void begin();
    static void beep(uint16_t freq = 2000, uint16_t durationMs = 200);
};
}



