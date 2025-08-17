#pragma once

#include "esphome.h"
#include "driver/adc.h"

class ADC2Sensor : public PollingComponent, public Sensor {
 private:
  int pin_;

 public:
  ADC2Sensor(int pin) : PollingComponent(1000), pin_(pin) {}

  void setup() override {
    pinMode(pin_, INPUT);
    adc2_config_channel_atten(static_cast<adc2_channel_t>(pin_ - 14), ADC_ATTEN_DB_11);
  }

  void update() override {
    int raw;
    esp_err_t r = adc2_get_raw(static_cast<adc2_channel_t>(pin_ - 14), ADC_WIDTH_BIT_12, &raw);
    if (r == ESP_OK) {
      float voltage = raw / 4095.0 * 3.3;  // Convert to voltage
      publish_state(voltage);
    } else {
      ESP_LOGW("ADC", "ADC2 read failed");
    }
  }
};
