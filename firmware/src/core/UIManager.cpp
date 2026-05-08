#include "UIManager.hpp"
#include "EventBus.hpp"
#include "../apps/HomeApp.hpp"
#include <charconv>

namespace Core {
  UIManager::UIManager(EventBus* bus): 
    eventBus(bus) {

    this->currentApp = nullptr;
    this->renderRequested = false;
  }

  UIManager::~UIManager() {
    if (uiTaskHandle != nullptr) {
      vTaskDelete(uiTaskHandle);
      uiTaskHandle = nullptr;
    }

    delete homeApp;
  }

  void UIManager::init() {
    display.init();

    this->homeApp = new App::HomeApp(eventBus, &display);

    homeApp->setUi(this);

    xTaskCreatePinnedToCore(
      uiTaskEntry, "UiTask", 4096, this, 1, &uiTaskHandle, 1
    );

    vTaskDelay(pdMS_TO_TICKS(50));

    switchTo(UiState::HOME_MENU, true);

    Serial.print("\n[UImgt] Ui Manager init...");
  }

  void UIManager::uiTaskEntry(void* pv) {
    auto* self = static_cast<UIManager*>(pv);
    self->uiTask();
  }

  void UIManager::requestRender() {
    this->renderRequested = true;
  }

  void UIManager::uiTask() {
    while (true) {
      if (renderRequested) {
        renderRequested = false;
        if (currentApp) currentApp->render();
      }
        vTaskDelay(pdMS_TO_TICKS(16)); // ~60fps
    }
  }

  void UIManager::switchTo(UiState newState, bool isPush) {
    if (currentApp) currentApp->onExit();
    
    switch (newState) {
      case UiState::HOME_MENU:
        this->currentApp = homeApp;
        this->currentState = newState;
        break;
    }

    currentApp->onEnter();
    requestRender();
  }
}
