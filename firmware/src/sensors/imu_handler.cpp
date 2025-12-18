#include "imu_handler.h"
#include "../utils/config.h"

IMUHandler::IMUHandler(){
    // Initialize calibration offsets to zero
    calibration[0] = 0;
    calibration[1] = 0;
    calibration[2] = 0;

}

bool IMUHandler::init() {
    if (!mpu.begin()) {
        Serial.println("Failed to find MPU6050 chip");
        return false;
    }

    mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
    mpu.setGyroRange(MPU6050_RANGE_500_DEG);
    mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

    Serial.println("MPU6050 Initialized Successfully");
    return true;
}

float IMUHandler::read_gforce() {
    sensors_event_t a, g, temp;
    mpu.getEvent(&a, &g, &temp);

    // Calculate total G-force
    float total_g = sqrt(
        a.acceleration.x * a.acceleration.x +
        a.acceleration.y * a.acceleration.y +
        a.acceleration.z * a.acceleration.z
    ) / 9.81;

    return total_g;
}

bool IMUHandler::detect_impact(float threshold) {
    float current_g = read_gforce();
    return (current_g > threshold) ;
}