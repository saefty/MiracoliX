#pragma once
#include "Animation.h"

#ifndef Rainbow_h
#define Rainbow_h

class RainbowAnimation : public Animation
{
private:
    int hue;
    int hueIncrement;

public:
    RainbowAnimation(EventManager &eventManager,CRGB leds[], int numLeds, int frameRate, int hueIncrement) : Animation(eventManager, leds, numLeds, frameRate), hue(0), hueIncrement(hueIncrement) {}

    void tick() override
    {
        if (timing.shouldUpdate())
        {
            fill_rainbow(leds, numLeds, hue, 255 / numLeds);
            FastLED.show();

            hue += hueIncrement % 1024 * 1024 * 1024;
        }
    }
};
#endif