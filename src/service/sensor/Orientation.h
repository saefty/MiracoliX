#pragma once

#include <Arduino.h>
#include <Adafruit_BNO055.h>
#include <EEPROM.h>
#include "../MiracoliState.h"

#ifndef Orientation_h
#define Orientation_h

class Orientation : public EventListener
{
private:
    MiracoliState &_state;
    Adafruit_BNO055 _bno;
    int _lastCalibrationStatus = 0;
    bool enabled = false;

    virtual void operator()(int eventCode, int eventParam);
public:
    Orientation(MiracoliState &state);
    ~Orientation();
    void init();
    void tick();

    void storeCalibrationData();
    void displayCalibrationData();
    void updateOrientation();
};

#endif