#include "VCNL4010Sensor.h"
#include <EEPROM.h>

bool VCNL4010Sensor::begin() {
    return vcnl4010.begin();
}

void VCNL4010Sensor::setParameter(uint8_t index, const char* word) {
    if (index == 0) {
        // LED current arrives in mA. The chip takes units of 10 mA, max 200 mA.
        int mA = constrain(atoi(word), 0, 200);
        settings.backscatterCurrent = mA / 10;
    }
}

void VCNL4010Sensor::applySettings() {
    vcnl4010.setFrequency(settings.backscatterRate);
    vcnl4010.setLEDcurrent(settings.backscatterCurrent);
    vcnl4010.setAmbientAveraging(settings.ambientAveraging);
    vcnl4010.setAmbientContinuous(settings.ambientContinuous);
}

uint8_t VCNL4010Sensor::saveSettings(uint16_t addr) {
    EEPROM.put(addr, settings);
    return sizeof(settings);
}

uint8_t VCNL4010Sensor::loadSettings(uint16_t addr) {
    EEPROM.get(addr, settings);
    return sizeof(settings);
}

void VCNL4010Sensor::read(bool ambient, bool backscatter) {
    ambientLight = ambient ? vcnl4010.readAmbient() : 0;
    backscatterLight = backscatter ? vcnl4010.readProximity() : 0;
}

void VCNL4010Sensor::printHeaders(Print& out) {
    out.print(F("ambient_light,backscatter"));
}

void VCNL4010Sensor::printData(Print& out) {
    out.print(ambientLight);
    out.print(',');
    out.print(backscatterLight);
}
