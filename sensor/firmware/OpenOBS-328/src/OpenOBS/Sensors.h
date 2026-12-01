#ifndef SENSORS_H
#define SENSORS_H

#include <Arduino.h>
#include "../../config.h"
#include "OpticalSensor.h"
#include "../libs/MS5803/MS5803.h"

// Pick the optical sensor class from config.h.
#if OPTICAL_SENSOR == OPTICAL_VCNL4010
  #include "VCNL4010Sensor.h"
  typedef VCNL4010Sensor SelectedOpticalSensor;
#elif OPTICAL_SENSOR == OPTICAL_VCNL4020
  #include "VCNL4020Sensor.h"
  typedef VCNL4020Sensor SelectedOpticalSensor;
#elif OPTICAL_SENSOR == OPTICAL_AS7265X
  #include "AS7265XSensor.h"
  typedef AS7265XSensor SelectedOpticalSensor;
#else
  #error "Set OPTICAL_SENSOR in config.h to one of the OPTICAL_* sensor types."
#endif

// Measurement flag bits, shared by all sensor types and by the GUI.
#define MEAS_AMBIENT     0b00000001
#define MEAS_BACKSCATTER 0b00000010
#define MEAS_PRESSURE    0b00000100
#define MEAS_WATER_TEMP  0b00001000
#define MEAS_ALL         0b00001111

/* All sensors on the sensor head: one optical sensor (chosen in config.h)
 * and an optional MS5803 pressure/temperature sensor.
 *
 * Data columns: <optical columns>,pressure,water_temp
 * A disabled or missing pressure reading reports 0, and water temperature
 * reports -32768.
 */
class Sensors {
public:
    Sensors(uint16_t eepromAddr);

    SelectedOpticalSensor optical;
    uint8_t measFlags = MEAS_ALL;

    void begin(bool &optical_init, bool &ms5803_init);

    // Settings live in EEPROM as: measFlags (1 byte), then the optical
    // sensor's own settings.
    void saveSettings();
    void loadSettings();
    void applySettings(); // write stored settings to the chips

    void read();
    void printHeaders(Print& out);
    void printData(Print& out);

private:
    uint16_t eepromAddress;
    bool hasPressureSensor;
    MS_5803 ms5803;
    uint32_t absPressure = 0;
    int16_t waterTemp = -32768;
};

#endif // SENSORS_H
