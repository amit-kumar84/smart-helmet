 #ifndef OLED_DISPLAY_H
#define OLED_DISPLAY_H

#include <Arduino.h>
#include <Adafruit_SSD1306.h>

class OLEDDisplay {
public:
	OLEDDisplay();
	bool init();
	void showBootScreen();
	void update(float gforce);
private:
	void drawHeader(const String &title);
	Adafruit_SSD1306 display;
	unsigned long lastRefresh;
};

#endif // OLED_DISPLAY_H
