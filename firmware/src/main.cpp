#include <Arduino.h>

void setup() {
  Serial.begin(115200);
  delay(2000);  // Wait for Serial monitor
  
  Serial.println("\n=================================");
  Serial.println("   BOARD INFORMATION");
  Serial.println("=================================");
  
  // Chip Information
  Serial.printf("Chip Model: %s\n", ESP.getChipModel());
  Serial.printf("Chip Revision: %d\n", ESP.getChipRevision());
  Serial.printf("CPU Freq: %d MHz\n", ESP.getCpuFreqMHz());
  Serial.printf("Flash Size: %d MB\n", ESP.getFlashChipSize() / (1024 * 1024));
  Serial.printf("PSRAM Size: %d MB\n", ESP.getPsramSize() / (1024 * 1024));
  
  Serial.println("=================================");
  Serial.println("If you see this, board is working!");
  Serial.println("=================================");
}

void loop() {
  digitalWrite(2, HIGH);  // Built-in LED ON
  delay(500);
  digitalWrite(2, LOW);   // Built-in LED OFF
  delay(500);
  
  Serial.println("Blink...");
}