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
    RainbowAnimation(MiracoliState &state, int frameRate, int hueIncrement) : Animation(state, frameRate), hue(0), hueIncrement(hueIncrement) {}

    void tick() override
    {
        syncAcceleration();
        if (timing.shouldUpdate())
        {
            fill_rainbow(state.leds, state.numLeds, hue, 255 / state.numLeds);
            FastLED.show();

            hue += hueIncrement % 1024 * 1024 * 1024;
        }
    }
};
#endif