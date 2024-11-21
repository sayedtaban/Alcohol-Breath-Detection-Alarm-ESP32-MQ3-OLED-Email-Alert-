#include "wifi_manager.h"

using namespace net;

void WiFiManager::begin() {
	WiFi.mode(WIFI_STA);
	WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
}

bool WiFiManager::ensureConnected(uint32_t timeoutMs) {
	if (WiFi.status() == WL_CONNECTED) return true;
	unsigned long start = millis();
	while (WiFi.status() != WL_CONNECTED && (millis() - start) < timeoutMs) {
		delay(250);
	}
	return WiFi.status() == WL_CONNECTED;
}

bool WiFiManager::isConnected() {
	return WiFi.status() == WL_CONNECTED;
}



