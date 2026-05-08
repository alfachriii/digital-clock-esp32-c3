#include "HomeApp.hpp"
#include "config.h"
#include "../core/EventBus.hpp"
#include "../core/DisplayDriver.hpp"
#include "../core/UIManager.hpp"
#include "../services/TimeService.hpp"


namespace App {
  HomeApp::HomeApp(Core::EventBus* bus, Core::DisplayDriver* disp): eventBus(bus), display(disp), spriteClock(disp) {
    this->latestTime.day = const_cast<char*>("Loading...");
    this->latestTime.date = 0;
    this->latestTime.hour = 0;
    this->latestTime.minute = 0;
    this->latestTime.second = 0;
    this->latestWeather.temperature = 0.0;
  

    Serial.print("\n[App] HomeApp created.");
  }

  void HomeApp::onEnter() {
    Serial.print("\n[App] HomeApp Entered");

    spriteClock.deleteSprite();
    spriteClock.createSprite(240, 240);

    // subscribe event
    eventBus->subscribe(Core::EventType::EVT_TIME_UPDATE, this, [this](void *data) {
      auto* pData = static_cast<Service::Times*>(data);

      this->latestTime = *pData;

      // ui->requestRender();
    });

    eventBus->subscribe(Core::EventType::EVT_WEATHER_UPDATE, this, [this](void *data) {
      auto* pData = static_cast<Service::Weathers*>(data);

      this->latestWeather = *pData;

      ui->requestRender();
    }); 
  }

  void HomeApp::onExit() {
    eventBus->unsubscribe(Core::EventType::EVT_TIME_UPDATE, this);

    spriteClock.deleteSprite();

    Serial.print("\n[App] HomeApp Exit..");
  }

  void HomeApp::render() {
    if(!(this->latestTime.hour > 0) && !(this->latestWeather.temperature > 0)) {
      // if time and weather data is not ready, skip render
      return;
    }

    char dateBuf[16];
    char timeBuf[16];
    char weatherBuf[64];
    snprintf(dateBuf, sizeof(dateBuf), "%s, %02d", this->latestTime.day, this->latestTime.date);
    snprintf(timeBuf, sizeof(timeBuf), "%02d:%02d", this->latestTime.hour, this->latestTime.minute);
    snprintf(weatherBuf, sizeof(weatherBuf), "%.1f`C", this->latestWeather.temperature);

    spriteClock.clear(TFT_BLACK);
    spriteClock.fillSprite(TFT_BLACK);
    // print day and date
    spriteClock.setTextColor(0xF206);
    spriteClock.setTextSize(2);
    spriteClock.drawString(dateBuf, 21, 45);

    // print time    
    spriteClock.setTextColor(TFT_WHITE);
    spriteClock.setTextSize(7);
    spriteClock.drawString(timeBuf, 20, 67);

    // print temp
    spriteClock.setTextSize(3);
    spriteClock.drawString(weatherBuf, 21, 185);


    spriteClock.pushSprite(0, 0);

    // Serial.print("\n[App] HomeApp Rendered..");
  }
}