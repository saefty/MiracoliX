#pragma once
#include "Animation.h"
#include "../MiracoliState.h"

#ifndef AccelerationColorAnimation_h
#define AccelerationColorAnimation_h

class AccelerationColorAnimation : public Animation
{
private:
    CRGBPalette16 colorPalette; // Use any built-in palette or define your ow
public:
    AccelerationColorAnimation(MiracoliState &state, int frameRate, CRGBPalette16 colorPalette = CRGBPalette16(CRGB::Blue, CRGB::Purple, CRGB::Aqua, CRGB::Orchid)) : Animation(state, frameRate), colorPalette(colorPalette) {}

    void tick() override
    {
        if (timing.shouldUpdate())
        {

            float accelerationX = state.acceleration.x;
            float accelerationY = state.acceleration.y;
            float accelerationZ = state.acceleration.z;
            // Calculate acceleration magnitude
            float accelerationMagnitude = sqrt(accelerationX * accelerationX +
                                               accelerationY * accelerationY +
                                               accelerationZ * accelerationZ);

            int paletteIndex = map(accelerationMagnitude * 0.80, 0, 30, 0, 255); // Adjust the range as needed
            // Get the color from the palette

            int middle = floor(state.numLeds / 4.0f);

            // sparking from acceleration
            uint8_t sparking = map(accelerationMagnitude * 0.80, 0, 30, 100, 255); // Adjust the range as needed
            // Sparking effect
            if (random8() < sparking)
            {
                int spark = random16(state.numLeds);
                state.leds[spark] = ColorFromPalette(colorPalette, sparking, 255, NOBLEND);
                state.leds[oppositeIndexB(state.numLeds, spark)] = ColorFromPalette(colorPalette, sparking, 255, NOBLEND);
            }
            // cooling from acceleration
            uint8_t cooling = map(accelerationMagnitude * 0.5, 0, 30, 60, 150); // Adjust the range as needed

            // Cool down every cycle
            for (int i = -middle; i < middle; i++)
            {
                state.leds[middle + i].fadeToBlackBy(cooling);
                state.leds[oppositeIndexB(state.numLeds, middle + i)].fadeToBlackBy(cooling);

                if (i <= -10)
                {

                    int spark = random16(state.numLeds);
                    mutateBothSides(state.numLeds, spark, ColorFromPalette(colorPalette, sparking, 255, NOBLEND));
                }
            }
            FastLED.show();
        }
    }
};
#endif