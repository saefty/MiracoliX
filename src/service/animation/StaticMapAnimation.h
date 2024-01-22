#pragma once
#include "Animation.h"
#include "../MiracoliState.h"

#ifndef StaticMapAnimation_h
#define StaticMapAnimation_h

enum MapType
{
    MESH,
    MANDELBULB
};

class StaticMapAnimation : public Animation
{
private:
    double angle;
    double roation = 0.0;
    bool tilt = false;
    TBlendType currentBlending = LINEARBLEND;
    CRGBPalette16 currentPalette;
    CRGB matrix[40][40][40];

public:
    StaticMapAnimation(MiracoliState &state, MapType type, int numLeds, int frameRate, CRGBPalette16 currentPalette = RainbowColors_p)
        : Animation(state, numLeds, frameRate), angle(0), currentPalette(currentPalette)
    {

        switch (type)
        {
        case MESH:
            mesh();
            break;
        case MANDELBULB:
            mandelbulb();
            break;
        default:
            break;
        }
        Serial.printf("sizeof(matrix):  %d", sizeof(matrix));
    }

    void mesh()
    {
        for (int z = 0; z < 40; z++)
        {
            for (int y = 0; y < 40; y++)
            {
                for (int x = 0; x < 40; x++)
                {
                    // Calculate plasma value using sinusoidal functions
                    byte value = sin8(x * 4) + sin8(y * 4 + z * 4) + sin8(x * 4 + y * 4 + z * 4) / 8;
                    // Determine if the current LED is on the diagonal grid
                    int gridSpacing = 5;
                    bool onGrid = ((x + y + z) % gridSpacing == 0);
                    // Map plasma value to CRGB color
                    CRGB color = CHSV(value, 255, 255);

                    matrix[x][y][z] = color;
                    if (onGrid)
                    {
                        matrix[x][y][z] = color;
                    }
                    else
                    {
                        matrix[x][y][z] = CRGB::Black;
                    }
                }
            }
        }
    }

    void mandelbulb()
    {
        int vortexSize = 10; // Size of the vortex
        int centerX = 40 / 2;
        int centerY = 40 / 2;
        int centerZ = 40 / 2;

        float rotationSpeed = 0.001; // Adjust this to control rotation speed
        float angle = rotationSpeed * millis();

        for (int z = 0; z < 40; z++)
        {
            for (int y = 0; y < 40; y++)
            {
                for (int x = 0; x < 40; x++)
                {
                    // Calculate rotated coordinates
                    float dx = x - centerX;
                    float dy = y - centerY;
                    float dz = z - centerZ;
                    float rotatedX = dx * cos(angle) - dz * sin(angle);
                    float rotatedZ = dx * sin(angle) + dz * cos(angle);

                    // Calculate distance from the rotated center of the vortex
                    float distance = sqrt(rotatedX * rotatedX + dy * dy + rotatedZ * rotatedZ);

                    // Map distance to a color index (0 to vortexSize-1)
                    int colorIndex = int((distance / float(vortexSize)) * 255) % vortexSize;

                    // Calculate plasma value using sinusoidal functions
                    byte value = sin8(rotatedX * 4) + sin8(y * 4 + z * 4) + sin8(rotatedX * 4 + y * 4 + z * 4) / 8;

                    // Map plasma value to CRGB color
                    CRGB color = ColorFromPalette(currentPalette, value);
                    
                    // Set the vortex colors
                    if (colorIndex < vortexSize)
                    {
                        matrix[x][y][z] = color;
                    }
                    else
                    {
                        matrix[x][y][z] = CRGB::Black;
                    }
                }
            }
        }
    }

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

    void tick() override
    {

        if (!timing.shouldUpdate())
        {
            return;
        }

        // Clear LEDs
        FastLED.clear();

        // half rotation

        sensors_vec_t euler = state.orientation;
        int middle = floor(numLeds / 2.0f);
        for (int i = 0; i < middle; i++)
        {
            int cartesianX = polarToCartesianX(euler.x * PI / 180, euler.z * PI / 180, i);
            int cartesianY = polarToCartesianY(euler.y * PI / 180, euler.z * PI / 180, i);
            int cartesianZ = polarToCartesianZ(euler.z * PI / 180, i);
            int limitedX = abs(cartesianX) % 39;
            int limitedY = abs(cartesianY) % 39;
            int limitedZ = abs(cartesianZ) % 39;
            CRGB clr = matrix[limitedY][limitedX][limitedZ];
            mutateBothSides(numLeds, i, clr);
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