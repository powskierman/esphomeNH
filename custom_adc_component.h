#include "esphome.h"

class CustomADCSensor : public PollingComponent, public Sensor {
 public:
  CustomADCSensor() : PollingComponent(30000) {}  // Poll every 30 seconds

  float read_adc() {
    // Disable WiFi
    WiFi.mode(WIFI_OFF);
    delay(100);

    // Read ADC2 value (GPIO13)
    int adc_value = analogRead(13);

    // Re-enable WiFi
    WiFi.mode(WIFI_STA);
    WiFi.begin("NH2", "seawolfpilot01");

    // Return the ADC value (scaled to voltage if necessary)
    return adc_value / 4095.0 * 3.3;  // Convert to voltage
  }

  void update() override {
    float adc_value = read_adc();
    publish_state(adc_value);
  }
};
