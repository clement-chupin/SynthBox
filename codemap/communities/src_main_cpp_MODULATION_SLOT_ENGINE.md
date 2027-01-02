# src/main.cpp § MODULATION-SLOT ENGINE

src/main.cpp, lines 5113-5774, 29 functions.

> Generic LFO-style modulation, separate from and additive to the existing fxList[10] (TREMOLO) slot — that stays exactly as it is (simple, single-toggle, fixed-destination FX everyone already relies on). This engine exists for what that can't do: automate an ARBITRARY fxList[] param via the FX-overlay double-click UI, and drive the modular synth's small mod matrix. Modeled directly on TREMOLO's own tick shape (phase accumulator + depth gate + restore-on-deactivate) — see the loop() 10ms block below for that precedent. (The old dedicated "LFO" FX slot that used to sit at fxList[6] and modulate filter cutoff the same way was removed once this generic

Calls into: [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (27), [src/main.cpp § FX STATE](./src_main_cpp_FX_STATE.md) (21), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (8), [src/main.cpp § FX PUNCH (Sloop-style momentary punch-in effects)](./src_main_cpp_FX_PUNCH_Sloop_style_momentary_punch_in_effects.md) (7), [src/main.cpp § MIDI CLOCK (proposition 07)](./src_main_cpp_MIDI_CLOCK_proposition_07.md) (5), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (4), [ritual/core/rack.c](./ritual_core_rack_c.md) (3), [src/main.cpp](./src_main_cpp.md) (1)

Called from: [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (28), [src/main.cpp § OVERLAY KEY HANDLER](./src_main_cpp_OVERLAY_KEY_HANDLER.md) (9), [src/modes/mpc.inc](./src_modes_mpc_inc.md) (8), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (5), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (3), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (3), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (2), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (1), [src/project.inc](./src_project_inc.md) (1), [src/modes/dj.inc](./src_modes_dj_inc.md) (1), [src/modes/drums2.inc § DRUMS: the hooks](./src_modes_drums2_inc_DRUMS_the_hooks.md) (1), [src/modes/duo.inc](./src_modes_duo_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 5113 | `modDjvuNext(ModSlot &s)` |  | random |
| 5120 | `modWaveformSample(ModWaveShape shape, float phase, float shHold)` |  |  |
| 5132 | `modSlotAllocFxParam()` | Find a free general-purpose slot (0..3) for a new FX-param automation assignment, or -1. |  |
| 5137 | `modSlotFindFxParam(uint8_t fx, uint8_t param)` | Find the slot (if any) already automating this exact (fx,param) pair. |  |
| 5156 | `fxModEnsureSlot()` | Ensure a general-pool slot is bound to (fxSelected, s_fxModEditParam), allocating one via modSlotAllocFxParam() if needed. | modSlotAllocFxParam |
| 5184 | `resetFxLfo(uint8_t opt)` | Clears every gModSlots[] automation targeting this FX (all of its params) — used by double-clicking an FX slot in the grid. |  |
| 5205 | `filtResonances(float res, float paramMin, float paramMax, float &nativeR...)` | FILT's Res knob drives two independently-tuned resonance ranges off the SAME physical pot position (see the long comment where this used to be inlined, in ap... | fxOrderRemove, msgShow |
| 5214 | `fxCellPost(int c)` | A cell's module to the master chain: its values, on / off (off frees its instance). | audioLibFxSet, fxIsRand, fxOrderRemove, msgShow |
| 5222 | `applyFxEffect(uint8_t c, bool silent = false)` | cell c: the page's values stored, then sent | fxCellPost, fxCellStore |
| 5228 | `applyFxSys(uint8_t fx, bool silent = false)` |  | audioSetChorus, audioSetCompExtra, audioSetCompressor, audioSetCrush, audioSetDelayType, audioSetDrive, audioSetDuck, audioSetEq +16 |
| 5368 | `punchFxSlot(PunchKind kind)` | Which fxSys[] slot a given punch effect momentarily overrides — 255 for the 8 "looper" kinds (which bypass fxSys[] entirely, see punchKindIsLooper()) or anyt... |  |
| 5377 | `fxPunchNewestOnSlot(uint8_t idx)` |  | punchFxSlot, punchKindIsLooper |
| 5390 | `fxPunchEnter()` | Opens the punch-in overlay — called the instant the FX-trigger button is pressed (see fxTriggerBtn()) in every mode. | audioPunchPrepare |
| 5398 | `fxPunchCrushUpdate()` | BITCRUSH / ALIAS: a crusher on the final mix (audioPunchCrush()), not an fxSys[] slot any more — they used to be REP's wavefold at extreme gain, loud and harsh. | audioPunchCrush |
| 5412 | `fxPunchLooperUpdate()` | The looper kinds, combined (2026-11-24, "combiner plusieurs FX punch en même temps"): the newest LOOP / STUTTER held is the loop (another one pressed under i... | audioPunchSet, bpmF, fxPunchNewestOnSlot |
| 5437 | `fxPunchSetKind(PunchKind kind)` | An fxSys[]-based kind's own settings on its slot (the slot already active). | fxIsRand |
| 5485 | `fxPunchApply(uint8_t opt)` | Momentarily overrides fxSys[punchFxSlot(kind)] with this punch effect's own settings. | applyFxSys, fxOrderAdd, fxPunchCrushUpdate, fxPunchLooperUpdate, fxPunchSetKind, millis, punchFxSlot, punchKindIsLooper |
| 5522 | `fxPunchRevert(uint8_t opt)` | Restores whatever fxSys[punchFxSlot(...)] was before fxPunchApply() — exactly, whether that was off or already independently on (e.g. | applyFxSys, fxOrderRemove, fxPunchCrushUpdate, fxPunchLooperUpdate, fxPunchNewestOnSlot, fxPunchSetKind, millis, punchFxSlot +1 |
| 5566 | `fxPunchExit()` | Called when the FX-trigger button itself is released after having held long enough to enter punch mode — reverts whatever's still held (releasing the grid ke... | fxPunchRevert |
| 5577 | `fxTriggerBtn(AppMode m)` | Which physical button opens OVERLAY_FX in this mode, if any (-1 = this mode has no FX overlay at all) — FX's own trigger button varies per mode (whatever slo... |  |
| 5618 | `modExcursion(float sample, float base, float mn, float mx)` | Returns the (unscaled-by-depth) excursion from `base` for a modulation sample in [-1,+1], sized so that sample=+1 reaches exactly `mx` and sample=-1 reaches ... |  |
| 5632 | `modUsesAmbientBase()` | MODDEST_MOD_WTPOS_B: the modular synth's one LFO destination for this MVP — wobbles osc B's wavetable morph position around its pot-set base (modOscBPos), gi... |  |
| 5635 | `modSlotApplyDirect(ModSlot &s, float sample)` |  | audioModularSetWtPos, modExcursion, modUsesAmbientBase |
| 5643 | `modSlotRestore(ModSlot &s)` |  | audioModularSetWtPos, fxCellPost, modUsesAmbientBase |
| 5652 | `modSlotsTick10ms()` |  | fxCellPost, modDjvuNext, modExcursion, modSlotApplyDirect, modSlotRestore, modWaveformSample, rack_mparam_is_continuous, rack_mparam_norm +2 |
| 5694 | `applyAllFx()` |  | applyFxEffect, applyFxSys |
| 5704 | `fmtFloat(char* dst, size_t sz, float v)` |  |  |
| 5718 | `fxPotDeltaApply(uint8_t fx, uint8_t p)` | Relative FX parameter editing from P4-P7 (pots[3+p]). | fmtFloat, fxCellEnumN, fxLibFormat, grvClamp, potPopupShow |
| 5747 | `applyFxPots(uint8_t fx)` | Applies all 4 P4-P7 pots against the given effect's own params (same loop duplicated at every "FX active" call site across the per-mode pot-dispatch switch —... | applyFxEffect, fxPotDeltaApply, potPopupShow |
