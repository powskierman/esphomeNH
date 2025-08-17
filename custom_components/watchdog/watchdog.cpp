#include "restart_switch.h"
#include "esphome/core/hal.h"
#include "esphome/core/log.h"
#include "esphome/core/application.h"
#include "watchdog.h"
#include "esp_task_wdt.h"
#include "esphome/core/log.h"

void watchdog_lambda() {
    // Initialize the watchdog timer
    esp_task_wdt_config_t config = {
        .timeout_ms = 30 * 1000,
        .trigger_panic = true,
    };
    esp_task_wdt_init(&config);

    // Add the current task to the watchdog
    esp_task_wdt_add(NULL);

    // Get the reason for the last reset
    esp_reset_reason_t reason = esp_reset_reason();
    switch (reason) {
        case ESP_RST_UNKNOWN:
            ESP_LOGI("watchdog", "Reset reason: Unknown");
            break;
        case ESP_RST_POWERON:
            ESP_LOGI("watchdog", "Reset reason: Power-on");
            break;
        case ESP_RST_EXT:
            ESP_LOGI("watchdog", "Reset reason: External reset");
            break;
        case ESP_RST_SW:
            ESP_LOGI("watchdog", "Reset reason: Software reset");
            break;
        case ESP_RST_PANIC:
            ESP_LOGI("watchdog", "Reset reason: Panic");
            break;
        case ESP_RST_INT_WDT:
            ESP_LOGI("watchdog", "Reset reason: Interrupt watchdog");
            break;
        case ESP_RST_TASK_WDT:
            ESP_LOGI("watchdog", "Reset reason: Task watchdog");
            break;
        case ESP_RST_WDT:
            ESP_LOGI("watchdog", "Reset reason: Other watchdog");
            break;
        case ESP_RST_DEEPSLEEP:
            ESP_LOGI("watchdog", "Reset reason: Deep sleep wake-up");
            break;
        case ESP_RST_BROWNOUT:
            ESP_LOGI("watchdog", "Reset reason: Brownout");
            break;
        case ESP_RST_SDIO:
            ESP_LOGI("watchdog", "Reset reason: SDIO");
            break;
    }
}
