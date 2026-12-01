# OpenOBS-328 resume notes

Written 2026-11-30 at the end of a working session. Delete this file once the open items are closed.

## Where we stopped

We were tracking down a power fault on the sensor head connection. The VCNL4020 head's 3V3 pad read 1.9 V while its status LED was asked for 5 mA of green. It read about 3.5 V with no load, and 1.35 V at one point earlier.

**Next measurement:** with a load on the head (the `ledsteady` test sketch holds the LED on green), measure 3V3 at the logger board's sensor connector, black probe on logger ground.

- About 3.3 V at the logger and 1.9 V at the head: the drop is in the cable or its contacts. Follow with a power-off continuity check of the cable's 3V3 conductor.
- Low at the logger pin too: the fault is on the logger board between the regulator and that pin.

## Working hypothesis (not yet confirmed)

The 3V3 line to the head is open or high resistance, and each head is running off current that leaks in through the I2C pull-ups (4.7 kΩ on the logger, 10 kΩ on the head). The same cable was used for all three heads, and each result fits:

| Head | Result |
|---|---|
| AS7265X (potted) | never appeared on the I2C bus |
| VCNL4020 with RGB LED | answers at 0x13 and 0x30, rail sags, LED colors flash then die |
| VCNL4010 | answers at 0x13 and measures |

What was checked and ruled out:

- VCNL4020 head copper (from the Gerbers): both 3V3 connector pads are routed directly to the LED anode, LP5562 supply, pull-ups, and VCNL4020 filter.
- LED wiring: LP5562 R, G, B outputs go to LED pads 1, 2, 3 and VCC goes to pad 4, matching the Lite-On LTST-C19HE1WT datasheet. All three colors were seen.
- Logger schematic in the repo: the sensor connector supply comes directly from the 3.3 V regulator.

## VCNL4020 high-rate backscatter jumps (measured 2026-12-01)

Board SN 486, VCNL4020 head, same cable, sensor open to room light. Captured over serial with status LED off.

| Mode | LED current | Rate | Backscatter |
|---|---|---|---|
| Ambient + backscatter | 0, 20, 30, 50, 100, 200 mA | 7.5 Hz | 2179, 2400, 2552, 2826, 3445, 5753 (rises steadily with current) |
| Backscatter only | 0, 10, 20 mA | 43 Hz | 2188, 2269, 2434 (matches the slow mode) |
| Backscatter only | 30 mA | 43 Hz | switches between about 2,550 and about 12,500 |
| Backscatter only | 50 mA | 43 Hz | switches between about 2,800 and about 27,500 |
| Backscatter only | 200 mA | 43 Hz | about 2,400 with one 65535 timeout and a 432 ms gap |

At 50 mA the value depends on the time since the previous reading. Readings 20 to 23 ms apart sit near 27,500. After every gap of 45 ms or more (the SD card flush) the next reading is near 2,800, and it climbs back to 27,500 within three samples. A gap of 28 to 30 ms gives about 17,000.

Reading of this: the 2,800 level agrees with the slow mode and is the valid one. The 27,500 level appears only above 20 mA and only with short recovery time, which fits a supply that cannot recharge between IR pulses. This is unconfirmed until the 3V3 fault is fixed. A quick check is to compare the head's 3V3 pad voltage in the two modes at 50 mA.

## Retest once power is solid

These findings were made while the supply may have been starved, so they need a second look:

1. **VCNL4010 hang with ambient and backscatter both enabled.** It hung inside `readProximity()` after 8 or 9 samples with ambient continuous conversion on. The response was to default `ambientContinuous` to `false` and add read timeouts. Both changes are safe to keep. Recheck whether continuous mode still hangs, since it allows about 45 Hz with both measurements versus about 8 Hz without.
2. **Backscatter level shift.** Face down on the table at 50 mA, backscatter settled near 27,500 with continuous mode on and stayed near 45,000 to 47,000 with it off.
3. **VCNL4010 went silent** (failed its startup check on every reset) after one run at 100 mA, until a USB power cycle.
4. **AS7265X head.** Untested. The firmware compiles and announces `SENSOR,AS7265X`, and no data has been read.
5. **Status LED in the logger firmware.** The LP5562 driver works (all colors seen in the test sketch). The logger's own states have not been watched: blue while waiting for GUI settings, green for 0.5 s after a good start, red on a startup failure.

## State of the code

**OpenOBS-328, branch `pyGUI`.** Committed through `3876700` (multi-sensor restructure, AS7265X support, `config.h`). Uncommitted:

- VCNL4020 support: `StatusLed.h/.cpp`, `VCNL4020Sensor.h/.cpp`, and edits to `config.h`, `OpticalSensor.h`, `Sensors.h`, `VCNL4010Sensor.h`, `GUI.ino`, `OpenOBS-328.ino`.
- `sensor/firmware/test_tools/` and this notes file.

