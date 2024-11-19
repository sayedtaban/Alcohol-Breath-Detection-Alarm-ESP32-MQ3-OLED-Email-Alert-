#include "mq3_sensor.h"

using namespace sensing;

bool MQ3Sensor::s_useAnalog = true;

void MQ3Sensor::begin(bool useAnalog) {
	s_useAnalog = useAnalog;
	if (s_useAnalog) {
		pinMode(PIN_MQ3, INPUT);
	} else {
		pinMode(PIN_MQ3, INPUT_PULLUP);
	}
}

int MQ3Sensor::readRaw() {
	if (s_useAnalog) {
		return analogRead(PIN_MQ3);
	} else {
		return digitalRead(PIN_MQ3);
	}
}

bool MQ3Sensor::isAlcoholDetected() {
	if (s_useAnalog) {
		int value = analogRead(PIN_MQ3);
		return value > MQ3_ANALOG_THRESHOLD;
	} else {
		return digitalRead(PIN_MQ3) == HIGH;
	}
}



