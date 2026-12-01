#include "AS7265XSensor.h"
#include <EEPROM.h>

// Band center wavelengths in nm, in the order the data columns are printed.
static const uint16_t BAND_NM[AS7265X_NUM_BANDS] PROGMEM = {
    410, 435, 460, 485, 510, 535, 560, 585, 610,
    645, 680, 705, 730, 760, 810, 860, 900, 940};

bool AS7265XSensor::begin() {
    return as7265x.begin();
}

void AS7265XSensor::setParameter(uint8_t index, const char* word) {
    // Values arrive as the numbers shown in the GUI ("12.5", "3.7", ...).
    // atoi() keeps the whole-number part, which is enough to tell them apart.
    int value = atoi(word);
    switch (index) {
        case 0: // LED current in mA
            if (value >= 100)     settings.bulbCurrent = AS7265X_LED_CURRENT_LIMIT_100MA;
            else if (value >= 50) settings.bulbCurrent = AS7265X_LED_CURRENT_LIMIT_50MA;
            else if (value >= 25) settings.bulbCurrent = AS7265X_LED_CURRENT_LIMIT_25MA;
            else                  settings.bulbCurrent = AS7265X_LED_CURRENT_LIMIT_12_5MA;
            break;
        case 1: // gain
            if (value >= 64)      settings.gain = AS7265X_GAIN_64X;
            else if (value >= 16) settings.gain = AS7265X_GAIN_16X;
            else if (value >= 3)  settings.gain = AS7265X_GAIN_37X; // 3.7x
            else                  settings.gain = AS7265X_GAIN_1X;
            break;
        case 2: // integration cycles
            settings.integrationCycles = constrain(value, 1, 255);
            break;
    }
}

void AS7265XSensor::applySettings() {
    as7265x.setBulbCurrent(settings.bulbCurrent, AS7265x_LED_WHITE);
    as7265x.setBulbCurrent(settings.bulbCurrent, AS7265x_LED_IR);
    as7265x.setBulbCurrent(settings.bulbCurrent, AS7265x_LED_UV);
    as7265x.setGain(settings.gain);
    as7265x.setIntegrationCycles(settings.integrationCycles);
}

uint8_t AS7265XSensor::saveSettings(uint16_t addr) {
    EEPROM.put(addr, settings);
    return sizeof(settings);
}

uint8_t AS7265XSensor::loadSettings(uint16_t addr) {
    EEPROM.get(addr, settings);
    return sizeof(settings);
}

void AS7265XSensor::read(bool ambient, bool backscatter) {
    if (ambient) readChannels(ambientLight, false);
    if (backscatter) readChannels(backscatterLight, true);
}

void AS7265XSensor::readChannels(float values[AS7265X_NUM_BANDS], bool withBulb) {
    if (withBulb) {
        as7265x.takeMeasurementsWithBulb();
    } else {
        as7265x.takeMeasurements();
    }

    // Ordered by wavelength, to match BAND_NM.
    values[0] = as7265x.getCalibratedA();
    values[1] = as7265x.getCalibratedB();
    values[2] = as7265x.getCalibratedC();
    values[3] = as7265x.getCalibratedD();
    values[4] = as7265x.getCalibratedE();
    values[5] = as7265x.getCalibratedF();
    values[6] = as7265x.getCalibratedG();
    values[7] = as7265x.getCalibratedH();
    values[8] = as7265x.getCalibratedR();
    values[9] = as7265x.getCalibratedI();
    values[10] = as7265x.getCalibratedS();
    values[11] = as7265x.getCalibratedJ();
    values[12] = as7265x.getCalibratedT();
    values[13] = as7265x.getCalibratedU();
    values[14] = as7265x.getCalibratedV();
    values[15] = as7265x.getCalibratedW();
    values[16] = as7265x.getCalibratedK();
    values[17] = as7265x.getCalibratedL();
}

void AS7265XSensor::printHeaders(Print& out) {
    printBandHeaders(out, 'A'); // ambient
    out.print(',');
    printBandHeaders(out, 'B'); // backscatter
}

void AS7265XSensor::printData(Print& out) {
    printBandData(out, ambientLight);
    out.print(',');
    printBandData(out, backscatterLight);
}

void AS7265XSensor::printBandHeaders(Print& out, char prefix) {
    for (uint8_t i = 0; i < AS7265X_NUM_BANDS; i++) {
        if (i > 0) out.print(',');
        out.print(prefix);
        out.print(pgm_read_word(&BAND_NM[i]));
    }
}

void AS7265XSensor::printBandData(Print& out, const float values[AS7265X_NUM_BANDS]) {
    for (uint8_t i = 0; i < AS7265X_NUM_BANDS; i++) {
        if (i > 0) out.print(',');
        out.print(values[i], 2);
    }
}
