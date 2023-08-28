#pragma once
#include <Preferences.h>
#include <vector>
#include <atomic>
#include <Adafruit_Sensor.h>
#include <EventManager.h>
#include <FastLED.h>

#ifndef MiracoliState_h
#define MiracoliState_h

class Animation;
class MiracoliState
{
public:
    EventManager gEM;
    Preferences pref;
    sensors_vec_t orientation;
    sensors_vec_t acceleration;
    Animation *currentAnimation;
    std::atomic<int> currentAnimationIndex;
    std::vector<Animation *> *animations;
    CRGB *leds = nullptr;
    MiracoliState() : currentAnimationIndex(0), currentAnimation(), orientation(), acceleration() {
    }
    void init(std::vector<Animation *> *animations, CRGB *leds)
    {
        this->animations = animations;
        this->leds = leds;
        pref.begin("miracoli", false);
        Serial.printf("Current animation index: %d\n", pref.getInt("index", 0));
        this->currentAnimationIndex.exchange(std::min(pref.getInt("index", 0), static_cast<int>(animations->size()) - 1));
        this->currentAnimationIndex.exchange(0);

        this->currentAnimation = animations->at(this->currentAnimationIndex.load());
        pref.end();
    }
    MiracoliState(const MiracoliState &) = delete;
};

#endif