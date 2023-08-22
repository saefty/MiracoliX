#pragma once

#include <memory> // For std::unique_ptr
#include "config.h"
#include <OneButton.h>
#include <TaskSchedulerDeclarations.h>
#include "../state.h"

#ifndef ButtonService_h
#define ButtonService_h


void invokePowerOff();
void invokeToggleState();

class ButtonService
{
private:
    MiracoliState &_state;
    OneButton _mainButton;
    OneButton _meshButton;
    OneButton _modeButton;

public:
    ~ButtonService() = default;
    void init();
    void tick();
    void next();
    void powerOff();
    // singleton
private:
    // Private constructor to prevent external instantiation
    ButtonService(int pinMain, int pinMesh, int pinMode, MiracoliState &state);

    // Delete copy constructor and assignment operator to prevent copying
    ButtonService(const ButtonService&) = delete;
    ButtonService& operator=(const ButtonService&) = delete;

    static std::unique_ptr<ButtonService> instance_; // Smart pointer for the instance
public:
   // Function to get the singleton instance
    static ButtonService& getInstance(int pinMain, int pinMesh, int pinMode, MiracoliState &state) {
        // Create the instance if it doesn't exist
        if (!instance_) {
            instance_ = std::unique_ptr<ButtonService>(new ButtonService(pinMain, pinMesh, pinMode, state));
        }
        return *instance_;
    }

    static ButtonService& getInstance() {
        return *instance_;
    }
};

#endif