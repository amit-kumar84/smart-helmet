// src/main.cpp
#include <Arduino.h>
#include "config.h"
#include "sensors/imu_handler.h"

// Temporary OLEDDisplay stub until the dedicated implementation is available.
class OLEDDisplay {
public:
    bool init() {
        Serial.println("OLEDDisplay initialized (stub).");
        return true;
    }

    void showBootScreen() {
        Serial.println("OLED boot screen (stub).");
    }

    void update(float gforce) {
        Serial.print("OLED update (stub) - G-force: ");
        Serial.println(gforce);
    }
};

// Global objects
IMUHandler imu;
OLEDDisplay display;

void setup() {
    Serial.begin(115200);
    Serial.println("Smart Helmet Booting...");
    
    // Initialize components
    if(!imu.init()) {
        Serial.println("IMU initialization failed!");
        while(1);
    }
    
    display.init();
    display.showBootScreen();
    
    Serial.println("System Ready!");
}

void loop() {
    // Main loop
    float gforce = imu.read_gforce();
    display.update(gforce);
    
    delay(100); // 10Hz update rate
}