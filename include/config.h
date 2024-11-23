#pragma once

// Wi-Fi credentials are stored in secrets.h which should NOT be committed
// Create include/secrets.h with your SSID and APP PASSWORD
#include "secrets.h"

// GPIO pin mapping (adjust as per your wiring)
// MQ3 sensor: digital output pin
#ifndef PIN_MQ3
#define PIN_MQ3 34 // ADC pin if using analog out; change to a digital pin if DOUT
#endif

// Buzzer pin
#ifndef PIN_BUZZER
#define PIN_BUZZER 25
#endif

// OLED display pins (I2C)
#ifndef I2C_SDA
#define I2C_SDA 21
#endif

#ifndef I2C_SCL
#define I2C_SCL 22
#endif

// OLED display config
#ifndef OLED_SCREEN_WIDTH
#define OLED_SCREEN_WIDTH 128
#endif

#ifndef OLED_SCREEN_HEIGHT
#define OLED_SCREEN_HEIGHT 64
#endif

// Email settings
#ifndef SMTP_HOST
#define SMTP_HOST "smtp.gmail.com"
#endif

#ifndef SMTP_PORT
#define SMTP_PORT 465 // SSL
#endif

#ifndef AUTHOR_EMAIL
#define AUTHOR_EMAIL "your_email@gmail.com"
#endif

#ifndef AUTHOR_NAME
#define AUTHOR_NAME "ESP32 Alcohol Detector"
#endif

#ifndef RECIPIENT_EMAIL
#define RECIPIENT_EMAIL "recipient@example.com"
#endif

#ifndef RECIPIENT_NAME
#define RECIPIENT_NAME "Alert Recipient"
#endif

// Detection threshold tuning if using analog read
#ifndef MQ3_ANALOG_THRESHOLD
#define MQ3_ANALOG_THRESHOLD 1200
#endif

// Debounce/intervals
#ifndef SENSOR_SAMPLE_INTERVAL_MS
#define SENSOR_SAMPLE_INTERVAL_MS 200
#endif

#ifndef ALERT_COOLDOWN_MS
#define ALERT_COOLDOWN_MS 10000
#endif




