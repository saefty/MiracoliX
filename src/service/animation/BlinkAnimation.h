#pragma once
#include "Animation.h"
#include "../MiracoliState.h"

#ifndef Blink_h
#define Blink_h
class BlinkAnimation : public Animation
{
private:
    CRGB colorOn;
    CRGB colorOff;
    unsigned long onTime;
    unsigned long offTime;
    unsigned long lastUpdateTime;
    bool isOn;

public:
    BlinkAnimation(MiracoliState &state, int numLeds, int frameRate, CRGB colorOn, CRGB colorOff, unsigned long onTime, unsigned long offTime)
        : Animation(state, numLeds, frameRate) {
            this->colorOn = colorOn;
            this->colorOff = colorOff;
            this->onTime = onTime;
            this->offTime = offTime;
            this->lastUpdateTime = 0;
            this->isOn = false;
        }

    void tick() override
    {
        unsigned long currentTime = millis();

        if (isOn && currentTime - lastUpdateTime >= onTime)
        {
            isOn = false;
            lastUpdateTime = currentTime;
            fill_solid(state.leds, numLeds, colorOff);
            FastLED.show();
        }
        else if (!isOn && currentTime - lastUpdateTime >= offTime)
        {
            isOn = true;
            lastUpdateTime = currentTime;
            fill_solid(state.leds, numLeds, colorOn);
            FastLED.show();
        }
    }
};
#endif