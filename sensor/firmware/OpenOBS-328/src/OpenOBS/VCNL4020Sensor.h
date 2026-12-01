#ifndef VCNL4020_SENSOR_H
#define VCNL4020_SENSOR_H

#include "VCNL4010Sensor.h"
#include "StatusLed.h"

/* VCNL4020 sensor head with an RGB status LED.
 *
 * The VCNL4020 has the same I2C address (0x13), product ID, and register map
 * as the VCNL4010, so the measurement code is inherited unchanged. This class
 * adds the status LED on the head.
 *
 * GUI settings words (after the measurement flags):
 *   0: IR LED current in mA (0 to 200, steps of 10)
 *   1: status LED enabled (1) or disabled (0)
 *
 * Data columns: ambient_light, backscatter (same as VCNL4010).
 */
class VCNL4020Sensor : public VCNL4010Sensor {
public:
    const char* name() const override { return "VCNL4020"; }
    void setParameter(uint8_t index, const char* word) override;
    uint8_t saveSettings(uint16_t addr) override;
    uint8_t loadSettings(uint16_t addr) override;
    void setStatus(SensorStatus status) override;

private:
    StatusLed led;
    bool ledEnabled = true;
};

#endif // VCNL4020_SENSOR_H
