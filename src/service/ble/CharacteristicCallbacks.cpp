
#include "CharacteristicCallbacks.h"

CharacteristicCallbacks::CharacteristicCallbacks(BLEController *controller) : bleController(controller) {}

void CharacteristicCallbacks::onWrite(BLECharacteristic *pCharacteristic)
{
    uint8_t *value = pCharacteristic->getData();

    Serial.printf("CharacteristicCallbacks::onWrite: %d\n", *value);

    if (*value > 0)
    {
        int cmd = *value;
        bleController->setState(cmd);
    }
}