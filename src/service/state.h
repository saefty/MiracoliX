#pragma once
#include <Preferences.h>
#include <vector>
#include <atomic>

#include "animation/framework/AnimationDeclarations.h"

#ifndef state_h
#define state_h

#define NUM_LEDS 35 * 2
#define LED_OFFSET = 2
#define LENGTH = 20

struct MiracoliState
{
    EventManager gEM;
    Preferences pref;
    Animation *currentAnimation;
    std::atomic<int> currentAnimationIndex;
    std::vector<Animation *> animations{
        new SquareRotationAnimation(gEM, strip, NUM_LEDS, 560),
        new FireAnimation(gEM, strip, NUM_LEDS, 30, CRGBPalette16(CRGB::Blue, CRGB::Purple, CRGB::Black)),
        new FireAnimation(gEM, strip, NUM_LEDS, 30, CRGBPalette16(CRGB::Blue, CRGB::Purple, CRGB::Black), -1),
        new FireAnimation(gEM, strip, NUM_LEDS, 30, HeatColors_p),
        new FireAnimation(gEM, strip, NUM_LEDS, 30, HeatColors_p, -1),
        new FireAnimation(gEM, strip, NUM_LEDS, 30, RainbowColors_p),
        new FireAnimation(gEM, strip, NUM_LEDS, 30, RainbowColors_p, -1),
        new FireAnimation(gEM, strip, NUM_LEDS, 30, LavaColors_p),
        new FireAnimation(gEM, strip, NUM_LEDS, 30, LavaColors_p, -1),
        new RainbowAnimation(gEM, strip, NUM_LEDS, 30, 5),
        new BlinkAnimation(gEM, strip, 30, NUM_LEDS, CRGB::Red, CRGB::Black, 500, 500),
        new RainbowAnimation(gEM, strip, NUM_LEDS, 30, 2),
        new BlinkAnimation(gEM, strip, NUM_LEDS, 1, CRGB::Blue, CRGB::Black, 100, 200)};
    CRGB strip[NUM_LEDS];

public:
    MiracoliState() : currentAnimationIndex(0), currentAnimation() {}
     void init()
    {
        pref.begin("miracoli", false);
        Serial.printf("Current animation index: %d\n", pref.getInt("index", 0));
        this->currentAnimationIndex.exchange(std::min(pref.getInt("index", 0), static_cast<int>(animations.size()) - 1));
        this->currentAnimation = this->animations[this->currentAnimationIndex.load()];
        this->currentAnimation->init();
        pref.end();
    }
    MiracoliState(const MiracoliState &) = delete;
};

#endif