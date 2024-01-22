

#ifndef CHARACTERISTIC_CALLBACKS_H
#define CHARACTERISTIC_CALLBACKS_H

#include <BLECharacteristic.h>
#include "BLEController.h"

class CharacteristicCallbacks : public BLECharacteristicCallbacks
{
public:
    CharacteristicCallbacks(BLEController *controller);

    void onWrite(BLECharacteristic *pCharacteristic);

private:
    BLEController *bleController;
};

#endif // CHARACTERISTIC_CALLBACKS_H
