#pragma once

#include <memory> // For std::unique_ptr
#include <OneButton.h>
#include <TaskSchedulerDeclarations.h>
#include <EventManager.h>
#include "../MiracoliState.h"
#include "../animation/Animation.h"

#ifndef ButtonService_h
#define ButtonService_h

void invokePowerOff();
void invokeNext();
void invokePrevious();
void invokeEvent();

class ButtonService : public EventListener
{
private:
    MiracoliState &_state;
    OneButton _mainButton;
    OneButton _meshButton;
    OneButton _modeButton;

    virtual void operator()(int eventCode, int eventParam);

public:
    ~ButtonService() = default;
    void init();
    void tick();
    void next();
    void previous();
    void powerOff();
    void toggleEvent();

private: // singleton
    // Private constructor to prevent external instantiation
    ButtonService(int pinMain, int pinMode, int pinMesh, MiracoliState &state);

    // Delete copy constructor and assignment operator to prevent copying
    ButtonService(const ButtonService &) = delete;
    ButtonService &operator=(const ButtonService &) = delete;

    static std::unique_ptr<ButtonService> instance_; // Smart pointer for the instance
public:
    // Function to get the singleton instance
    static ButtonService &getInstance(int pinMain, int pinMode, int pinMesh, MiracoliState &state)
    {
        // Create the instance if it doesn't exist
        if (!instance_)
        {
            instance_ = std::unique_ptr<ButtonService>(new ButtonService(pinMain, pinMode, pinMesh, state));
        }
        return *instance_;
    }

    static ButtonService &getInstance()
    {
        return *instance_;
    }
};

#endif