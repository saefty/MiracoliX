#pragma once

#include "FastLED.h"

#ifndef Timing_h
#define Timing_h
class TimingHelper
{
private:
    unsigned long lastUpdate;
    unsigned long frameInterval;
    unsigned long frameRate;

public:
    TimingHelper(unsigned long frameRate) : frameRate(frameRate)
    {
        setFrameRate(frameRate);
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

    long getFrameInterval()
    {
        return frameInterval;
    }

    long getFrameRate()
    {
        return frameRate;
    }

    void setFrameRate(long frameRate)
    {
        this->frameRate = frameRate;
        frameInterval = 1000 / frameRate;
    }


    void setFrameInterval(long frameInterval)
    {
        this->frameInterval = frameInterval;
        frameRate = 1000 / frameInterval;
    }
};
#endif
