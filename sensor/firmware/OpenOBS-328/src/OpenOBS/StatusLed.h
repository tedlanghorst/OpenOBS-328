#ifndef STATUS_LED_H
#define STATUS_LED_H

#include <Arduino.h>

/* RGB status LED on the sensor head, driven by a TI LP5562 over I2C.
 *
 * Wiring on the VCNL4020 head: ADDR_SEL0 and ADDR_SEL1 to GND (address 0x30),
 * CLK_32K to GND (internal clock), EN tied to VDD, common-anode RGB LED on
 * the R, G, B current sinks. The W output is unused.
 *
 * The LED sits next to the light sensor, so it must be off while measuring.
 * off() also puts the driver in standby to save power.
 */
class StatusLed {
public:
    // True if the driver answers on the I2C bus.
    bool isConnected();

    // Light the LED. Each channel is a PWM duty from 0 (off) to 255 (full).
    void setColor(uint8_t red, uint8_t green, uint8_t blue);

    // Turn the LED off and put the driver in standby.
    void off();

private:
    void writeRegister(uint8_t reg, uint8_t value);
};

#endif // STATUS_LED_H
