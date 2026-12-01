#ifndef AS7265X_SENSOR_H
#define AS7265X_SENSOR_H

#include "OpticalSensor.h"
#include "../libs/SparkFun_AS7265x/SparkFun_AS7265X.h"

#define AS7265X_NUM_BANDS 18

/* AS7265x spectral triad: 18 bands from 410 to 940 nm.
 *
 * GUI settings words (after the measurement flags):
 *   0: LED current in mA (12.5, 25, 50, or 100)
 *   1: gain (1, 3.7, 16, or 64)
 *   2: integration cycles (1 to 255, each cycle is 2.8 ms)
 *
 * Data columns: A410...A940 (ambient, bulbs off) then B410...B940
 * (backscatter, bulbs on), as calibrated values from the chip.
 * A disabled measurement reports 0.00 in its 18 columns.
 */
class AS7265XSensor : public OpticalSensor {
public:
    const char* name() const override { return "AS7265X"; }
    bool begin() override;
    void setParameter(uint8_t index, const char* word) override;
    void applySettings() override;
    uint8_t saveSettings(uint16_t addr) override;
    uint8_t loadSettings(uint16_t addr) override;
    void read(bool ambient, bool backscatter) override;
    void printHeaders(Print& out) override;
    void printData(Print& out) override;

private:
    // Defaults match the SparkFun library's own begin() defaults.
    struct Settings {
        uint8_t bulbCurrent = AS7265X_LED_CURRENT_LIMIT_12_5MA;
        uint8_t gain = AS7265X_GAIN_64X;
        uint8_t integrationCycles = 49;
    } settings;

    void readChannels(float values[AS7265X_NUM_BANDS], bool withBulb);
    void printBandHeaders(Print& out, char prefix);
    void printBandData(Print& out, const float values[AS7265X_NUM_BANDS]);

    AS7265X as7265x;
    float ambientLight[AS7265X_NUM_BANDS] = {0};
    float backscatterLight[AS7265X_NUM_BANDS] = {0};
};

#endif // AS7265X_SENSOR_H
