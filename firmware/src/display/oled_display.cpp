#include <Wire.h>
#include "oled_display.h"
#include "../utils/config.h"

namespace {
	constexpr uint8_t SCREEN_WIDTH = 128;
	constexpr uint8_t SCREEN_HEIGHT = 64;
	constexpr int8_t OLED_RESET_PIN = -1;
	constexpr uint8_t OLED_ADDRESS = 0x3C;
}

OLEDDisplay::OLEDDisplay()
	: display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET_PIN),
	  lastRefresh(0) {}

bool OLEDDisplay::init() {
	if(!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
		return false;
	}

	display.clearDisplay();
	display.setTextSize(1);
	display.setTextColor(SSD1306_WHITE);
	display.setRotation(0);
	display.display();
	return true;
}

void OLEDDisplay::drawHeader(const String &title) {
	display.fillRect(0, 0, SCREEN_WIDTH, 12, SSD1306_WHITE);
	display.setTextColor(SSD1306_BLACK);
	display.setCursor(2, 2);
	display.print(title);
	display.setTextColor(SSD1306_WHITE);
}

void OLEDDisplay::showBootScreen() {
	display.clearDisplay();
	drawHeader("SMART HELMET");
	display.setCursor(0, 18);
	display.println("Initializing...");
	display.setCursor(0, 32);
	display.println("IMU / OLED ready");
	display.display();
}

void OLEDDisplay::update(float gforce) {
	const unsigned long now = millis();
	if(now - lastRefresh < 100) {
		return;
	}
	lastRefresh = now;

	display.clearDisplay();
	drawHeader("STATUS");
	display.setCursor(0, 18);
	display.print("G-force: ");
	display.println(gforce, 2);
	display.setCursor(0, 34);
	display.print("Impact: ");
	display.println(gforce >= IMPACT_THRESHOLD ? "RISK" : "NORMAL");
	display.display();
}
