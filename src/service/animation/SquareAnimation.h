#pragma once
#include "Animation.h"
#include "../MiracoliState.h"

#ifndef Square_h
#define Square_h

struct Sphere
{
    sensors_vec_t center;
    double radius;
};

struct Cube
{
    sensors_vec_t minPoint; // The minimum point (bottom-left-back corner)
    sensors_vec_t maxPoint; // The maximum point (top-right-front corner)
};

class SquareRotationAnimation : public Animation
{
private:
    double angle;
    double roation = 0.0;
    bool tilt = false;
    TBlendType currentBlending = LINEARBLEND;
    CRGBPalette16 currentPalette = RainbowColors_p;

public:
    SquareRotationAnimation(MiracoliState &state, int numLeds, int frameRate)
        : Animation(state, numLeds, frameRate), angle(0) {}

    virtual void operator()(int eventCode, int eventParam) override
    {
        Serial.println("Animation event");
        SetupTotallyRandomPalette();
        // Do something with the event
    };
    int polarToCartesianX(float theta, float phi, int radius)
    {
        return radius * cos(theta) * sin(phi);
    }

    int polarToCartesianY(float theta, float phi, int radius)
    {
        return radius * sin(theta) * sin(phi);
    }

    int polarToCartesianZ(float phi, int radius)
    {
        return radius * cos(phi);
    }

    bool intersectSquare(int x, int y, int halfLength, int xOffset, int yOffset)
    {
        int minX = -halfLength + xOffset;
        int maxX = halfLength + xOffset;
        int minY = -halfLength + yOffset;
        int maxY = halfLength + yOffset;

        return ((x >= minX) && (x <= maxX)) &&
               ((y >= minY) && (y <= maxY));
    }
    bool doesIntersectSphere(const sensors_vec_t &point, const Sphere &sphere)
    {
        double distanceSquared = (point.x - sphere.center.x) * (point.x - sphere.center.x) +
                                 (point.y - sphere.center.y) * (point.y - sphere.center.y) +
                                 (point.z - sphere.center.z) * (point.z - sphere.center.z);

        return distanceSquared <= (sphere.radius * sphere.radius);
    }

    bool doesIntersectCube(const sensors_vec_t &point, const Cube &cube)
    {
        return (point.x >= cube.minPoint.x && point.x <= cube.maxPoint.x &&
                point.y >= cube.minPoint.y && point.y <= cube.maxPoint.y &&
                point.z >= cube.minPoint.z && point.z <= cube.maxPoint.z);
    }

    void tick() override
    {

        FastLED.setBrightness(150);
        if (!timing.shouldUpdate())
        {
            return;
        }

        // Clear LEDs
        FastLED.clear();

        // half rotation

        sensors_vec_t euler = state.orientation;
        int middle = floor(numLeds / 4.0f);
        for (int i = -middle; i < middle; i++)
        {
            float cartesianX = polarToCartesianX(euler.x * PI / 180, euler.z * PI / 180, i);
            float cartesianY = polarToCartesianY(euler.y * PI / 180, euler.z * PI / 180, i);
            float cartesianZ = polarToCartesianZ(euler.z * PI / 180, i);

            if (doesIntersectSphere({cartesianX, cartesianY, cartesianZ}, {{6, 0, 0}, 2.0f}))
            {
                mutateBothSides(numLeds, middle + i, CRGB::Green);
            }
            else if (doesIntersectSphere({cartesianX, cartesianY, cartesianZ}, {{0, 0, 6}, 2.0f}))
            {
                mutateBothSides(numLeds, middle + i, CRGB::Blue);
            }
            else if (doesIntersectCube({cartesianX, cartesianY, cartesianZ}, {{-9, -8, -8}, {-1, -1, -1}}))
            {
                mutateBothSides(numLeds, middle + i, CRGB::Red);
            }
            else
            {
                mutateBothSides(numLeds, middle + i, CRGB::Black);
            }

            /*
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
            */
        }
        FastLED.show();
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