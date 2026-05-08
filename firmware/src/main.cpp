#include <Arduino.h>
#include <WiFi.h>

#include "config.h"
#include "./core/EventBus.hpp"
#include "./core/DisplayDriver.hpp"
#include "./core/UIManager.hpp"
#include "./services/TimeService.hpp"
#include "./services/WeatherService.hpp"

Core::EventBus eventBus;
Core::UIManager ui(&eventBus);
Service::Time timeService(&eventBus);
Service::Weather weatherService(&eventBus);

void setup() {
    Serial.begin(115200);
    delay(5000);
    Serial.print("[System] Start Booting...\n");
    Serial.printf("[System] Free heap: %d\n", ESP.getFreeHeap());
    delay(2000);

    Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN); // SDA, SCL pins for I2C communication with RTC and BME280 sensors, you can change these pins in config.h
    Serial.print("\n[System] Initializing I2C...");

    eventBus.begin();
    timeService.init();
    weatherService.init();
    ui.init();
}

void loop() {

}