#include "display.h"

using namespace ui;

static Adafruit_SSD1306 g_display(OLED_SCREEN_WIDTH, OLED_SCREEN_HEIGHT, &Wire, -1);

Adafruit_SSD1306& Display::screen() { return g_display; }

void Display::begin() {
	Wire.begin(I2C_SDA, I2C_SCL);
	g_display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
	g_display.clearDisplay();
	g_display.display();
}

void Display::showBootAnimation() {
	g_display.clearDisplay();
	for (int w = 2; w <= OLED_SCREEN_WIDTH - 4; w += 6) {
		g_display.clearDisplay();
		int x = (OLED_SCREEN_WIDTH - w) / 2;
		int h = map(w, 2, OLED_SCREEN_WIDTH - 4, 8, OLED_SCREEN_HEIGHT - 4);
		int y = (OLED_SCREEN_HEIGHT - h) / 2;
		g_display.drawRect(x, y, w, h, SSD1306_WHITE);
		g_display.display();
		delay(20);
	}
	g_display.setTextSize(1);
	g_display.setTextColor(SSD1306_WHITE);
	g_display.setCursor(8, (OLED_SCREEN_HEIGHT / 2) - 4);
	g_display.println("Alcohol Detector");
	g_display.display();
	delay(1200);
}

void Display::showStandby() {
	g_display.clearDisplay();
	g_display.setTextSize(1);
	g_display.setTextColor(SSD1306_WHITE);
	g_display.setCursor(0, 0);
	g_display.println("Status:");
	g_display.setTextSize(2);
	g_display.setCursor(0, 16);
	g_display.println("Alcohol");
	g_display.setCursor(0, 36);
	g_display.println("Not Detected");
	g_display.display();
}

void Display::showDetected() {
	g_display.clearDisplay();
	g_display.setTextSize(2);
	g_display.setTextColor(SSD1306_WHITE);
	g_display.setCursor(0, 16);
	g_display.println("Alcohol");
	g_display.setCursor(0, 36);
	g_display.println("Detected!");
	g_display.display();
}

void Display::showSendingMail() {
	g_display.setTextSize(1);
	g_display.setTextColor(SSD1306_WHITE);
	g_display.setCursor(0, 0);
	g_display.println("Sending Mail......");
	g_display.display();
}

void Display::showMailSent() {
	g_display.setTextSize(1);
	g_display.setTextColor(SSD1306_WHITE);
	g_display.setCursor(0, 54);
	g_display.println("Mail Sent");
	g_display.display();
}




