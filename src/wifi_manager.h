#pragma once

#include <WiFi.h>
#include "config.h"

namespace net {
class WiFiManager {
public:
    static void begin();
    static bool ensureConnected(uint32_t timeoutMs);
    static bool isConnected();
};
}




