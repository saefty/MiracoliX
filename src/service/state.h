#pragma once

#include <vector>
#include <atomic>
#include "animation/framework/animation.h"

#ifndef state_h
#define state_h

#define NUM_LEDS 35 * 2
#define LED_OFFSET = 2
#define LENGTH = 20

typedef enum
{
    MODE_OFF, // set LED "OFF".
    MODE_ON,  // set LED "ON"
    RED,
    GREEN
} COLOR_MODE;

struct MiracoliState
{
    COLOR_MODE mode;
    Animation *currentAnimation;
    std::atomic<int> currentAnimationIndex;
    std::vector<Animation *> animations;
    CRGB strip[NUM_LEDS];

public:
    MiracoliState(COLOR_MODE mode) : mode(mode), currentAnimationIndex(0)
    {
        this->animations.push_back(new SquareRotationAnimation(strip, NUM_LEDS, 120));
        this->animations.push_back(new FireAnimation(TimingHelper(20), strip, NUM_LEDS, CRGBPalette16(CRGB::Blue, CRGB::Purple, CRGB::Black)));
        this->animations.push_back(new FireAnimation(TimingHelper(25), strip, NUM_LEDS, CRGBPalette16(CRGB::Blue, CRGB::Purple, CRGB::Black), -1));
        this->animations.push_back(new FireAnimation(TimingHelper(25), strip, NUM_LEDS, HeatColors_p));
        this->animations.push_back(new FireAnimation(TimingHelper(25), strip, NUM_LEDS, HeatColors_p, -1));
        this->animations.push_back(new FireAnimation(TimingHelper(18), strip, NUM_LEDS, RainbowColors_p));
        this->animations.push_back(new FireAnimation(TimingHelper(18), strip, NUM_LEDS, RainbowColors_p, -1));
        this->animations.push_back(new FireAnimation(TimingHelper(18), strip, NUM_LEDS, LavaColors_p));
        this->animations.push_back(new FireAnimation(TimingHelper(18), strip, NUM_LEDS, LavaColors_p, -1));

        this->animations.push_back(new RainbowAnimation(TimingHelper(30), strip, NUM_LEDS, 5));
        this->animations.push_back(new BlinkAnimation(strip, NUM_LEDS, CRGB::Red, CRGB::Black, 500, 500));
        this->animations.push_back(new RainbowAnimation(TimingHelper(40), strip, NUM_LEDS, 2));
        this->animations.push_back(new BlinkAnimation(strip, NUM_LEDS, CRGB::Green, CRGB::Black, 250, 500));
        this->animations.push_back(new BlinkAnimation(strip, NUM_LEDS, CRGB::Blue, CRGB::Black, 100, 200));

        this->currentAnimation = this->animations[currentAnimationIndex.load()];
    }
    MiracoliState(const MiracoliState &) = delete;
};

#endif