#include "TimeService.hpp"
#include <Wire.h>
#include <Arduino.h>


namespace Service {

  Time::Time(Core::EventBus* bus): eventBus(bus), taskHandle(nullptr) {

  }

  void Time::init() {

    this->rtc.begin();

    // rtc.adjust(DateTime(F(__DATE__), F(__TIME__))); // set time to compile time, you run this only once to set the time, then comment this line out

    xTaskCreate(
        Time::taskEntry,
        "TimeServiceTask",
        2048,
        this,
        1,
        &taskHandle
    );

    Serial.print("\n[Service] Time Service init...");
  }

  void Time::taskEntry(void *pvParameters) {
    Time* service = static_cast<Time*>(pvParameters);
    service->run();
  }

  void Time::run() {
    while (true) {
    if(!rtc.begin()) {
      Times payload;
      payload.hour = 5;
      payload.minute = 5;
      payload.second = 5;
    }

    DateTime now = rtc.now();

    Times payload;
    payload.day = const_cast<char*>(daysOfWeek[now.dayOfTheWeek()]);
    payload.date = now.day();
    payload.hour = now.hour();
    payload.minute = now.minute();
    payload.second = now.second();

    eventBus->publish(Core::EventType::EVT_TIME_UPDATE, &payload);

    vTaskDelay(pdMS_TO_TICKS(1000));
    }
  }
}