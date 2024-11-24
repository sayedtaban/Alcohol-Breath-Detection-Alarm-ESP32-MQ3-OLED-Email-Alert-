#include "buzzer.h"

using namespace alert;

void Buzzer::begin() {
	pinMode(PIN_BUZZER, OUTPUT);
	digitalWrite(PIN_BUZZER, LOW);
}

void Buzzer::beep(uint16_t freq, uint16_t durationMs) {
	tone(PIN_BUZZER, freq, durationMs);
	delay(durationMs + 20);
	noTone(PIN_BUZZER);
}




