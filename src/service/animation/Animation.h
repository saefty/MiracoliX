#pragma once
#include <Arduino.h>
#include <Adafruit_Sensor.h>
#include "Timing.h"
#include "FastLED.h"
#include "../MiracoliState.h"

#ifndef Animation_h
#define Animation_h

class Animation : public EventListener
{
protected:
    Animation(MiracoliState &state, int numLeds, int frameRate) : state(state), numLeds(numLeds), timing(TimingHelper(frameRate)) {}
    MiracoliState &state;
    TimingHelper timing;
    int numLeds;

public:
    virtual void init()
    {
        state.gEM.addListener(EventManager::kEventUser0, &(*this));
        FastLED.clear();
        FastLED.show();
    };
    virtual void stop()
    {
        state.gEM.removeListener(EventManager::kEventUser0, &(*this));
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
        state.leds[sideAIndex] = state.leds[oppositeIndexB] = color;
    }

    virtual float syncAcceleration(long minInterval = 10, float scaleAcceleration = 2)
    {
        float acceleration = sqrt(state.acceleration.x * state.acceleration.x +
                                  state.acceleration.y * state.acceleration.y +
                                  state.acceleration.z * state.acceleration.z) * scaleAcceleration;

        // Calculate animation interval based on acceleration
        unsigned long animationInterval = max(map(acceleration, 0, 40, 70, 20), minInterval); // Adjust the mapping as needed
        timing.setFrameInterval(animationInterval);
        return acceleration;
    }

    // Rotate a vector around the x-axis
    sensors_vec_t rotateX(const sensors_vec_t &v, double angle)
    {
        double sinA = std::sin(angle);
        double cosA = std::cos(angle);
        sensors_vec_t result;
        result.x = v.x;
        result.y = v.y * cosA - v.z * sinA;
        result.z = v.y * sinA + v.z * cosA;
        return result;
    }

    // Rotate a vector around the y-axis
    sensors_vec_t rotateY(const sensors_vec_t &v, double angle)
    {
        double sinA = std::sin(angle);
        double cosA = std::cos(angle);
        sensors_vec_t result;
        result.x = v.x * cosA + v.z * sinA;
        result.y = v.y;
        result.z = -v.x * sinA + v.z * cosA;
        return result;
    }

    // Rotate a vector around the z-axis
    sensors_vec_t rotateZ(const sensors_vec_t &v, double angle)
    {
        double sinA = std::sin(angle);
        double cosA = std::cos(angle);
        sensors_vec_t result;
        result.x = v.x * cosA - v.y * sinA;
        result.y = v.x * sinA + v.y * cosA;
        result.z = v.z;
        return result;
    }

    // Rotate a vector using Euler angles (yaw, pitch, roll)
    sensors_vec_t rotateEulerAngles(const sensors_vec_t &v, const sensors_vec_t &angles)
    {
        sensors_vec_t rotated = rotateZ(v, angles.z);
        rotated = rotateY(rotated, angles.y);
        rotated = rotateX(rotated, angles.x);
        return rotated;
    }
};
#endif