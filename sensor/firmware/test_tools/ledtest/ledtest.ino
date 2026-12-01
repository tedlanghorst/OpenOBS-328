// Diagnostic: short red blinks announce which phase comes next.
//   1 blink  -> GREEN only, 4 s
//   2 blinks -> BLUE only, 4 s
//   3 blinks -> RED + GREEN + BLUE, 4 s
//   4 blinks -> GREEN only at 1 mA, 4 s
//   5 blinks -> BLUE only at 1 mA, 4 s
// then 4 s off before repeating.
#include <Wire.h>
#include "StatusLed.h"
StatusLed led;
void announce(uint8_t n) {
  for (uint8_t i = 0; i < n; i++) { led.setColor(255, 0, 0); delay(150); led.off(); delay(350); }
  delay(1000);
}
void phase(uint8_t n, uint8_t r, uint8_t g, uint8_t b) {
  announce(n); led.setColor(r, g, b); delay(4000); led.off(); delay(2000);
}
// Same as phase(), but with the LED current lowered to 1 mA on all channels.
void lowCurrentPhase(uint8_t n, uint8_t r, uint8_t g, uint8_t b) {
  announce(n); led.setColor(r, g, b);
  for (uint8_t reg = 0x05; reg <= 0x07; reg++) {   // B, G, R current registers
    Wire.beginTransmission(0x30); Wire.write(reg); Wire.write(10); Wire.endTransmission();
  }
  delay(4000); led.off(); delay(2000);
}
void setup() { Wire.begin(); }
void loop() {
  phase(1, 0, 255, 0);
  phase(2, 0, 0, 255);
  phase(3, 255, 255, 255);
  lowCurrentPhase(4, 0, 255, 0);
  lowCurrentPhase(5, 0, 0, 255);
  delay(4000);
}
