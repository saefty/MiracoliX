#pragma once

#include <Adafruit_MAX1704X.h>
#include <Adafruit_LC709203F.h>

#ifndef BatteryStatus_h
#define BatteryStatus_h

Adafruit_MAX17048 maxlipo;
Adafruit_LC709203F lc;

// MAX17048 i2c address
bool addr0x36 = true;
float lc709203f();
float max17048();
float getBattery();
float chargeRate();

float printBattery()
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
            lc.setAlarmVoltage(3.8);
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

    return getBattery();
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
#endif