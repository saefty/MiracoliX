#pragma once

#ifndef BLE_CONTROLLER_H
#define BLE_CONTROLLER_H
#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>
#include <EventManager.h>
#include "../MiracoliState.h"

#define BLE_UUID_SERVICE "810b025f-01b6-4f14-a170-899ef70557b6"
#define BLE_UUID_CHARACTERISTIC "39308725-64b5-4bb7-aab1-e5dfbde462f9"
#define BLE_UUID_BAT "8d57ca95-bb39-43f4-be2d-80acd2139d93"

class BLEController : public EventListener
{
public:
    BLEController(MiracoliState &state);

    void beginBLE();
    void endBLE();
    bool isBLEConnected() const;

    void setState(int cmd);

    virtual void operator()(int eventCode, int eventParam);

private:
    bool bleConnected;
    BLEServer *pServer;
    BLEService *pService;
    BLECharacteristic *pCharacteristic;
    BLECharacteristic *battery;

    MiracoliState &state;

    void setupBLEServer();
    void setupBatteryService();
};

#endif // BLE_CONTROLLER_H
