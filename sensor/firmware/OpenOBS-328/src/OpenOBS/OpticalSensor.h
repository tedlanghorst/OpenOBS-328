#ifndef OPTICAL_SENSOR_H
#define OPTICAL_SENSOR_H

#include <Arduino.h>

/* Common interface for the optical (turbidity) sensor on the sensor head.
 *
 * The logger sketch and the Sensors class only talk to this interface, so
 * they do not need to know which sensor is installed.
 *
 * To add a new optical sensor:
 *   1. Write a class that inherits from OpticalSensor (see VCNL4010Sensor
 *      and AS7265XSensor for examples, and VCNL4020Sensor for one that
 *      extends an existing sensor).
 *   2. Add an ID for it in config.h and a matching branch in Sensors.h.
 *   3. Add a settings panel with the same name() to the Python GUI
 *      (src/sensors/ in OpenOBS-PyGUI).
 *
 * Only one optical sensor is compiled in at a time (chosen in config.h).
 * Nothing in this interface prevents holding several of them later.
 */
// Logger states a sensor head can show, if it has an indicator.
enum SensorStatus : uint8_t {
    STATUS_OFF,      // indicator off. Always set before measuring.
    STATUS_WAITING,  // connected to the GUI, waiting for settings
    STATUS_OK,       // startup checks passed
    STATUS_ERROR     // a startup check failed
};

class OpticalSensor {
public:
    // Name sent to the GUI as "SENSOR,<name>". Must match a GUI sensor panel.
    virtual const char* name() const = 0;

    // Find and initialize the sensor. Returns false if it does not respond.
    virtual bool begin() = 0;

    // Store one sensor-specific word from the GUI settings message.
    // Words arrive in the same order as the GUI panel's get_settings_words(),
    // after the shared measurement flags. index starts at 0.
    // This only stores the value. applySettings() sends it to the chip.
    virtual void setParameter(uint8_t index, const char* word) = 0;

    // Write the stored settings to the chip. Call after begin().
    virtual void applySettings() = 0;

    // Keep settings across power cycles. Each sensor owns its own layout,
    // starting at addr. Returns the number of EEPROM bytes it uses.
    virtual uint8_t saveSettings(uint16_t addr) = 0;
    virtual uint8_t loadSettings(uint16_t addr) = 0;

    // Take the measurements that are enabled and hold them for printData().
    virtual void read(bool ambient, bool backscatter) = 0;

    // Print this sensor's column names / latest values, comma separated,
    // with no leading or trailing comma. Works for Serial and SD files.
    virtual void printHeaders(Print& out) = 0;
    virtual void printData(Print& out) = 0;

    // Show a logger state on the sensor head (for example an RGB LED).
    // Optional: heads with no indicator inherit this and do nothing.
    // It can be called before begin().
    virtual void setStatus(SensorStatus status) { (void)status; }
};

#endif // OPTICAL_SENSOR_H
