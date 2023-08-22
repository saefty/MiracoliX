#include "ButtonService.h"
#include <FastLED.h>
#include "config.h"

ButtonService::ButtonService(int pinMain, int pinMesh, int pinMode, MiracoliState &state): _state(state)
{
    _mainButton = OneButton(pinMain, true);
    _meshButton = OneButton(pinMesh, true);
    _modeButton = OneButton(pinMode, true);
}


void ButtonService::init()
{

    pinMode(6, INPUT_PULLUP); // config GPIO21 as input pin and enable the internal pull-up resistor
    pinMode(9, INPUT_PULLUP); // config GPIO21 as input pin and enable the internal pull-up resistor
    pinMode(10, INPUT_PULLUP); // config GPIO21 as input pin and enable the internal pull-up resistor
    _mainButton.attachDuringLongPress(invokePowerOff);
    _mainButton.attachClick(invokeToggleState);
}

void invokePowerOff() {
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

void invokeToggleState() {
    ButtonService::getInstance().next();
}

void ButtonService::next()
{
    Serial.println("Next animation");
    Serial.println(_state.currentAnimationIndex.load());
    _state.currentAnimationIndex.exchange((_state.currentAnimationIndex.load() + 1) % _state.animations.size());
    _state.currentAnimation = _state.animations[_state.currentAnimationIndex.load()];
    Serial.println(_state.currentAnimationIndex.load());

}

void ButtonService::tick()
{
    _mainButton.tick();
    _meshButton.tick();
    _modeButton.tick();
}
