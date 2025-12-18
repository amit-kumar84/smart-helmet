// main.cpp - Smart Helmet Main File
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_SSD1306.h>
#include "utils/config.h"

// Objects
Adafruit_MPU6050 mpu;
Adafruit_SSD1306 display(128, 64, &Wire, -1);

// Global variables
float gForce = 0.0;
bool emergencyState = false;
unsigned long lastImpactTime = 0;

void setup() {
    Serial.begin(115200);
    Serial.println("\n========================================");
    Serial.println("     SMART HELMET v" FIRMWARE_VERSION);
    Serial.println("========================================");
    
    // Initialize pins
    pinMode(BUZZER_PIN, OUTPUT);
    pinMode(EMERGENCY_BTN, INPUT_PULLUP);
    pinMode(STATUS_LED, OUTPUT);
    
    digitalWrite(STATUS_LED, HIGH);
    digitalWrite(BUZZER_PIN, LOW);
    Serial.println("Status LED forced ON (simulation)");
    
    // Initialize I2C
    Wire.begin(I2C_SDA, I2C_SCL);
    
    // Initialize OLED
    if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println("OLED initialization failed!");
        while(1);
    }
    
    // Initialize MPU6050
    if(!mpu.begin()) {
        Serial.println("MPU6050 initialization failed!");
    } else {
        mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
        Serial.println("MPU6050 initialized");
    }
    
    // Show boot screen
    display.clearDisplay();
    display.setTextSize(2);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(20, 20);
    display.println("HELMET");
    display.display();
    delay(1000);
    
    Serial.println("System Ready!");
}

float readGForce() {
    sensors_event_t a, g, temp;
    mpu.getEvent(&a, &g, &temp);
    
    float totalG = sqrt(a.acceleration.x*a.acceleration.x +
                       a.acceleration.y*a.acceleration.y +
                       a.acceleration.z*a.acceleration.z) / 9.81;
    
    return totalG;
}

void checkImpact(float currentG) {
    if(currentG > IMPACT_THRESHOLD) {
        unsigned long currentTime = millis();
        
        // 5 second cooldown
        if(currentTime - lastImpactTime > 5000) {
            lastImpactTime = currentTime;
            emergencyState = true;
            
            Serial.print("IMPACT DETECTED: ");
            Serial.print(currentG, 2);
            Serial.println(" g");
            
            // Visual alert
            digitalWrite(STATUS_LED, HIGH);
            
            // Audio alert
            tone(BUZZER_PIN, 1000, 1000);
            
            // Display alert
            display.clearDisplay();
            display.setTextSize(1);
            display.setCursor(0, 0);
            display.println("EMERGENCY!");
            display.print("Impact: ");
            display.print(currentG, 2);
            display.println(" g");
            display.display();
            
            delay(3000);
            emergencyState = false;
            digitalWrite(STATUS_LED, HIGH);
        }
    }
}

void checkButton() {
    if(digitalRead(EMERGENCY_BTN) == LOW) {
        delay(50); // Debounce
        if(digitalRead(EMERGENCY_BTN) == LOW) {
            emergencyState = true;
            
            Serial.println("EMERGENCY BUTTON PRESSED!");
            
            digitalWrite(STATUS_LED, HIGH);
            tone(BUZZER_PIN, 1500, 2000);
            
            display.clearDisplay();
            display.setTextSize(2);
            display.setCursor(10, 20);
            display.println("SOS!");
            display.display();
            
            delay(3000);
            emergencyState = false;
            digitalWrite(STATUS_LED, HIGH);
        }
    }
}

void updateDisplay() {
    static unsigned long lastUpdate = 0;
    
    if(millis() - lastUpdate > 200) {
        display.clearDisplay();
        display.setTextSize(1);
        display.setCursor(0, 0);
        
        display.println("Smart Helmet Status");
        display.println("-------------------");
        display.print("G-Force: ");
        display.print(gForce, 2);
        display.println(" g");
        display.print("Status: ");
        display.println(emergencyState ? "EMERGENCY" : "NORMAL");
        
        if(emergencyState) {
            display.setCursor(40, 50);
            display.println("!!! ALERT !!!");
        }
        
        display.display();
        lastUpdate = millis();
    }
}

void loop() {
    // Read sensor
    gForce = readGForce();
    
    // Check for impacts
    checkImpact(gForce);
    
    // Check emergency button
    checkButton();
    
    // Update display
    updateDisplay();
    
    // Print to serial every second
    static unsigned long lastPrint = 0;
    if(millis() - lastPrint > 1000) {
        Serial.print("G-Force: ");
        Serial.print(gForce, 2);
        Serial.print(" g | Status: ");
        Serial.print(emergencyState ? "EMERGENCY" : "NORMAL");
        Serial.println(" | LED: ON");
        lastPrint = millis();
    }
    
    delay(10);
}