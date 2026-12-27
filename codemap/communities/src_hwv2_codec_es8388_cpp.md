# src/hwv2/codec_es8388.cpp

src/hwv2/codec_es8388.cpp, lines 37-162, 9 functions.

> GrvEP-mini: ported from SevenistSynth_RitualMachine framework/boards/hwv2/codec_es8388.cpp (2026-11-23), its pins from HWConfig.h. The ES8388 codec of the second prototype (U6 on GRV-mini, Audio.kicad_sch), playback only: the DAC and its four outputs. The ADC is off. Wiring, read from the PCB file: - The control port is on the board's I2C bus (SDA GP13, SCL GP14), with CE tied to ground, so its address is 0x10. The bus is shared with the key scanner, whose task already runs; Arduino's Wire takes a lock around each transfer, so the two never mix. - The audio side: MCLK on GP15 (net BCK, through R33, 220 R). SCLK on GP17 (net SCK), DSDIN on GP18 (net DOUT), LRCK on GP33, and ASDOUT on GP34 (net DIN), each through RN2 (33 R).

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (6)

Called from: [src/project.inc](./src_project_inc.md) (5), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (4), [src/main.cpp § LANGUAGE](./src_main_cpp_LANGUAGE.md) (4), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (3), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (3), [include/img_fit.h](./include_img_fit_h.md) (3), [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (2), [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (2), [src/modes/lignes.inc](./src_modes_lignes_inc.md) (2), [src/audio_out_esp32.cpp](./src_audio_out_esp32_cpp.md) (1), [src/modes/duo.inc](./src_modes_duo_inc.md) (1), [src/modes/hpcal.inc](./src_modes_hpcal_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 37 | `out_reg(int db)` | 0x1E = 0 dB, 1.5 dB a step; 4 = 0x21, +4.5 the max |  |
| 43 | `put(uint8_t reg, uint8_t v)` |  | write |
| 50 | `get(uint8_t reg)` |  | write |
| 61 | `held_low(int pin)` | (the friend's 096222f, 2026-11-25) A line held low: low at every look for 20 ms. | delay, digitalRead |
| 72 | `codec_es8388_start(int sample_rate)` |  | delay, digitalRead, get, held_low, out_reg, put |
| 137 | `codec_es8388_outputs(bool jack)` | The outputs on / off (2026-12-02, PARAM's SORTIES): DACPOWER's LOUT1 ROUT1 LOUT2 ROUT2 bits (0x20 0x10 0x08 0x04). | put |
| 141 | `codec_es8388_mute(bool mute)` |  | put |
| 147 | `codec_es8388_input(int sel, int gainDb)` | MODE_MICRO: which of the codec's inputs (1 or 2: which is the mic and which the line in is not in the friend's repo: the mode lets the owner find it) and the... | put |
| 155 | `codec_es8388_dual(int gainADb, int gainBDb)` | MODE_DUO (2026-12-01): two devices at once, the left ADC on input 1 (LIN1), the right one on input 2 (RIN2: ADCCONTROL2 LINSEL 00, RINSEL 01), each its own P... | put |
