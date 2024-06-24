#include "Orientation.h"

Orientation::Orientation(MiracoliState &state) : _state(state), _bno(55, 0x28)
{
}

Orientation::~Orientation()
{
}

void Orientation::init()
{
    _state.gEM.addListener(EventManager::kEventMenu8, this);

    /* Initialise the sensor */
    if (!_bno.begin())
    {
        /* There was a problem detecting the BNO055 ... check your connections */
        Serial.print("Ooops, no BNO055 detected ... Check your wiring or I2C ADDR!");
        enabled = false;
        return;
    }
    enabled = true;
    int eeAddress = 0;
    long bnoID;
    bool foundCalib = false;

    EEPROM.get(eeAddress, bnoID);

    Serial.printf("EEPROM size=%d\n", EEPROM.length());

    adafruit_bno055_offsets_t calibrationData;
    sensor_t sensor;

    /*
     *  Look for the sensor's unique ID at the beginning oF EEPROM.
     *  This isn't foolproof, but it's better than nothing.
     */
    _bno.getSensor(&sensor);

    Serial.printf("Sensor ID: %d\n, mem=%d", sensor.sensor_id, bnoID);
    if (bnoID != sensor.sensor_id)
    {
        Serial.println("\nNo Calibration Data for this sensor exists in EEPROM");
        delay(500);
    }
    else
    {
        Serial.println("\nFound Calibration for this sensor in EEPROM.");
        eeAddress += sizeof(long);
        EEPROM.get(eeAddress, calibrationData);

        Serial.println("\n\nRestoring Calibration data to the BNO055...");
        _bno.setSensorOffsets(calibrationData);

        Serial.println("\n\nCalibration data loaded into BNO055");
        foundCalib = true;

        uint8_t system, gyro, accel, mag;
        system = gyro = accel = mag = 0;
        _bno.getCalibration(&system, &gyro, &accel, &mag);
        Serial.printf("Calibration: Sys=%d, Gyro=%d, Accel=%d, Mag=%d\n", system, gyro, accel, mag);
        _lastCalibrationStatus = gyro + accel + mag;
    }
}

void Orientation::tick()
{
    if (!enabled)
    {
        return;
    }
    updateOrientation();
    uint8_t system, gyro, accel, mag;
    system = gyro = accel = mag = 0;
    _bno.getCalibration(&system, &gyro, &accel, &mag);
    int sum = gyro + accel + mag;
    // when calibration is done emit event
    if (_lastCalibrationStatus < sum && sum > 5)
    {
        _lastCalibrationStatus = sum;
        displayCalibrationData();
        _state.gEM.queueEvent(EventManager::kEventMenu8, 0);
    }
}

void Orientation::updateOrientation()
{
    if (!enabled)
    {
        return;
    }

    sensors_event_t event;
    _bno.getEvent(&event);
    imu::Vector<3> acceleration = _bno.getVector(Adafruit_BNO055::VECTOR_LINEARACCEL);
    _state.orientation = event.orientation;
    _state.acceleration.x = acceleration.x();
    _state.acceleration.y = acceleration.y();
    _state.acceleration.z = acceleration.z();

    imu::Vector<3> gravity = _bno.getVector(Adafruit_BNO055::VECTOR_ACCELEROMETER);
    _state.gravitationAcceleration.x = gravity.x();
    _state.gravitationAcceleration.y = gravity.y();
    _state.gravitationAcceleration.z = gravity.z();
}

void Orientation::storeCalibrationData()
{
    int eeAddress = 0;
    long bnoID;
    bool foundCalib = false;

    EEPROM.get(eeAddress, bnoID);

    adafruit_bno055_offsets_t calibrationData;
    sensor_t sensor;

    Serial.println("\nCalibrated!");
    Serial.println("--------------------------------");
    Serial.println("Calibration Results: ");
    adafruit_bno055_offsets_t newCalib;
    _bno.getSensorOffsets(newCalib);

    Serial.println("\n\nStoring calibration data to EEPROM...");

    eeAddress = 0;
    _bno.getSensor(&sensor);
    bnoID = sensor.sensor_id;
    Serial.printf("Sensor ID: %d\n", sensor.sensor_id);

    EEPROM.put(eeAddress, bnoID);
    Serial.printf("Wrote %d to EEPROM (ad: %d) (Size: %d)\n", bnoID, eeAddress, sizeof(long));
    eeAddress += sizeof(long);
    EEPROM.put(eeAddress, newCalib);
    EEPROM.commit();
    Serial.printf("Calibration data stored to EEPROM (ad: %d) (Size: %d)\n", eeAddress, sizeof(newCalib));
    Serial.println("Data stored to EEPROM.");

    Serial.println("\n--------------------------------\n");
}

void Orientation::operator()(int eventCode, int eventParam)
{

    if (enabled)
    {
        Serial.println("Orientation event");
        Serial.println("Store Calibration event");
        storeCalibrationData();
    }
    

    if (eventCode == EventManager::kEventMenu8 && eventParam == 1)
    {
        Serial.println("Enter suspended mode");
        _bno.enterSuspendMode();
        enabled = false;
    }
}

void Orientation::displayCalibrationData()
{
    if (!enabled)
    {
        return;
    }
    /* Get the four calibration values (0..3) */
    /* Any sensor data reporting 0 should be ignored, */
    /* 3 means 'fully calibrated" */
    uint8_t system, gyro, accel, mag;
    system = gyro = accel = mag = 0;
    _bno.getCalibration(&system, &gyro, &accel, &mag);

    /* The data should be ignored until the system calibration is > 0 */
    Serial.print("\t");
    if (!system)
    {
        Serial.print("! ");
    }

    /* Display the individual values */
    Serial.print("Sys:");
    Serial.print(system, DEC);
    Serial.print(" G:");
    Serial.print(gyro, DEC);
    Serial.print(" A:");
    Serial.print(accel, DEC);
    Serial.print(" M:");
    Serial.print(mag, DEC);
    Serial.println();
}