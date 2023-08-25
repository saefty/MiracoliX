#pragma once
#include "Animation.h"

#ifndef Square_h
#define Square_h
class SquareRotationAnimation : public Animation
{
private:
    float angle;
    bool tilt = false;
    TBlendType currentBlending = LINEARBLEND;
    CRGBPalette16 currentPalette = RainbowColors_p;

public:
    SquareRotationAnimation(EventManager &eventManager, CRGB leds[], int numLeds, int frameRate)
        : Animation(eventManager, leds, numLeds, frameRate), angle(0) {}

    virtual void operator()(int eventCode, int eventParam) override
    {
        Serial.println("Animation event");
        SetupTotallyRandomPalette();
        // Do something with the event
    };
    int polarToCartesianX(float angle, int radius)
    {
        return radius * cos(angle);
    }

    int polarToCartesianY(float angle, int radius)
    {
        return radius * sin(angle);
    }

    bool intersectSquare(int x, int y, int halfLength, int xOffset, int yOffset)
    {
        int minX = -halfLength + xOffset;
        int maxX = halfLength + xOffset;
        int minY = -halfLength + yOffset;
        int maxY = halfLength + yOffset;

        return (x >= minX && x <= maxX) && (y >= minY && y <= maxY);
    }

    void tick() override
    {
  

        // Clear LEDs
        FastLED.clear();

        // half rotation
        int biggerThanPi = angle < PI ? 1 : -1;
        int middle = floor(numLeds / 4.0f);
        for (int i = -middle; i < middle; i++)
        {
            int cartesianX = polarToCartesianX(angle, i);
            int cartesianY = polarToCartesianY(angle, i);

            if (intersectSquare(cartesianX, cartesianY, 3, 6, 6))
            {
                mutateBothSides(numLeds, middle + i, ColorFromPalette(currentPalette, angle, 125, currentBlending));
            }
            else if (intersectSquare(cartesianX, cartesianY, 3, -3, -6))
            {
                mutateBothSides(numLeds, middle + i, ColorFromPalette(currentPalette, angle + 25, 80, currentBlending));
            }
            else if (intersectSquare(cartesianX, cartesianY, 3, -6, 7))
            {
                mutateBothSides(numLeds, middle + i, ColorFromPalette(currentPalette, angle + 99, 90, currentBlending));
            }
            else
            {
                mutateBothSides(numLeds, middle + i, CRGB::Black);
            }
        }

        // Update angle for next frame
        // Half rotations with turning back
        if (!tilt)
        {
            angle += 2 * PI / timing.getFrameRate();
        }
        else
        {
            angle -= 2 * PI / timing.getFrameRate();
        }

        if (angle >= PI)
        {
            tilt = true;
        }
        else if (angle <= 0)
        {
            tilt = false;
        }

        /*
        Full rotation
        angle += 2 * PI / frameRate;
        if (angle >= 2 * PI)
        {
            angle = 0;
        }
        */
        FastLED.show();
        ChangePalettePeriodically();
    }

    void ChangePalettePeriodically()
    {
        uint8_t secondHand = (millis() / 1000) % 60;
        static uint8_t lastSecond = 99;

        if (lastSecond != secondHand)
        {
            lastSecond = secondHand;
            if (secondHand == 0)
            {
                currentPalette = RainbowColors_p;
                currentBlending = LINEARBLEND;
            }
            if (secondHand == 10)
            {
                currentPalette = RainbowStripeColors_p;
                currentBlending = NOBLEND;
            }
            if (secondHand == 15)
            {
                currentPalette = RainbowStripeColors_p;
                currentBlending = LINEARBLEND;
            }
            if (secondHand == 20)
            {
                SetupPurpleAndGreenPalette();
                currentBlending = LINEARBLEND;
            }
            if (secondHand == 25)
            {
                SetupTotallyRandomPalette();
                currentBlending = LINEARBLEND;
            }
            if (secondHand == 30)
            {
                SetupBlackAndWhiteStripedPalette();
                currentBlending = NOBLEND;
            }
            if (secondHand == 35)
            {
                SetupBlackAndWhiteStripedPalette();
                currentBlending = LINEARBLEND;
            }
            if (secondHand == 40)
            {
                currentPalette = CloudColors_p;
                currentBlending = LINEARBLEND;
            }
            if (secondHand == 45)
            {
                currentPalette = PartyColors_p;
                currentBlending = LINEARBLEND;
            }
            if (secondHand == 50)
            {
                currentPalette = myRedWhiteBluePalette_p;
                currentBlending = NOBLEND;
            }
            if (secondHand == 55)
            {
                currentPalette = myRedWhiteBluePalette_p;
                currentBlending = LINEARBLEND;
            }
        }
    }
    // This function fills the palette with totally random colors.
    void SetupTotallyRandomPalette()
    {
        for (int i = 0; i < 16; ++i)
        {
            currentPalette[i] = CHSV(random8(), 255, random8());
        }
    }

    // This function sets up a palette of black and white stripes,
    // using code.  Since the palette is effectively an array of
    // sixteen CRGB colors, the various fill_* functions can be used
    // to set them up.
    void SetupBlackAndWhiteStripedPalette()
    {
        // 'black out' all 16 palette entries...
        fill_solid(currentPalette, 16, CRGB::Black);
        // and set every fourth one to white.
        currentPalette[0] = CRGB::White;
        currentPalette[4] = CRGB::White;
        currentPalette[8] = CRGB::White;
        currentPalette[12] = CRGB::White;
    }

    // This function sets up a palette of purple and green stripes.
    void SetupPurpleAndGreenPalette()
    {
        CRGB purple = CHSV(HUE_PURPLE, 255, 255);
        CRGB green = CHSV(HUE_GREEN, 255, 255);
        CRGB black = CRGB::Black;

        currentPalette = CRGBPalette16(
            green, green, black, black,
            purple, purple, black, black,
            green, green, black, black,
            purple, purple, black, black);
    }

    // This example shows how to set up a static color palette
    // which is stored in PROGMEM (flash), which is almost always more
    // plentiful than RAM.  A static PROGMEM palette like this
    // takes up 64 bytes of flash.
    const TProgmemPalette16 myRedWhiteBluePalette_p PROGMEM =
        {
            CRGB::Red,
            CRGB::Gray, // 'white' is too bright compared to red and blue
            CRGB::Blue,
            CRGB::Black,

            CRGB::Red,
            CRGB::Gray,
            CRGB::Blue,
            CRGB::Black,

            CRGB::Red,
            CRGB::Red,
            CRGB::Gray,
            CRGB::Gray,
            CRGB::Blue,
            CRGB::Blue,
            CRGB::Black,
            CRGB::Black};
};
#endif