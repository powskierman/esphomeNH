#pragma once

#include "esphome.h"

class CustomWatchdog : public Component {
 public:
  void setup() override {
    // Initialize the watchdog timer with a timeout of 10 seconds
    esp_task_wdt_init(10, true);
    esp_task_wdt_add(NULL);
  }

  void loop() override {
    // Reset the watchdog timer
    esp_task_wdt_reset();
  }
};