#include <Wire.h>
void setup() { Serial.begin(250000); Wire.begin(); }
void loop() {
  Serial.print(F("SCAN:"));
  for (uint8_t a = 1; a < 127; a++) {
    Wire.beginTransmission(a);
    if (Wire.endTransmission() == 0) { Serial.print(F(" 0x")); Serial.print(a, HEX); }
  }
  Serial.println(F(" END"));
  delay(1000);
}
