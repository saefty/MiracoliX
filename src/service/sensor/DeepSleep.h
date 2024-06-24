#pragma once

#include <Arduino.h>
#include <EEPROM.h>
#include <FastLED.h>
#include <EventManager.h>
#include <Adafruit_MAX1704X.h>
#include <Adafruit_LC709203F.h>

#include "driver/i2c.h"

#include "../MiracoliState.h"
#include "driver/gpio.h"

#ifndef DeepSleep_h
#define DeepSleep_h
enum DeepSleepChargingStatus
{

};
class DeepSleep : public EventListener
{
private:
    MiracoliState &_state;
    unsigned long lastUpdateTime = 0;
    float currentChargeRate = -100;
    float currentChargePercentage = 100;
    float currentCellVoltage = 100;

    Adafruit_MAX17048 maxlipo;
    Adafruit_LC709203F lc;

    // MAX17048 i2c address
    bool addr0x36 = true;
    void initBattery()
    {
        Serial.println(F("\nAdafruit Battery Monitor simple demo"));
        // if no max17048..
        if (!maxlipo.begin())
        {
            Serial.println(F("Couldnt find Adafruit MAX17048, looking for LC709203F.."));
            // if no lc709203f..
            if (!lc.begin())
            {
                Serial.println(F("Couldnt find Adafruit MAX17048 or LC709203F."));
                while (1)
                    delay(10);
            }
            // found lc709203f!
            else
            {
                addr0x36 = false;
                Serial.println(F("Found LC709203F"));
                Serial.print("Version: 0x");
                Serial.println(lc.getICversion(), HEX);
                lc.setThermistorB(3950);
                Serial.print("Thermistor B = ");
                Serial.println(lc.getThermistorB());
                lc.setPackSize(LC709203F_APA_2000MAH);
            }
            // found max17048!
        }
        else
        {
            addr0x36 = true;
            Serial.print(F("Found MAX17048"));
            Serial.print(F(" with Chip ID: 0x"));
            Serial.println(maxlipo.getChipID(), HEX);
        }
    }

    void prepare_gpio_for_sleep()
    {
        return;
        gpio_config_t io_conf;
        // Disable interrupts
        io_conf.intr_type = GPIO_INTR_DISABLE;
        // Set as output mode
        io_conf.mode = GPIO_MODE_OUTPUT;
        // Bit mask of the pins that you want to set
        io_conf.pin_bit_mask = GPIO_SEL_0 | GPIO_SEL_2 | GPIO_SEL_4; // specify all needed pins
        // Disable pull-down mode
        io_conf.pull_down_en = GPIO_PULLDOWN_DISABLE;
        // Disable pull-up mode
        io_conf.pull_up_en = GPIO_PULLUP_DISABLE;
        // Configure GPIOs
        gpio_config(&io_conf);

        for (int gipo = 1; gipo != GPIO_NUM_MAX; gipo++)
        {
            gpio_num_t gipo_enum = static_cast<gpio_num_t>(gipo);
            gpio_set_level(gipo_enum, 0);
        }
    }

public:
    DeepSleep(MiracoliState &state) : _state(state)
    {
        _state.gEM.addListener(EventManager::kEventUser1, this);
        _state.gEM.addListener(EventManager::kEventMenu7, this);
        _state.gEM.addListener(EventManager::kEventMenu9, this);
    };

    void init()
    {
        initBattery();
    }

    void update()
    {
        this->currentChargePercentage = getBattery();
        float newCellVoltage = getVoltage();
        float newChargeRate = chargeRate();
        float voltageDiff = abs(newCellVoltage - this->currentCellVoltage);
        float chargeDiff = abs(newChargeRate - this->currentChargeRate);
        unsigned long timediff = millis() - lastUpdateTime;
        if (timediff > 10000)
        {
            lastUpdateTime = millis();
            if (voltageDiff > 0.14 && timediff > 4000 || newChargeRate >= 0 && timediff > 8000)
            {
                if (addr0x36)
                {
                    maxlipo.reset();
                }
                Serial.println("Voltage changed, reseting");
            }
            _state.gEM.queueEvent(1337, currentChargePercentage);
        }
        Serial.printf("voltageDiff: %f\n", voltageDiff);
        Serial.printf("chargeDiff: %f\n", chargeDiff);

        this->currentCellVoltage = newCellVoltage;
        this->currentChargeRate = newChargeRate;
    }

