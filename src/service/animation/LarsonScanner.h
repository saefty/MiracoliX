#pragma once
#include "Animation.h"
#include "../MiracoliState.h"

#ifndef LarsonScanner_h
#define LarsonScanner_h
class LarsonScanner : public Animation
{
private:
    CRGB colorOn;
    CRGB colorOff;
    unsigned long onTime;
    unsigned long offTime;
    unsigned long lastUpdateTime;
    bool forward = true;
    unsigned long previousMillis = 0;
    unsigned long animationInterval = 150;

public:
    LarsonScanner(MiracoliState &state, int numLeds, int frameRate, CRGB colorOn, CRGB colorOff)
        : Animation(state, numLeds, frameRate)
    {
        this->colorOn = colorOn;
        this->colorOff = colorOff;
    }

    void tick() override
    {
        FastLED.setBrightness(150);
        unsigned long currentMillis = millis();
        int middle = numLeds / 2;
        int scannerWidth = 5; // Width of the scanner in pixels
      
        syncAcceleration(5);
        if (timing.shouldUpdate())
        {
            previousMillis = currentMillis;

            // Clear all LEDs
            FastLED.clear();

            static int scannerPosition = 0;
            // Set LEDs within the scanner width to a color
            for (int i = scannerPosition; i < scannerPosition + scannerWidth; i++)
            {
                if (i >= 0 && i < middle)
                {
                    mutateBothSides(numLeds, i, colorOn);
                }
                else
                {
                    break;
                }
            }

            // Display the current state of LEDs
            FastLED.show();

            // Move the scanner position
            if (forward)
            {
                scannerPosition++;
                if (scannerPosition >= middle - scannerWidth)
                {
                    forward = false;
                }
            }
            else
            {
                scannerPosition--;
                if (scannerPosition <= 0)
                {
                    forward = true;
                }
            }
        }
    }
};
#endif