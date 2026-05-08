#pragma once
#include "../core/EventBus.hpp"
#include <Adafruit_BMP280.h>
#include <Adafruit_Sensor.h>

namespace Service {
  struct Weathers{
    float temperature = 0;
    float pressure = 0;
    float humidity = 0;
  };
  
  class Weather {
    public:
      Weather(Core::EventBus* bus);
      void init();
  
    private:
      Core::EventBus* eventBus;
      TaskHandle_t taskHandle;
      Adafruit_BMP280 bmp;

      static void taskEntry(void* pvParameters);
      void run();
  };
}