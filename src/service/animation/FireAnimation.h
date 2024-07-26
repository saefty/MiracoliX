#pragma once
#include "Animation.h"
#include "../MiracoliState.h"

#ifndef Fire_h
#define Fire_h

class FireAnimation : public Animation
{
private:
    uint8_t cooling = 20;
    uint8_t sparking = 180;
    CRGBPalette16 currentPalette;
    int moveSpeed;
    bool direction;

    unsigned long explodeUntil = 0;

public:
    FireAnimation(MiracoliState &state, CRGBPalette16 firePalette, int moveSpeed = 1, int frameRate = 30)
        : Animation(state, frameRate), currentPalette(firePalette), moveSpeed(moveSpeed), direction(moveSpeed > 0) {}

    virtual void operator()(int eventCode, int eventParam) override
    {
        long rate = timing.getFrameRate();
        if (explodeUntil == 0)
        {
            Serial.println("Start Animation event");
            explodeUntil = millis() + 10000;
            Serial.println("Animation event");
            sparking = sparking * 2;
            cooling = cooling / 2;
            state.gEM.queueEvent(EventManager::kEventUser0, 0);
        }
        else if (explodeUntil < millis())
        {
            Serial.println("Stop Animation event");
            explodeUntil = 0;
            sparking = sparking / 2;
            cooling = cooling * 2;
            return;
        }
        else if (explodeUntil > millis())
        {
            Serial.println("Retoggle Animation event");
            state.gEM.queueEvent(EventManager::kEventUser0, 0);
        }
    };
    void tick() override
    {
        float acceleration = syncAcceleration(6, 2.1);
        if (!timing.shouldUpdate())
        {
            return;
        }
        
        int middle = floor(state.numLeds / 4.0f);

        // Cool down every cycle
        for (int i = -middle; i < middle; i++)
        {
            state.leds[middle + i].fadeToBlackBy(cooling);
            state.leds[oppositeIndexB(state.numLeds, middle + i)].fadeToBlackBy(cooling);
        }

        // Sparking effect
        if (random8() < sparking + acceleration/1000.0)
        {
            int spark = random16(state.numLeds);
            state.leds[spark] = ColorFromPalette(currentPalette, random8(), 255, NOBLEND);
            state.leds[oppositeIndexB(state.numLeds, spark)] = ColorFromPalette(currentPalette, random8(), 255, NOBLEND);
        }

        // Move the fire effect from the middle to the end
        if (moveSpeed > 0)
            for (int i = 0; i < middle - 1; i++)
            {

                state.leds[middle + i] = state.leds[middle + i + moveSpeed];
                state.leds[middle - i] = state.leds[middle + i - moveSpeed];

                state.leds[oppositeIndexB(state.numLeds, middle + i)] = state.leds[oppositeIndexB(state.numLeds, middle + i + moveSpeed)];
                state.leds[oppositeIndexB(state.numLeds, middle - i)] = state.leds[oppositeIndexB(state.numLeds, middle + i - moveSpeed)];
            }
        else
        {
            for (int i = middle; i > 1; i--)
            {
                state.leds[middle - i] = state.leds[middle + i + abs(moveSpeed)];
                state.leds[middle + i] = state.leds[middle + i - abs(moveSpeed)];

                state.leds[oppositeIndexB(state.numLeds, middle - i)] = state.leds[oppositeIndexB(state.numLeds, middle + i + abs(moveSpeed))];
                state.leds[oppositeIndexB(state.numLeds, middle + i)] = state.leds[oppositeIndexB(state.numLeds, middle + i - abs(moveSpeed))];
            }
        }

        FastLED.show();
    }
};
#endif