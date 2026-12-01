#include "VCNL4020Sensor.h"
#include <EEPROM.h>

void VCNL4020Sensor::setParameter(uint8_t index, const char* word) {
    if (index == 1) {
        ledEnabled = (atoi(word) != 0);
    } else {
        VCNL4010Sensor::setParameter(index, word);
    }
}

// The LED setting is stored right after the VCNL4010 settings.
uint8_t VCNL4020Sensor::saveSettings(uint16_t addr) {
    uint8_t used = VCNL4010Sensor::saveSettings(addr);
    EEPROM.put(addr + used, ledEnabled);
    return used + sizeof(ledEnabled);
}

uint8_t VCNL4020Sensor::loadSettings(uint16_t addr) {
    uint8_t used = VCNL4010Sensor::loadSettings(addr);
    EEPROM.get(addr + used, ledEnabled);
    return used + sizeof(ledEnabled);
}

void VCNL4020Sensor::setStatus(SensorStatus status) {
    // STATUS_OFF always goes through, so the LED can never be left on
    // during a measurement.
    if (status == STATUS_OFF || !ledEnabled) {
        led.off();
        return;
    }
    switch (status) {
        case STATUS_WAITING: led.setColor(0, 0, 255); break; // blue
        case STATUS_OK:      led.setColor(0, 255, 0); break; // green
        case STATUS_ERROR:   led.setColor(255, 0, 0); break; // red
        default:             led.off(); break;
    }
}
