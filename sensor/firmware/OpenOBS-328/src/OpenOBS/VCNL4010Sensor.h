#ifndef VCNL4010_SENSOR_H
#define VCNL4010_SENSOR_H

#include "OpticalSensor.h"
#include "../libs/Adafruit_VCNL4010/Adafruit_VCNL4010.h"

/* VCNL4010: single-band IR backscatter (proximity) and ambient light.
 *
 * GUI settings words (after the measurement flags):
 *   0: LED current in mA (0 to 200, steps of 10)
 *
 * Data columns: ambient_light, backscatter (raw 16-bit counts).
 * A disabled measurement reports 0. A read that timed out reports 65535.
 */
class VCNL4010Sensor : public OpticalSensor {
public:
    const char* name() const override { return "VCNL4010"; }
    bool begin() override;
    void setParameter(uint8_t index, const char* word) override;
    void applySettings() override;
    uint8_t saveSettings(uint16_t addr) override;
    uint8_t loadSettings(uint16_t addr) override;
    void read(bool ambient, bool backscatter) override;
    void printHeaders(Print& out) override;
    void printData(Print& out) override;

protected:
    struct Settings {
        vcnl4010_freq backscatterRate = VCNL4010_250;
        uint8_t backscatterCurrent = 5;  // units of 10 mA
        uint8_t ambientAveraging = 1;    // 2^n conversions per reading
        // Keep continuous conversion off (the VCNL4010 default). With it on, alternating
        // ambient and backscatter reads hang the sensor after about 8 samples.
        // Cost: an ambient reading takes 100 ms, so ambient + backscatter runs near 8 Hz.
        bool ambientContinuous = false;
    } settings;

    Adafruit_VCNL4010 vcnl4010;
    uint16_t ambientLight = 0;
    uint16_t backscatterLight = 0;
};

#endif // VCNL4010_SENSOR_H
