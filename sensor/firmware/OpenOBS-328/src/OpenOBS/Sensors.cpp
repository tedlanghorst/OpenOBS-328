#include "Sensors.h"
#include <EEPROM.h>

Sensors::Sensors(uint16_t eepromAddr) {
    eepromAddress = eepromAddr;

    hasPressureSensor = (MS5803_VERSION > 0);
    if (hasPressureSensor) {
        ms5803 = MS_5803(MS5803_VERSION, 0x76, 4096);
    }
}

void Sensors::begin(bool &optical_init, bool &ms5803_init) {
    optical_init = optical.begin();

    if (hasPressureSensor) {
        ms5803_init = ms5803.initializeMS_5803();
    } else {
        // Just set true if we are not using it.
        ms5803_init = true;
    }
}

void Sensors::saveSettings() {
    EEPROM.put(eepromAddress, measFlags);
    optical.saveSettings(eepromAddress + sizeof(measFlags));
}

void Sensors::loadSettings() {
    EEPROM.get(eepromAddress, measFlags);
    optical.loadSettings(eepromAddress + sizeof(measFlags));
}

void Sensors::applySettings() {
    optical.applySettings();
}

void Sensors::read() {
    optical.read(measFlags & MEAS_AMBIENT, measFlags & MEAS_BACKSCATTER);

    absPressure = 0;
    waterTemp = -32768;
    if (hasPressureSensor && (measFlags & (MEAS_PRESSURE | MEAS_WATER_TEMP))) {
        ms5803.readSensor();
        if (measFlags & MEAS_PRESSURE) absPressure = ms5803.getPressure();
        if (measFlags & MEAS_WATER_TEMP) waterTemp = ms5803.getTemperature();
    }
}

void Sensors::printHeaders(Print& out) {
    optical.printHeaders(out);
    out.print(F(",pressure,water_temp"));
}

void Sensors::printData(Print& out) {
    optical.printData(out);
    out.print(',');
    out.print(absPressure);
    out.print(',');
    out.print(waterTemp);
}
