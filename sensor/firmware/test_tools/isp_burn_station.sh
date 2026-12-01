#!/bin/bash
# Hands-free bootloader burn station for OpenOBS-328 boards (ATmega328P, 8 MHz crystal).
#
# Runs until Ctrl-C. Touch the pogo adapter to a board and listen:
#   "burning"        contact made, burning now, hold still
#   "pass" + count   bootloader burned and verified, move to the next board
#   "fail, hold"     burn failed (usually lost contact). Keep or re-seat contact, it retries by itself
#   "already done"   this board already has the bootloader, nothing written
#
# Each board takes one poll plus one avrdude session. The session erases the chip,
# writes the bootloader, then writes the fuses. avrdude verifies every write.
# The low fuse is written last, so a low fuse of 0xf7 marks a finished board.
#
# Usage: isp_burn_station.sh [programmer_port]
# Programmer: Pro Micro running ArduinoISP_slow (see this folder).

PORT=${1:-/dev/cu.usbmodem101}
LFUSE=0xf7; HFUSE=0xd7; EFUSE=0xfd   # MiniCore:avr:328:clock=8MHz_external, BOD 2.7V, EEPROM kept
WANT_FUSES="$LFUSE $HFUSE $EFUSE"
FACTORY_FUSES="0x62 0xd9 0xff"   # a new chip. Burned on the first read. Anything else is read twice.
QUIET_SECS=6                  # ignore a finished board touched again within this many seconds

MINICORE="$HOME/Library/Arduino15/packages/MiniCore"
A=$(ls -d "$MINICORE"/tools/avrdude/*/ | tail -1)
HEX=$(ls "$MINICORE"/hardware/avr/*/bootloaders/urboot/atmega328p/watchdog_1_s/autobaud/uart0_rxd0_txd1/led+b5/urboot_atmega328p_pr_ee_ce.hex | tail -1)
AVR=("${A}bin/avrdude" -C "${A}etc/avrdude.conf" -c stk500v1 -P "$PORT" -b 19200 -p atmega328p)
LOG="$(cd "$(dirname "$0")" && pwd)/isp_burn_log.csv"

[ -x "${A}bin/avrdude" ] || { echo "MiniCore avrdude not found"; exit 1; }
[ -f "$HEX" ] || { echo "bootloader hex not found"; exit 1; }

# Speak a status word. A new word cuts off one still being spoken.
speak() { killall say 2>/dev/null; ( say -r 230 "$1" 2>/dev/null & ); }

# Prints the three fuses when the target answers with a valid signature, else nothing.
read_fuses() {
  "${AVR[@]}" -U lfuse:r:-:h -U hfuse:r:-:h -U efuse:r:-:h 2>/dev/null | grep -E '^0x' | tr '\n' ' ' | sed 's/ $//'
}

# One session: erase, bootloader, fuses. Exit status 0 means every write verified.
burn() {
  "${AVR[@]}" -e -U "flash:w:$HEX:i" -U "efuse:w:$EFUSE:m" -U "hfuse:w:$HFUSE:m" -U "lfuse:w:$LFUSE:m" >/dev/null 2>&1
}

# Status 0: bootloader present. 1: flash read back different. 2: could not tell (lost contact).
verify_flash() {
  local out
  out=$("${AVR[@]}" -U "flash:v:$HEX:i" 2>&1)
  echo "$out" | grep -q "bytes of flash verified" && return 0
  echo "$out" | grep -qi "mismatch" && return 1
  return 2
}

pass=0; fail=0; skipped=0; last_done=-999
summary() {
  echo
  echo "Session total: $pass passed, $fail failed attempts, $skipped already done. Log: $LOG"
  exit 0
}
trap summary INT
record() { echo "$(date '+%Y-%m-%d %H:%M:%S'),$1,$2" >> "$LOG"; }

echo "Burn station running on $PORT. Ctrl-C to stop."
echo "Ready."

while true; do
  # The programmer can drop off USB (cable bumped, or a pogo pin shorting 5V to ground).
  if [ ! -e "$PORT" ]; then
    speak "programmer disconnected"
    echo "Programmer $PORT is gone. Replug the Pro Micro."
    until [ -e "$PORT" ]; do sleep 1; done
    sleep 2
    speak "programmer ready"
    echo "Programmer back. Ready."
  fi
  f=$(read_fuses)
  [ "$(echo "$f" | wc -w)" -eq 3 ] || continue      # no board touching

  if [ "$f" = "$WANT_FUSES" ]; then
    # Finished board. Stay silent if it is the one just completed.
    [ $((SECONDS - last_done)) -lt "$QUIET_SECS" ] && { last_done=$SECONDS; continue; }
    verify_flash; v=$?
    if [ "$v" -eq 0 ]; then
      skipped=$((skipped + 1)); last_done=$SECONDS
      speak "already done"
      echo "ALREADY DONE. Nothing written."
      record already_done "$f"
      continue
    fi
    [ "$v" -eq 2 ] && continue                      # lost contact, look again
    echo "Fuses set but bootloader missing. Burning."
  elif [ "$f" != "$FACTORY_FUSES" ]; then
    # Unexpected fuses can be a garbled read. Burn only if a second read agrees.
    [ "$(read_fuses)" = "$f" ] || continue
  fi

  speak "burning"
  t0=$SECONDS
  if burn; then
    pass=$((pass + 1)); last_done=$SECONDS
    speak "pass $pass"
    echo "PASS  board $pass  ($((SECONDS - t0)) s)"
    record pass "$WANT_FUSES"
  else
    fail=$((fail + 1))
    speak "fail, hold"
    echo "FAIL  (was $f, $((SECONDS - t0)) s). Retrying while in contact."
    record fail "$f"
  fi
done
