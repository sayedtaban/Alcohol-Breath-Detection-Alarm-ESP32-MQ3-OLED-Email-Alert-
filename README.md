# Alcohol Breath Detection Alarm (ESP32 + MQ3 + OLED + Email Alert)

An ESP32-based alcohol detection system using an MQ3 gas sensor. When alcohol is detected, the device:

- Shows an OLED animation and status messages
- Sends an email alert via SMTP (Gmail app password)
- Beeps a buzzer and confirms "Mail Sent"
- Returns to standby mode ready for the next detection

## How It Works

1. Initialization
   - On power-up, the OLED shows a growing-rectangle animation and a welcome text: "Alcohol Detector".
2. Standby Mode
   - The OLED displays: "Alcohol Not Detected Yet" while the MQ3 sensor monitors the air.
3. Alcohol Detected
   - If the MQ3 detects alcohol, the OLED shows "Alcohol Detected" and then "Sending Mail......".
   - The ESP32 sends an email alert over Wi‑Fi using the ESP Mail Client.
   - After the email is successfully sent, the buzzer beeps and the OLED shows "Mail Sent".
4. Reset
   - The system goes back to Standby and keeps monitoring.

## Hardware

- ESP32 Dev Module
- MQ3 alcohol sensor (analog or digital pin)
- 0.96" I2C OLED (SSD1306, 128x64)
- Active buzzer
- Dupont wires, breadboard, USB cable

### Wiring (default pins)

- OLED SDA -> ESP32 `GPIO21`
- OLED SCL -> ESP32 `GPIO22`
- MQ3 analog out (AOUT) -> ESP32 `GPIO34` (input-only ADC)
- Buzzer + -> ESP32 `GPIO25` (or any PWM-capable pin)
- Buzzer - -> GND
- MQ3 VCC -> 5V (per sensor board), GND -> GND

Adjust pins in `include/config.h` if needed.

## Project Structure (PlatformIO)

```
.
├─ platformio.ini
├─ include/
│  ├─ config.h          # pins, OLED, SMTP settings
│  └─ secrets.h         # Wi‑Fi SSID/PASS and Gmail app password
├─ src/
│  ├─ main.cpp
│  ├─ wifi_manager.{h,cpp}
│  ├─ display.{h,cpp}
│  ├─ mq3_sensor.{h,cpp}
│  ├─ email_client.{h,cpp}
│  └─ buzzer.{h,cpp}
```

## Software Setup

- PlatformIO extension in VS Code or `platformio` CLI
- Board: `esp32dev`
- Framework: Arduino

Install deps are declared in `platformio.ini`:
- Adafruit SSD1306, Adafruit GFX
- ESP Mail Client
- ArduinoJson

## Gmail Third-Party App Password

Why you need it:
- Safer than embedding your real password
- Can be revoked anytime

Steps:
1. Enable Two-Factor Authentication (2FA)
   - Google Account → Security → Signing in to Google → 2‑Step Verification
2. Create an App Password
   - Google Account → Security → App passwords
   - Select App: Mail, Device: Other (ESP32), Generate
   - Copy the 16‑character password
3. Put it in code
   - Edit `include/secrets.h`:

```c
#define WIFI_SSID "YOUR_WIFI_SSID"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"
#define AUTHOR_PASSWORD "abcd efgh ijkl mnop" // paste without spaces if copied with spaces
```

Also set sender/recipient in `include/config.h`:

```c
#define AUTHOR_EMAIL "your_email@gmail.com"
#define RECIPIENT_EMAIL "recipient@example.com"
```

## Build and Upload

- Connect the ESP32 via USB
- Open this folder in VS Code → PlatformIO: Build, then Upload
- Serial Monitor at 115200 baud

## Behavior and Tuning

- Threshold: `MQ3_ANALOG_THRESHOLD` in `include/config.h` (default 1200). Calibrate by printing raw values or using Serial Monitor.
- Sampling interval: `SENSOR_SAMPLE_INTERVAL_MS` (default 200 ms)
- Alert cooldown: `ALERT_COOLDOWN_MS` (default 10 s) to avoid spamming email
- Analog vs Digital: `MQ3Sensor::begin(true)` uses analog. If you use DOUT, set a digital pin and call `begin(false)`.

## Notes

- Gmail SMTP host/port: `smtp.gmail.com:465` (SSL)
- Ensure your network allows outbound SMTP
- If email fails, the system waits for cooldown then returns to standby

