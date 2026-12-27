# src/modes/hpcal.inc

src/modes/hpcal.inc, lines 45-477, 39 functions.

> MODE_HPCAL ("HP") — the speaker's calibration (2026-12-14, the owner: "dans le mode DRUMS, certains éléments sonnent mal, agressent l'oreille [...] le haut parleur ne restitue pas de manière égale les différentes fréquences. [...] un mode de réglage, où on pourra jouer des sons, et à l'aide d'un micro branché sur l'entrée du synthé, vérifier le hp, et régler si nécessaire un eq global pour le hp"). A microphone on the device's input (MICRO's input 1 / 2, its gain) listens to the speaker. F1 MESURE: a sine stepped over 29 points (100 Hz .. 12.8 kHz, a quarter octave apart) played alone through the output (the rest muted, the EQ bypassed), each measured at the input by correlation (audioCalMeasure*(): the tone's own level, the noise rejected); the curve relative to its 300 Hz - 4 kHz median, then the EQ (SPK_EQ_BANDS peaking bands, 125 Hz .. 11 kHz, half an octave apart) fitted to bring...

Calls into: [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (52), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (13), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (9), [src/hwv2/color_hwv2.cpp](./src_hwv2_color_hwv2_cpp.md) (4), [include/grv_color.h](./include_grv_color_h.md) (4), [src/hwv2/codec_es8388.cpp](./src_hwv2_codec_es8388_cpp.md) (1), [src/modes/micro.inc](./src_modes_micro_inc.md) (1), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (1), [src/modes/drums2.inc § DRUMS: POLY (2026-12-18, POLY merged here)](./src_modes_drums2_inc_DRUMS_POLY_2026_12_18_POLY_merged_here.md) (1), [src/modes/drums2.inc § DRUMS: the hits](./src_modes_drums2_inc_DRUMS_the_hits.md) (1), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (1), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (1)

Called from: [simulator/sim_test.cpp](./simulator_sim_test_cpp.md) (14), [src/hw_test.cpp](./src_hw_test_cpp.md) (7), [src/modes/param_eq.inc](./src_modes_param_eq_inc.md) (7), [src/main.cpp § THEMES](./src_main_cpp_THEMES.md) (4), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (2), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (2), [src/main.cpp § PRESET PATTERNS](./src_main_cpp_PRESET_PATTERNS.md) (1), [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 45 | `hcPtHz(int i)` |  |  |
| 52 | `hcPga()` | The microphone's gain set by the sweep itself (2026-12-15, the owner: "l'entrée est trop boostée"; |  |
| 55 | `hcSave()` |  | begin |
| 61 | `hcApply()` |  | audioSpkEqSet, millis |
| 62 | `hcSetEqOn(bool on)` | (PARAM's CALIBRATION line; saved by hcSave() from grvSettingsSave()) | audioSpkEqSet |
| 63 | `hcEqOn()` |  |  |
| 64 | `hcHasEq()` |  |  |
| 65 | `hcEqBands()` |  | hcFit, hcMeasFromReport |
| 69 | `hcLoad()` | at boot (setup()): the EQ the flash holds | audioSpkEqSet, begin, hcFit, hcMeasFromReport, hcSave |
| 81 | `hcInputApply()` | the microphone: MICRO's input path, no monitor (the speaker would feed it back), no gate | audioInputSetChannel, audioInputSetGain, audioInputSetGate, audioInputSetGateAuto, audioInputSetMonitor, codec_es8388_input |
| 88 | `hcTargetDb(float hz)` |  |  |
| 93 | `hcFit()` | The EQ fitted to the measurement: the wanted correction at each point (the target minus the curve; | audioSpkEqBandHz, audioSpkEqResponseDb, audioSpkProtHpHz, audioSpkProtResponseDb, hcPtHz, hcTargetDb |
| 123 | `hcSignals()` | what the output plays: the sweep's tone, the pink noise or the band's tone, else the instrument | audioCalTone, audioSpkEqBandHz |
| 129 | `hcSweepStart(bool verify)` |  | audioCalMeasureStart, audioCalTone, audioSpkCalBypass, audioSpkEqSet, millis |
| 139 | `hcSweepStop()` |  | audioCalTone, audioSpkCalBypass, audioSpkEqSet, hcReportPrint |
| 153 | `hcQ10(float db)` |  |  |
| 154 | `hcReportLoad(HcRep& r)` |  | begin |
| 159 | `hcMeasFromReport()` | the last MESURE's curve back from the report (s_hcMeas), false: none kept | hcReportLoad |
| 169 | `hcProtRefit()` | PARAM's protection changed (main.cpp's grvSettingsSave(), 0.8 s after the last turn): the EQ fitted again for it from the last MESURE (the one in memory, els... | audioSpkEqSet, hcFit, hcMeasFromReport, hcSave |
| 174 | `hcReportSave(bool verify, float ref)` |  | audioMasterVolume, begin, hcPga, hcQ10, hcReportLoad, hcReportPrint |
| 198 | `hcReportPrint(void (*line)(const char*))` | the report as text, a line a call (the serial log, the bridge's "hcreport", the runner's); | hcPtHz, hcReportLoad |
| 222 | `hcSweepDone()` |  | hcApply, hcFit, hcPtHz, hcReportSave, hcSweepStop, msgShow |
| 239 | `hcSweepTick()` |  | audioCalMeasureGet, audioCalMeasureHarm, audioCalMeasurePeakDb, audioCalMeasureStart, audioCalTone, hcInputApply, hcPga, hcPtHz +3 |
| 288 | `hcLabels()` |  |  |
| 289 | `hcEnter(uint8_t prev)` |  | audioSpkEqSet, dxEnsure, hcInputApply |
| 296 | `hcExit(uint8_t next)` |  | audioCalTone, hcSave, hcSweepStop |
| 303 | `hcPlay()` | F1: MESURE (again: stopped) | hcSweepStart, hcSweepStop, msgShow |
| 307 | `hcButton(uint8_t btn, bool pressed)` |  | hcApply, hcSignals, hcSweepStart, hcSweepStop, msgShow |
| 320 | `hcModeBtn(int i, char* lbl, size_t n, bool act)` | HWV2's B1..B3 (hwv2ModeBtn()) | hcApply, hcFit, hcInputApply, hcSignals, millis |
| 327 | `hcKey(uint8_t row, uint8_t col, bool pressed)` | DRUMS's 16 drums (its bank of 8: rows 1-2, the other: rows 3-4) | dxHit |
| 332 | `hcPots()` |  | hcApply, hcInputApply, hcSignals, millis, potAcc |
| 347 | `hcPotLive(int i, char* out, size_t n, float* norm)` |  | audioSpkEqBandHz, potEnum |
| 357 | `hcTick()` |  | audioInputPeak, hcApply, hcSave, hcSweepTick, millis, msgShow |
| 376 | `hcX(float hz)` | The screen: the curves over 100 Hz .. |  |
| 377 | `hcDraw(char* buf, size_t bufN)` |  | abs, audioSpkEqBandHz, audioSpkEqResponseDb, colBgBegin, colBgRect, colRect, hcPtHz, hcX |
| 436 | `hcLeds()` |  | crdToIdx |
| 446 | `simtHpcal(int k)` | The test runner's view (simulator/sim_test.cpp: hcmeas, hceqmin, hceqminhz, hceqon, hcvermax, hcstate, hcver, hcmeasmax, hcgain) | audioSpkEqBandHz, audioSpkProtResponseDb, hcPtHz, hcTargetDb |
| 470 | `simtHpcalSet(int band, float db)` | The runner's / bridge's "hcset BAND DB" (-1: every band): the EQ on, live, NEVER saved to the flash (a board test must not change the owner's EQ; | audioSpkEqSet |
| 476 | `simtHpcalReport(void (*line)(const char*))` | The bridge's / runner's "hcreport": the report kept in the flash, a line a call (READ ONLY: nothing played, nothing written) | hcReportPrint |
