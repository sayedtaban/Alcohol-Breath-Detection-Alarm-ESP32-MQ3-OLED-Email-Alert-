#include <Arduino.h>
#include "config.h"
#include "wifi_manager.h"
#include "display.h"
#include "mq3_sensor.h"
#include "email_client.h"
#include "buzzer.h"

enum class AppState { Boot, Standby, Detected, SendingMail, Sent, Cooldown };

static AppState g_state = AppState::Boot;
static unsigned long g_lastSample = 0;
static unsigned long g_lastAlertAt = 0;

void setup() {
	Serial.begin(115200);
	net::WiFiManager::begin();
	ui::Display::begin();
	ui::Display::showBootAnimation();
	sensing::MQ3Sensor::begin(true); // true = analog mode on PIN_MQ3
	mail::EmailClient::begin();
	alert::Buzzer::begin();
	g_state = AppState::Standby;
	ui::Display::showStandby();
}

void loop() {
	unsigned long now = millis();
	if (g_state == AppState::Standby) {
		if (now - g_lastSample >= SENSOR_SAMPLE_INTERVAL_MS) {
			g_lastSample = now;
			if (sensing::MQ3Sensor::isAlcoholDetected()) {
				g_state = AppState::Detected;
				ui::Display::showDetected();
			}
		}
	}
	else if (g_state == AppState::Detected) {
		g_state = AppState::SendingMail;
		ui::Display::showSendingMail();
		String subject = F("Alcohol Detected Alert");
		String body = F("ESP32 MQ3 detected alcohol presence. Please check immediately.");
		bool sent = mail::EmailClient::sendAlert(subject, body);
		if (sent) {
			ui::Display::showMailSent();
			alert::Buzzer::beep(2500, 250);
			g_state = AppState::Cooldown;
			g_lastAlertAt = now;
		} else {
			// If failed, retry after cooldown window
			g_state = AppState::Cooldown;
			g_lastAlertAt = now;
		}
	}
	else if (g_state == AppState::Cooldown) {
		if (now - g_lastAlertAt >= ALERT_COOLDOWN_MS) {
			g_state = AppState::Standby;
			ui::Display::showStandby();
		}
	}
}




