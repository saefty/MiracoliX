#pragma once
#include <Arduino.h>
#include <EventManager.h>
#include "Timing.h"
#include "FastLED.h"

#ifndef Animation_h
#define Animation_h

class Animation : public EventListener
{
protected:
    Animation(EventManager &eventManager, CRGB leds[], int numLeds, int frameRate) : eventManager(eventManager), leds(leds), numLeds(numLeds), timing(TimingHelper(frameRate)) {}
    CRGB *leds;
    EventManager &eventManager;
    TimingHelper timing;
    int numLeds;

public:
    virtual void init()
    {
        eventManager.addListener(EventManager::kEventUser0, &(*this));

        FastLED.clear();
        FastLED.show();
    };
    virtual void stop()
    {
        eventManager.removeListener(EventManager::kEventUser0, &(*this));
    };
    virtual void tick() = 0;
    virtual void operator()(int eventCode, int eventParam)
    {
        Serial.println("Animation event");
        // Do something with the event
    };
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
#endif