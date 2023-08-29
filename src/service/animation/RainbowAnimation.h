#pragma once
#include "Animation.h"
#include "../MiracoliState.h"

#ifndef Rainbow_h
#define Rainbow_h

class RainbowAnimation : public Animation
{
private:
    int hue;
    int hueIncrement;

public:
    RainbowAnimation(MiracoliState &state,int numLeds, int frameRate, int hueIncrement) : Animation(state, numLeds, frameRate), hue(0), hueIncrement(hueIncrement) {}

    void tick() override
    {
        syncAcceleration();
        if (timing.shouldUpdate())
        {
            fill_rainbow(state.leds, numLeds, hue, 255 / numLeds);
            FastLED.show();

            hue += hueIncrement % 1024 * 1024 * 1024;
        }
    }
};
#endif