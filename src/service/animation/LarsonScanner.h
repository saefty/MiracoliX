#pragma once
#include "Animation.h"
#include "../MiracoliState.h"

#ifndef LarsonScanner_h
#define LarsonScanner_h
class LarsonScanner : public Animation
{
private:
    CRGBPalette256 palette;    // New palette variable
    int cycleCount = 0;        // To track the number of full cycles
    int currentColorIndex = 0; // To determine which color from the palette to use

    CRGB colorOn;
    CRGB colorOff;
    unsigned long onTime;
    unsigned long offTime;
    unsigned long lastUpdateTime;
    bool forward = true;
    unsigned long previousMillis = 0;
    unsigned long animationInterval = 150;

public:
    LarsonScanner(MiracoliState &state, int numLeds, int frameRate, CRGBPalette256 palette)
        : Animation(state, numLeds, frameRate), palette(palette)
    {
        this->colorOn = ColorFromPalette(palette, currentColorIndex); // Initializing colorOn from palette
        this->colorOff = CRGB::Black;                                 // Assuming you still want the off color to be black
    }

    void tick() override
    {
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
                    cycleCount++;        // Increment the cycle count
                    if (cycleCount == 2) // If 2 full cycles are completed
                    {
                        cycleCount = 0;           // Reset cycle count
                        currentColorIndex += 6;   // Move to the next color in the palette
                        currentColorIndex %= 256; // Ensure we don't go out of bounds

                        colorOn = ColorFromPalette(palette, currentColorIndex); // Update the colorOn
                    }
                }
            }
        }
    }
};
#endif