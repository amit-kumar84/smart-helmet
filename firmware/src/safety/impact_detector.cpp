/* class ImpactDetector {
    private:
    float g_threshold;
    unsigned long last_impact_time;

    public:
    ImpactDetector(float threshold) :
        g_threshold(threshold), last_impact_time(0) { }

    bool check_impact(float current_g, unsigned long cooldown = 5000) {
        unsigned long current_time = millis();

        //Check if enough time has passed since last impact
        if ((current_time - last_impact_time) < cooldown) {
            return false;
        }

        // Check if impact exceeds threshold
        if(current_g > g_threshold) {
            last_impact_time = current_time;

            // Classify impact severity
            if(current_g > 8.0) {
                log_impact(SEVERE, current_g);
                return true; 
            } else if(current_g > 5.0) {
                log_impact(MODERATE, current_g);
                return true; 
            }
        }
        return false;
    }
    float calculate_gforce(float ax, float ay, float az) {
        // Convert raw acceleration to g-force
        // 1g = 9.81 m/s²
        float raw_g = sqrt(ax * ax + ay * ay + az * az);
        return raw_g / 16384.0; // MPU6050 sensitivity scale 
    }
};

*/