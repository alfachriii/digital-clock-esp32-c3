#include <Arduino.h>
#include "WeatherService.hpp"


namespace Service {

  Weather::Weather(Core::EventBus* bus): eventBus(bus), taskHandle(nullptr) {

  }

  void Weather::init() {
    this->bmp.begin(0x76);

    xTaskCreate(
        Weather::taskEntry,
        "WeatherServiceTask",
        2048,
        this,
        1,
        &taskHandle
    );

    Serial.print("\n[Service] Weather Service init...");
  }

  void Weather::taskEntry(void *pvParameters) {
    Weather* service = static_cast<Weather*>(pvParameters);
    service->run();
  }

  void Weather::run() {
    while (true) {
    if(!bmp.begin(0x76)) {
      Serial.println("[Weather] Could not find a valid BME280 sensor, check wiring!");
      Weathers payload;
      payload.temperature = 0.0;
      payload.pressure = 0.0;
    }

    Weathers payload;
    payload.temperature = bmp.readTemperature();
    payload.pressure = bmp.readPressure() / 100.0F;

    eventBus->publish(Core::EventType::EVT_WEATHER_UPDATE, &payload);

    vTaskDelay(pdMS_TO_TICKS(5000));
    }
  }
}