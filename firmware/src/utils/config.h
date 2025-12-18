#include CONFIG_H
#define CONFIG_H

// Pin Definitions
#define I2C_SDA_PIN 21
#define I2C_SCL_PIN 22
#define BUZZER_PIN 4
#define EMERGENCY_BTN 15
#define STATUS_LED 2
#define GAS_SENSOR_PIN 34

// Thresholds
#define IMPACT_THRESHOLD 5.0 // 5g
#define GAS_THRESHOLD 1000 // ppm
#define BATTERY_LOW 20 // 20%

// Network Settings
#define LORA_FREQUENCY 433E6 
#define WIFI_SSID "YourSSID"
#define WIFI_PASSWORD "YourPassword"

#endif // CONFIG_H