// config.h - Smart Helmet Configuration
#ifndef CONFIG_H
#define CONFIG_H

// ==================== PIN DEFINITIONS ====================
#ifdef WOKWI_SIMULATION
    // Simulation mode pins (Wokwi)
    #define BUZZER_PIN       4
    #define EMERGENCY_BTN    15
    #define STATUS_LED       2
    #define I2C_SDA          21
    #define I2C_SCL          22
    #define LORA_CS          5
    #define LORA_RST         14
    #define LORA_DIO0        27
#else
    // Hardware mode pins
    #define BUZZER_PIN       4
    #define EMERGENCY_BTN    15
    #define STATUS_LED       2
    #define I2C_SDA          21
    #define I2C_SCL          22
    #define LORA_CS          5
    #define LORA_RST         14
    #define LORA_DIO0        27
#endif

// ==================== SYSTEM CONSTANTS ====================
#define FIRMWARE_VERSION    "1.0.0"
#define DEVICE_NAME         "SmartHelmet-01"
#define IMPACT_THRESHOLD    5.0    // 5G
#define GAS_THRESHOLD       1000   // ppm
#define BATTERY_LOW         20     // 20%

// ==================== COMMUNICATION ====================
#define LORA_FREQUENCY      433E6
#define LORA_SYNC_WORD      0xF3
#define LORA_TX_POWER       20     // dBm
#define LORA_SPREADING      7
#define LORA_BANDWIDTH      125E3

// ==================== WIFI/MQTT ====================
#define WIFI_SSID           "YourSSID"
#define WIFI_PASSWORD       "YourPassword"
#define MQTT_SERVER         "broker.hivemq.com"
#define MQTT_PORT           1883
#define MQTT_USER           ""
#define MQTT_PASS           ""

// ==================== TIMING ====================
#define SENSOR_READ_INTERVAL    100     // ms
#define DISPLAY_UPDATE_INTERVAL 200     // ms
#define DATA_TRANSMIT_INTERVAL  5000    // ms
#define HEARTBEAT_INTERVAL      60000   // ms

// ==================== DEBUG ====================
#ifdef CORE_DEBUG_LEVEL
    #if CORE_DEBUG_LEVEL >= 3
        #define DEBUG_SENSORS
        #define DEBUG_COMM
    #endif
    #if CORE_DEBUG_LEVEL >= 4
        #define DEBUG_DETAILED
        #define DEBUG_MEMORY
    #endif
    #if CORE_DEBUG_LEVEL >= 5
        #define DEBUG_VERBOSE
    #endif
#endif

#endif // CONFIG_H