**OpenOBS-PyGUI, branch `main`.** Working tree clean at the time of writing.

**The board (SN 486)** has the VCNL4020 head attached and runs the VCNL4020 logger build with `MS5803_VERSION = 0`. The repo's `config.h` still defaults to `OPTICAL_VCNL4010` and `MS5803_VERSION 5`.

## How to build and upload

Board settings: MiniCore, ATmega328P, external 8 MHz clock. Upload speed is 57600 baud (MiniCore's bootloader). The firmware talks at 250000 baud.

Compile a variant without editing `config.h`:

```bash
arduino-cli compile -b MiniCore:avr:328:clock=8MHz_external --build-path /tmp/openobs_build --build-property "build.extra_flags=-DOPTICAL_SENSOR=OPTICAL_VCNL4020 -DMS5803_VERSION=0" sensor/firmware/OpenOBS-328
```

Upload it:

```bash
arduino-cli upload -b MiniCore:avr:328:clock=8MHz_external -p /dev/cu.usbserial-10 --input-dir /tmp/openobs_build sensor/firmware/OpenOBS-328
```

Sensor options are `OPTICAL_VCNL4010`, `OPTICAL_VCNL4020`, and `OPTICAL_AS7265X`. Close the Arduino IDE serial monitor and the GUI before uploading, since only one program can hold the port. If the port returns "Invalid argument" at every baud rate, unplug and replug the USB cable.

Sizes at last build: VCNL4010 26,514 bytes, VCNL4020 26,968 bytes, AS7265X 28,298 bytes, of 32,384. The AS7265X build leaves 420 bytes of RAM and triggers the low-memory warning, as the original AS7265x branch did.

## Test tools (`sensor/firmware/test_tools/`)

| Tool | Use |
|---|---|
| `i2cscan/` | Sketch. Prints the I2C addresses that answer, once per second at 250000 baud. Expect 0x68 (clock), 0x13 (VCNL4010 or VCNL4020), 0x30 (LP5562), 0x49 (AS7265X). |
| `ledtest/` | Sketch. Blink-coded LED test: 1 red blink then green, 2 then blue, 3 then all, 4 then green at 1 mA, 5 then blue at 1 mA. |
| `ledsteady/` | Sketch. Holds the LED on green at 5 mA, as a steady load for voltage measurements. |
| `read_serial.py` | Prints 6 seconds of raw serial output. Use with `i2cscan`. |
| `stream_test.py` | Runs the handshake, sends settings words given on the command line (for example `15,50,1`), and summarizes the data rows. |
| `gui_classes_test.py` | Drives the board through the GUI's `SerialCommunicator` and sensor panel classes. |
| `gerber_view.py` | Draws top and bottom copper from a Gerber folder for a chosen window in mm. |

The two LED sketches need `StatusLed.h` and `StatusLed.cpp` copied beside them from `OpenOBS-328/src/OpenOBS/`. The Python scripts need `pyserial` and have the serial port and the GUI repo path written in at the top. Run them with `uv run --no-project --with pyserial python <script>`.

## Serial protocol as it stands

```
sensor  $OPENOBS,<SN>*CS
GUI     $OPENOBS*CS
sensor  $SENSOR,<VCNL4010|VCNL4020|AS7265X>*CS
GUI     $SET,<unix time>,<interval s>,<delay s>,<flags>,<sensor words...>*CS
sensor  $SET,SUCCESS*CS
sensor  $FILE,OPEN,<name>*CS
sensor  HEADERS,time,millis,<sensor columns>,pressure,water_temp,battery
sensor  DATA,<values>
```

Flags: ambient 1, backscatter 2, pressure 4, water temperature 8. Sensor words after the flags:

- VCNL4010: IR LED current in mA.
- VCNL4020: IR LED current in mA, status LED on (1) or off (0).
- AS7265X: LED current in mA, gain, integration cycles.

## Open decisions

- [PI: should a VCNL read timeout report something other than 65535? That value is also the chip's saturation reading.]
- [PI: should the logger clock be UTC or local time? The GUI sends UTC, and the deploy guide says local.]
- [PI: status LED behavior. A heartbeat blink on each deployment wake-up is easy to add and costs some battery.]
- [PI: were existing calibrations collected in continuous sampling under the old firmware? See retest item 2.]
- The GUI logs `TURBINIT`, `PTINIT`, and `POWEROFF` as unknown messages.
- The GUI's hex upload now uses 57600 baud and is untested. It needs `avrdude` on the PATH.
- Vishay lists the VCNL4020 as "Not for New Designs" and names the VCNL3030X01 and VCNL4030X01 as alternatives.
- Hardware files on `origin/AS7265x` (3D prints, PCB docs) were not brought over to `pyGUI`.
