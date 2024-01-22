#include "BLEController.h"
#include "CharacteristicCallbacks.h"

BLEController::BLEController(MiracoliState &state) : state(state), bleConnected(false)
{

    state.gEM.addListener(1337, this);
    // Initialize ESP or perform any necessary setup here
}

void BLEController::beginBLE()
{

    char ssid[23];
    snprintf(ssid, 23, "%llX", ESP.getEfuseMac());
    BLEDevice::init((String("MiracoliOS-") + String(ssid)).c_str());
    esp_ble_tx_power_set(ESP_BLE_PWR_TYPE_DEFAULT, ESP_PWR_LVL_N0); 
    esp_ble_tx_power_set(ESP_BLE_PWR_TYPE_ADV, ESP_PWR_LVL_N0);
    esp_ble_tx_power_set(ESP_BLE_PWR_TYPE_SCAN, ESP_PWR_LVL_N0);
    esp_ble_tx_power_set(ESP_BLE_PWR_TYPE_CONN_HDL0, ESP_PWR_LVL_N0);
    setupBLEServer();
    setupBatteryService();
}

void BLEController::endBLE()
{
    BLEDevice::deinit();
}

bool BLEController::isBLEConnected() const
{
    return bleConnected;
}

void BLEController::setState(int cmd)
{
    switch (cmd)
    {
    case 0:
        state.gEM.queueEvent(EventManager::kEventAnalog0, 0);
        break;
    case 1:
        state.gEM.queueEvent(EventManager::kEventAnalog1, 0);
        break;
    case 2:
        state.gEM.queueEvent(EventManager::kEventAnalog2, 0);
        break;
    case 3:
        state.gEM.queueEvent(EventManager::kEventAnalog3, 0);
        break;
    case 4:
        state.gEM.queueEvent(EventManager::kEventAnalog4, 0);
        break;
    case 5:
        state.gEM.queueEvent(EventManager::kEventAnalog5, 0);
        break;
    default:
        break;
    }
}

void BLEController::setupBLEServer()
{
    pServer = BLEDevice::createServer();
    pService = pServer->createService(BLE_UUID_SERVICE);

    pCharacteristic = pService->createCharacteristic(
        BLE_UUID_CHARACTERISTIC,
        BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE);

    pCharacteristic->setCallbacks(new CharacteristicCallbacks(this));

    battery = pService->createCharacteristic(
        BLE_UUID_BAT,
        BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_NOTIFY);
    pService->start();

    BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
    pAdvertising->addServiceUUID(BLE_UUID_SERVICE);
    pAdvertising->start();
}

void BLEController::setupBatteryService()
{
    this->pService->addCharacteristic(battery);
}

void BLEController::operator()(int eventCode, int eventParam)
{
    if (eventCode == 1337)
    {
        static char bat[6];
        dtostrf(eventParam, 6, 2, bat);

        battery->setValue(bat);
        battery->notify();
    }
}