    void tick()
    {
        update();
    }

    virtual void operator()(int eventCode, int eventParam)
    {

        if (eventCode == EventManager::kEventUser1)
        {
            maxlipo.reset();
            return;
        }
        if (eventCode == EventManager::kEventMenu9)
        {
            _state.gEM.queueEvent(EventManager::kEventMenu8, 1); // send orientation to deep sleep
            Serial.println("Going to sleep now");
            digitalWrite(LED_BUILTIN, HIGH);
            delay(1000);
            int middle = _state.numLeds / 2;
            // show percentage on LEDs
            int percent = this->currentChargePercentage;
            int leds = map(percent, 0, 100, 0, middle);
            FastLED.clear();
            FastLED.setBrightness(4);
            for (int i = 0; i < leds; i++)
            {
                _state.leds[i] = CRGB::Green;
                _state.leds[_state.numLeds - 1 - i] = CRGB::Green;
                delay(25);
                FastLED.show();
            }
            for (int i = leds; i < middle; i++)
            {
                _state.leds[i] = CRGB::Red;
                _state.leds[_state.numLeds - 1 - i] = CRGB::Red;
                delay(25);
                FastLED.show();
            }
            _state.pref.begin("miracoli", false);
            _state.pref.putInt("index", _state.currentAnimationIndex.load());
            _state.pref.end();
            Serial.printf("Stored animation index: ");
            Serial.println(_state.currentAnimationIndex.load());
            delay(1500);
            update();
            delay(500);
            update();
            delay(500);
            update();
            delay(500);
            update();
            delay(500);
            FastLED.setBrightness(0);
            FastLED.clear(true);
            FastLED.show();
            if (!isCharging() && eventParam != 1)
            {
                Serial.println("Not charging, not going to sleep");
                digitalWrite(LED_BUILTIN, LOW);
                return;
            }
            prepare_gpio_for_sleep();
            delay(1000);
            esp_deep_sleep_start();
        }
    };

    bool isCharging()
    {
        return this->currentChargePercentage < 99.8f && this->currentChargeRate > -4.0 && this->currentChargeRate < -3.6 && millis() > 4000;
    }

    float getBattery()
    {

        if (addr0x36 == true)
        {
            return max17048();
        }
        // if you have the lc709203f..
        else
        {
            return lc709203f();
        }
    }

    float lc709203f()
    {
        Serial.print("Batt_Voltage:");
        Serial.print(lc.cellVoltage(), 3);
        Serial.print("\t");
        Serial.print("Batt_Percent:");
        Serial.print(lc.cellPercent(), 1);
        Serial.print("\t");
        Serial.print("Batt_Temp:");
        Serial.println(lc.getCellTemperature(), 1);
        return lc.cellPercent();
    }

    float max17048()
    {
        Serial.print(F("Batt Voltage: "));
        Serial.print(maxlipo.cellVoltage(), 3);
        Serial.println(" V");
        Serial.print(F("Batt Percent: "));
        Serial.print(maxlipo.cellPercent(), 1);
        Serial.println(" %");
        Serial.println();
        return maxlipo.cellPercent();
    }

    float chargeRate()
    {
        if (addr0x36 == true)
        {

            Serial.printf("Charge rate: %f\n", maxlipo.chargeRate());
            return maxlipo.chargeRate();
        }
        {
            return 0;
        }
    }

    float getVoltage()
    {

        if (addr0x36 == true)
        {
            return maxlipo.cellVoltage();
        }
        {
            return lc.cellVoltage();
        }
    }
};

#endif
