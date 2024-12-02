#pragma once

#include <Arduino.h>
#include "config.h"

namespace sensing {
class MQ3Sensor {
public:
    static void begin(bool useAnalog = true);
    static bool isAlcoholDetected();
    static int readRaw();
private:
    static bool s_useAnalog;
};
}




