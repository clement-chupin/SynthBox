# The firmware under QEMU (env:hwv2-emu)

HWV2's real firmware (the same Xtensa code, FreeRTOS on two cores, 2 MB of PSRAM, the real heaps) run on a PC by Espressif's QEMU, to
check it when no board is connected: does it boot, does the memory fit, do two tasks race, does a mode crash.

- `emu_hw.cpp` stands in for what QEMU does not emulate: the inputs (only the test bridge's), the codec, the I2S output (a ring drained by
  the clock); `emu.ini`'s `--wrap` flags cut the TFT's SPI, the LEDs' RMT, TinyUSB, the SD card's host and the ADC's calibration.
- Build: `~/.platformio/penv/bin/pio run -c emu/emu.ini -e hwv2-emu`. Run a tests/sim script: `~/.platformio/penv/bin/python tools/emu.py script.txt --log out.log`
  (the QEMU binary in `$GRV_QEMU`: https://github.com/espressif/qemu/releases; libslirp0's folder in `$GRV_QEMU_LIBS` if it is not installed).
- **Not a clock**: no cache, no cycle model. `prof` / `load` there compare two builds on one PC, never the board. No card: nothing that
  reads or writes files is checked. The internal heap reads ~43 KB more than the board's (the USB, SD, SPI and I2C drivers' part).
- Never flashed, never released.
