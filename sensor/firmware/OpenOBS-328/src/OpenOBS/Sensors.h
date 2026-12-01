#ifndef SENSORS_H
#define SENSORS_H

#include <Arduino.h>
#include <EEPROM.h>
#include "../libs/Adafruit_VCNL4010/Adafruit_VCNL4010.h"
#include "../libs/MS5803/MS5803.h" 

// Sensor settings structure
struct SensorSettings {
    vcnl4010_freq backscatterRate = VCNL4010_250;
    uint8_t backscatterCurrent = 5;
    uint8_t ambientAveraging = 1;
    // Keep continuous conversion off (the VCNL4010 default). With it on, alternating
    // ambient and backscatter reads hang the sensor after about 8 samples.
    // Cost: an ambient reading takes 100 ms, so ambient + backscatter runs near 8 Hz.
    bool ambientContinuous = false;
    uint8_t measFlags = 0b00001111;
};


// Sensors class
class Sensors {
public:
    Sensors(uint16_t eepromAddr, uint8_t ms5803_version); 
    
    uint16_t eepromAddress;  // Store the address passed in constructor
    bool hasPressureSensor;
    SensorSettings settings;    // Settings struct
    Adafruit_VCNL4010 vcnl4010; // Proximity sensor
    MS_5803 ms5803;             // Pressure sensor

    void saveSettings();
    void loadSettings(); 
    void setBackscatterRate(vcnl4010_freq rate);
    void setBackscatterCurrent(uint8_t current);
    void setAmbientAveraging(uint8_t averaging);
    void setAmbientContinuous(bool continuous);
    void setMeasurementFlags(uint8_t flags);
    void newSettings(vcnl4010_freq bs_rate, uint8_t bs_current, uint8_t amb_averaging, bool amb_continuous);
    void begin(bool &vcnl_init, bool &ms5803_init); 
    void getReadings(uint16_t &tuAmbient, uint16_t &tuBackscatter, uint32_t &abs_P, int16_t &water_temp);
};
    
#endif // SENSORS_H