#pragma once

#include "FastLED.h"

#ifndef Animation_h
#define Animation_h
class TimingHelper
{
private:
    unsigned long lastUpdate;
    unsigned long frameInterval;

public:
    TimingHelper(unsigned long frameRate)
    {
        frameInterval = 1000 / frameRate;
        lastUpdate = 0;
    }

    bool shouldUpdate()
    {
        unsigned long currentTime = millis();
        if (currentTime - lastUpdate >= frameInterval)
        {
            lastUpdate = currentTime;
            return true;
        }
        return false;
    }
};

class Animation
{
protected:
    CRGB *leds;

public:
    virtual void init()
    {
        FastLED.clear();
        FastLED.show();
    };
    virtual void tick() = 0;
    static int oppositeIndexB(int numLeds, int sideAIndex)
    {
        return numLeds - 1 - sideAIndex;
    }
    virtual void mutateBothSides(int numLeds, int sideAIndex, CRGB color)
    {
        int halfLength = floor(numLeds / 2.0f);
        int oppositeIndexB = Animation::oppositeIndexB(numLeds, sideAIndex);

        // Apply mutations to side A and side B
        leds[sideAIndex] = leds[oppositeIndexB] = color;
    }
};

class RainbowAnimation : public Animation
{
private:
    TimingHelper timing;
    CRGB *leds;
    int numLeds;
    int hue;
    int hueIncrement;

public:
    RainbowAnimation(TimingHelper timing, CRGB *leds, int numLeds, int hueIncrement) : timing(timing), leds(leds), numLeds(numLeds), hue(0), hueIncrement(hueIncrement) {}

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

class BlinkAnimation : public Animation
{
private:
    CRGB *leds;
    int numLeds;
    CRGB colorOn;
    CRGB colorOff;
    unsigned long onTime;
    unsigned long offTime;
    unsigned long lastUpdateTime;
    bool isOn;

public:
    BlinkAnimation(CRGB *leds, int numLeds, CRGB colorOn, CRGB colorOff, unsigned long onTime, unsigned long offTime)
        : leds(leds), numLeds(numLeds), colorOn(colorOn), colorOff(colorOff), onTime(onTime), offTime(offTime), lastUpdateTime(0), isOn(false) {}

    void tick() override
    {
        unsigned long currentTime = millis();

        if (isOn && currentTime - lastUpdateTime >= onTime)
        {
            isOn = false;
            lastUpdateTime = currentTime;
            fill_solid(leds, numLeds, colorOff);
            FastLED.show();
        }
        else if (!isOn && currentTime - lastUpdateTime >= offTime)
        {
            isOn = true;
            lastUpdateTime = currentTime;
            fill_solid(leds, numLeds, colorOn);
            FastLED.show();
        }
    }
};

class FireAnimation : public Animation
{
private:
    TimingHelper timing;
    CRGB *leds;
    int numLeds;
    uint8_t cooling = 55;
    uint8_t sparking = 180;
    CRGBPalette16 currentPalette;
    int moveSpeed;
    bool direction;

public:
    FireAnimation(TimingHelper timing, CRGB *leds, int numLeds, CRGBPalette16 firePalette, int moveSpeed = 1)
        : timing(timing), leds(leds), numLeds(numLeds), currentPalette(firePalette), moveSpeed(moveSpeed), direction(moveSpeed > 0) {}

    void tick() override
    {
        if (!timing.shouldUpdate())
        {
            return;
        }

        int middle = floor(numLeds / 4.0f);

        // Cool down every cycle
        for (int i = -middle; i < middle; i++)
        {
            leds[middle + i].fadeToBlackBy(cooling);
            leds[oppositeIndexB(numLeds, middle + i)].fadeToBlackBy(cooling);
        }

        // Sparking effect
        if (random8() < sparking)
        {
            int spark = random16(numLeds);
            leds[spark] = ColorFromPalette(currentPalette, random8(), 255, NOBLEND);
            leds[oppositeIndexB(numLeds, spark)] = ColorFromPalette(currentPalette, random8(), 255, NOBLEND);
        }

        // Move the fire effect from the middle to the end
        if (moveSpeed > 0)
            for (int i = 0; i < middle - 1; i++)
            {

                leds[middle + i] = leds[middle + i + moveSpeed];
                leds[middle - i] = leds[middle + i - moveSpeed];

                leds[oppositeIndexB(numLeds, middle + i)] = leds[oppositeIndexB(numLeds, middle + i + moveSpeed)];
                leds[oppositeIndexB(numLeds, middle - i)] = leds[oppositeIndexB(numLeds, middle + i - moveSpeed)];
            }
        else
        {
            for (int i = middle; i > 1; i--)
            {
                leds[middle - i] = leds[middle + i + abs(moveSpeed)];
                leds[middle + i] = leds[middle + i - abs(moveSpeed)];

                leds[oppositeIndexB(numLeds, middle - i)] = leds[oppositeIndexB(numLeds, middle + i + abs(moveSpeed))];
                leds[oppositeIndexB(numLeds, middle + i)] = leds[oppositeIndexB(numLeds, middle + i - abs(moveSpeed))];
            }
        }

        FastLED.show();
    }
};

class SquareRotationAnimation : public Animation
{
private:
    CRGB *leds;
    int numLeds;
    int frameRate;
    float angle;
    bool tilt = false;
    TimingHelper timingHelper;
    TBlendType currentBlending = LINEARBLEND;
    CRGBPalette16 currentPalette = RainbowColors_p;

public:
    SquareRotationAnimation(CRGB *leds, int numLeds, int frameRate)
        : leds(leds), numLeds(numLeds), frameRate(frameRate), angle(0), timingHelper(TimingHelper(frameRate)) {}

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
        if (!timingHelper.shouldUpdate())
        {
            return;
        }

        // Clear LEDs
        FastLED.clear();
        FastLED.show();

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
            angle += 2 * PI / frameRate;
        }
        else
        {
            angle -= 2 * PI / frameRate;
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