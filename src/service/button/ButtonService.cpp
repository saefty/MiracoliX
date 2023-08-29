#include <FastLED.h>
#include <Preferences.h>
#include "ButtonService.h"

ButtonService::ButtonService(int pinMain, int pinMode, int pinMesh, MiracoliState &state) : _state(state)
{
    _mainButton = OneButton(pinMain, true);
    _modeButton = OneButton(pinMode, true);
    _meshButton = OneButton(pinMesh, true);
}

void ButtonService::init()
{

    pinMode(6, INPUT_PULLUP);  // config GPIO21 as input pin and enable the internal pull-up resistor
    pinMode(9, INPUT_PULLUP);  // config GPIO21 as input pin and enable the internal pull-up resistor
    pinMode(10, INPUT_PULLUP); // config GPIO21 as input pin and enable the internal pull-up resistor
    _mainButton.attachDuringLongPress(invokePowerOff);
    _mainButton.attachClick(invokeNext);
    _mainButton.attachDoubleClick(invokePrevious);
    _modeButton.attachClick(invokeEvent);
}

void invokePowerOff()
{
    ButtonService::getInstance().powerOff();
}

void ButtonService::powerOff()
{
    Serial.println("Going to sleep now");
    digitalWrite(LED_BUILTIN, HIGH);

    FastLED.clear();
    FastLED.show();
    delay(3000);
    esp_deep_sleep_start();
    delay(10000);
}

void invokeNext()
{
    ButtonService::getInstance().next();
}

void invokePrevious()
{
    ButtonService::getInstance().previous();
}

void ButtonService::next()
{
    _state.pref.begin("miracoli", false);

    Serial.println("Next animation");
    _state.currentAnimation->stop();
    int nextIndex = (_state.currentAnimationIndex.load() + 1) % _state.animations.size();
    Serial.printf("Next index: %d\n", nextIndex);

    _state.currentAnimationIndex.exchange(nextIndex);
    _state.currentAnimation = _state.animations.at(nextIndex);
    Serial.println("Next animation set");

    _state.currentAnimation->init();
    Serial.println("Next animation init");
    _state.pref.putInt("index", _state.currentAnimationIndex.load());
    _state.pref.end();
    Serial.println("Next animation stored");
}

void ButtonService::previous()
{
    _state.pref.begin("miracoli", false);

    Serial.println("Next animation");
    _state.currentAnimation->stop();
    int nextIndex = (_state.currentAnimationIndex.load() - 1) % _state.animations.size();

    Serial.println(nextIndex);
    _state.currentAnimationIndex.exchange(nextIndex);
    _state.currentAnimation = _state.animations.at(nextIndex);

    _state.currentAnimation->init();
    _state.pref.putInt("index", _state.currentAnimationIndex.load());
    _state.pref.end();
    Serial.println(_state.currentAnimationIndex.load());
}

void invokeEvent()
{
    ButtonService::getInstance().toggleEvent();
}

void ButtonService::toggleEvent()
{
    Serial.println("Toggle event");
    _state.gEM.queueEvent(EventManager::kEventUser0, 0);
}

void ButtonService::tick()
{
    _mainButton.tick();
    _meshButton.tick();
    _modeButton.tick();
}
