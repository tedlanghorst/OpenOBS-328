// Holds the status LED on solid green at 5 mA. Nothing else happens.
#include <Wire.h>
#include "StatusLed.h"
StatusLed led;
void setup() { Wire.begin(); delay(100); led.setColor(0, 255, 0); }
void loop() {}
