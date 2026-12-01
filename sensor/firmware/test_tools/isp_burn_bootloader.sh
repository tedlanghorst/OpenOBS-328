#!/bin/bash
# Loop ISP signature reads until 10 clean in a row, then burn the MiniCore
# 8 MHz external bootloader on the ATmega328P and read the fuses back.
PORT=${1:-/dev/cu.usbmodem101}
A="$HOME/Library/Arduino15/packages/MiniCore/tools/avrdude/8.0-arduino.1"
AVR=("$A/bin/avrdude" -C "$A/etc/avrdude.conf" -c stk500v1 -P "$PORT" -b 19200 -p atmega328p)
NEED=10
MAX=150

read_fuses() {
  "${AVR[@]}" -U lfuse:r:-:h -U hfuse:r:-:h -U efuse:r:-:h 2>&1 | grep -E '^0x' | tr '\n' ' '
}

streak=0
for i in $(seq 1 $MAX); do
  f=$(read_fuses)
  if [ "$(echo "$f" | wc -w)" -eq 3 ]; then
    streak=$((streak + 1))
    echo "read $i: OK   fuses $f  streak $streak/$NEED"
  else
    streak=0
    echo "read $i: FAIL (no contact)   streak 0/$NEED"
  fi
  [ "$streak" -ge "$NEED" ] && break
done

if [ "$streak" -lt "$NEED" ]; then
  echo "RESULT: gave up after $MAX reads without $NEED clean in a row. Nothing was written."
  exit 1
fi

echo
echo ">>> $NEED clean reads. HOLD THE ADAPTER STILL. Burning bootloader now..."
burned=0
for try in 1 2 3 4 5; do
  echo "--- burn attempt $try"
  if arduino-cli burn-bootloader -b MiniCore:avr:328:clock=8MHz_external -P arduinoasisp -p "$PORT" 2>&1 | tail -6; [ "${PIPESTATUS[0]}" -eq 0 ]; then
    burned=1
    break
  fi
  sleep 1
done

echo
echo "--- fuse readback (expect 0xf7 0xd7 0xfd)"
for k in 1 2 3 4 5; do
  f=$(read_fuses)
  [ -n "$f" ] && break
  sleep 1
done
echo "fuses: ${f:-unreadable}"
if [ "$burned" -eq 1 ]; then
  echo "RESULT: burn reported success."
else
  echo "RESULT: burn did NOT complete after 5 attempts."
fi
