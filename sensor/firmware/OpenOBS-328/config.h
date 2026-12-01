/* OpenOBS-328 build configuration.
 *
 * These are the settings most likely to change between boards.
 * Edit them here, then compile and upload.
 */
#ifndef OPENOBS_CONFIG_H
#define OPENOBS_CONFIG_H

// Optical sensor types. Add a new ID here when adding a sensor
// (see src/OpenOBS/OpticalSensor.h for the steps).
#define OPTICAL_VCNL4010 1  // single-band IR backscatter + ambient light
#define OPTICAL_AS7265X  2  // 18-band spectral triad
#define OPTICAL_VCNL4020 3  // same measurements as VCNL4010, plus an RGB status LED

// Which optical sensor is on the sensor head.
#ifndef OPTICAL_SENSOR
#define OPTICAL_SENSOR OPTICAL_VCNL4010
#endif

// MS5803 pressure sensor range in bar (e.g. 5, 7, 14).
// Set to 0 if no pressure sensor is installed.
#ifndef MS5803_VERSION
#define MS5803_VERSION 5
#endif

// The #ifndef guards let a command-line build override a setting without
// editing this file, for example with arduino-cli:
//   --build-property "build.extra_flags=-DOPTICAL_SENSOR=OPTICAL_AS7265X -DMS5803_VERSION=0"

#endif // OPENOBS_CONFIG_H
