# src/main.cpp § MODULATION-SLOT ENGINE

src/main.cpp, lines 4940-5593, 27 functions.

> Generic LFO-style modulation, separate from and additive to the existing fxList[10] (TREMOLO) slot — that stays exactly as it is (simple, single-toggle, fixed-destination FX everyone already relies on). This engine exists for what that can't do: automate an ARBITRARY fxList[] param via the FX-overlay double-click UI, and drive the modular synth's small mod matrix. Modeled directly on TREMOLO's own tick shape (phase accumulator + depth gate + restore-on-deactivate) — see the loop() 10ms block below for that precedent. (The old dedicated "LFO" FX slot that used to sit at fxList[6] and modulate filter cutoff the same way was removed once this generic

Calls into: [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (26), [src/main.cpp § FX STATE](./src_main_cpp_FX_STATE.md) (17), [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (8), [src/main.cpp § MIDI CLOCK (proposition 07)](./src_main_cpp_MIDI_CLOCK_proposition_07.md) (5), [src/main.cpp § FX PUNCH (Sloop-style momentary punch-in effects)](./src_main_cpp_FX_PUNCH_Sloop_style_momentary_punch_in_effects.md) (5), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (2)

Called from: [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (41), [src/main.cpp § OVERLAY KEY HANDLER](./src_main_cpp_OVERLAY_KEY_HANDLER.md) (9), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (7), [src/modes/mod.inc](./src_modes_mod_inc.md) (4), [src/main.cpp § TRIBE — an Electribe-style rhythm machine (the owner, 2026-11-21)](./src_main_cpp_TRIBE_an_Electribe_style_rhythm_machine_the_owner_2026_11_21.md) (3), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (3), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (3), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (2), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (1), [src/project.inc](./src_project_inc.md) (1), [src/modes/beat.inc](./src_modes_beat_inc.md) (1), [src/modes/dj.inc](./src_modes_dj_inc.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 4940 | `modDjvuNext(ModSlot &s)` |  | random |
| 4947 | `modWaveformSample(ModWaveShape shape, float phase, float shHold)` |  |  |
| 4959 | `modSlotAllocFxParam()` | Find a free general-purpose slot (0..3) for a new FX-param automation assignment, or -1. |  |
| 4964 | `modSlotFindFxParam(uint8_t fx, uint8_t param)` | Find the slot (if any) already automating this exact (fx,param) pair. |  |
| 4983 | `fxModEnsureSlot()` | Ensure a general-pool slot is bound to (fxSelected, s_fxModEditParam), allocating one via modSlotAllocFxParam() if needed. | modSlotAllocFxParam |
| 5011 | `resetFxLfo(uint8_t opt)` | Clears every gModSlots[] automation targeting this FX (all of its params) — used by double-clicking an FX slot in the grid. |  |
| 5032 | `filtResonances(float res, float paramMin, float paramMax, float &nativeR...)` | FILT's Res knob drives two independently-tuned resonance ranges off the SAME physical pot position (see the long comment where this used to be inlined, in ap... |  |
| 5038 | `applyFxEffect(uint8_t fx, bool silent = false)` |  | audioSetChorus, audioSetCompExtra, audioSetCompressor, audioSetCrush, audioSetDelayType, audioSetDrive, audioSetDuck, audioSetEq +16 |
| 5176 | `punchFxSlot(PunchKind kind)` | Which fxList[] slot a given punch effect momentarily overrides — 255 for the 8 "looper" kinds (which bypass fxList[] entirely, see punchKindIsLooper()) or an... |  |
| 5185 | `fxPunchNewestOnSlot(uint8_t idx)` |  | punchFxSlot, punchKindIsLooper |
| 5200 | `fxPunchEnter()` | Opens the punch-in overlay — called the instant the FX-trigger button is pressed (see fxTriggerBtn()) for every mode except MODE_GROOVE's B2 (which still del... | audioPunchPrepare |
| 5208 | `fxPunchCrushUpdate()` | BITCRUSH / ALIAS: a crusher on the final mix (audioPunchCrush()), not an fxList[] slot any more — they used to be REP's wavefold at extreme gain, loud and ha... | audioPunchCrush |
| 5222 | `fxPunchLooperUpdate()` | The looper kinds, combined (2026-11-24, "combiner plusieurs FX punch en même temps"): the newest LOOP / STUTTER held is the loop (another one pressed under i... | audioPunchSet, bpmF, fxPunchNewestOnSlot |
| 5247 | `fxPunchSetKind(PunchKind kind)` | An fxList[]-based kind's own settings on its slot (the slot already active). |  |
| 5293 | `fxPunchApply(uint8_t opt)` | Momentarily overrides fxList[punchFxSlot(kind)] with this punch effect's own settings. | applyFxEffect, fxOrderAdd, fxPunchCrushUpdate, fxPunchLooperUpdate, fxPunchSetKind, millis, punchFxSlot, punchKindIsLooper |
| 5330 | `fxPunchRevert(uint8_t opt)` | Restores whatever fxList[punchFxSlot(...)] was before fxPunchApply() — exactly, whether that was off or already independently on (e.g. | applyFxEffect, fxOrderRemove, fxPunchCrushUpdate, fxPunchLooperUpdate, fxPunchNewestOnSlot, fxPunchSetKind, millis, punchFxSlot +1 |
| 5374 | `fxPunchExit()` | Called when the FX-trigger button itself is released after having held long enough to enter punch mode — reverts whatever's still held (releasing the grid ke... | fxPunchRevert |
| 5385 | `fxTriggerBtn(AppMode m)` | Which physical button opens OVERLAY_FX in this mode, if any (-1 = this mode has no FX overlay at all) — FX's own trigger button varies per mode (whatever slo... |  |
| 5424 | `modExcursion(float sample, float base, float mn, float mx)` | Returns the (unscaled-by-depth) excursion from `base` for a modulation sample in [-1,+1], sized so that sample=+1 reaches exactly `mx` and sample=-1 reaches ... |  |
| 5438 | `modUsesAmbientBase()` | MODDEST_MOD_WTPOS_B: the modular synth's one LFO destination for this MVP — wobbles osc B's wavetable morph position around its pot-set base (modOscBPos), gi... |  |
| 5441 | `modSlotApplyDirect(ModSlot &s, float sample)` |  | audioModularSetWtPos, modExcursion, modUsesAmbientBase |
| 5449 | `modSlotRestore(ModSlot &s)` |  | applyFxEffect, audioModularSetWtPos, modUsesAmbientBase |
| 5458 | `modSlotsTick10ms()` |  | applyFxEffect, modDjvuNext, modExcursion, modSlotApplyDirect, modSlotRestore, modWaveformSample, random |
| 5514 | `applyAllFx()` |  | applyFxEffect |
| 5521 | `fmtFloat(char* dst, size_t sz, float v)` |  |  |
| 5535 | `fxPotDeltaApply(uint8_t fx, uint8_t p)` | Relative FX parameter editing from P4-P7 (pots[3+p]). | fmtFloat, fxEnumName, potPopupShow |
| 5566 | `applyFxPots(uint8_t fx)` | Applies all 4 P4-P7 pots against the given effect's own params (same loop duplicated at every "FX active" call site across the per-mode pot-dispatch switch —... | applyFxEffect, fxPotDeltaApply, potPopupShow |
