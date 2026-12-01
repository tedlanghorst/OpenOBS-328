#include "StatusLed.h"
#include <Wire.h>

#define LP5562_ADDR        0x30  // ADDR_SEL0 = ADDR_SEL1 = GND

// Register addresses (LP5562 datasheet, Table 26)
#define LP5562_ENABLE      0x00
#define LP5562_B_PWM       0x02
#define LP5562_G_PWM       0x03
#define LP5562_R_PWM       0x04
#define LP5562_B_CURRENT   0x05
#define LP5562_G_CURRENT   0x06
#define LP5562_R_CURRENT   0x07
#define LP5562_CONFIG      0x08
#define LP5562_LED_MAP     0x70

#define LP5562_CHIP_EN     0b01000000  // ENABLE register
#define LP5562_INT_CLK_EN  0b00000001  // CONFIG register
#define LP5562_MAP_I2C     0x00        // all outputs follow the PWM registers

// LED current in units of 100 uA. 50 = 5 mA per color.
// The chip default is 17.5 mA, which is more than a status light needs.
#define LED_CURRENT_100UA  50

bool StatusLed::isConnected() {
    Wire.beginTransmission((uint8_t)LP5562_ADDR);
    return Wire.endTransmission() == 0;
}

void StatusLed::setColor(uint8_t red, uint8_t green, uint8_t blue) {
    // Start-up sequence from the datasheet's direct PWM control example.
    // It is repeated on every call so the LED works with no separate begin().
    writeRegister(LP5562_ENABLE, LP5562_CHIP_EN);
    delay(1); // start-up delay is 500 us
    writeRegister(LP5562_CONFIG, LP5562_INT_CLK_EN);
    writeRegister(LP5562_LED_MAP, LP5562_MAP_I2C);

    writeRegister(LP5562_R_CURRENT, LED_CURRENT_100UA);
    writeRegister(LP5562_G_CURRENT, LED_CURRENT_100UA);
    writeRegister(LP5562_B_CURRENT, LED_CURRENT_100UA);

    writeRegister(LP5562_R_PWM, red);
    writeRegister(LP5562_G_PWM, green);
    writeRegister(LP5562_B_PWM, blue);
}

void StatusLed::off() {
    writeRegister(LP5562_R_PWM, 0);
    writeRegister(LP5562_G_PWM, 0);
    writeRegister(LP5562_B_PWM, 0);
    writeRegister(LP5562_ENABLE, 0); // standby
}

void StatusLed::writeRegister(uint8_t reg, uint8_t value) {
    Wire.beginTransmission((uint8_t)LP5562_ADDR);
    Wire.write(reg);
    Wire.write(value);
    Wire.endTransmission();
}
