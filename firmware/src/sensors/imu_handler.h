#ifndef IMU_HANDLER_H
#define IMU_HANDLER_H

#include <Arduino.h>
#include <Adafruit_MPU6050.h>

class IMUHandler {
    private:
    Adafruit_MPU6050 mpu;
    float calibration[3]; // x, y, z offsets

    public:
    IMUHandler();
    bool init();
    float read_gforce();
    void calibrate();
    bool detect_impact(float threshold);

};

#endif // IMU_HANDLER_H