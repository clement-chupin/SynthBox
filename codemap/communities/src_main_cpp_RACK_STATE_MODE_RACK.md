# src/main.cpp § RACK STATE (MODE_RACK)

src/main.cpp, lines 2144-3089, 72 functions.

> ---- MODE_FELUCA ("FM1"): the FM-1 custom firmwares' instruments and a 16-step pattern (felucca_host.h) ---- 128 instruments in 8 categories (src/fm1_bank.inc: Felucca's factory sounds, Baud Girl's VA pack and GrvEP's own on their engines; the owner, 2026-11-13). Template SYNTH: P2 = the instrument (all of them in a row), click = the next category P3 = BPM (as everywhere)   P4-P7 = its engine's four knobs (Felucca's HOME knobs; VA: Cutoff, Res, Env, Decay) B1 = FX   B2 = play / stop the pattern   B3 = record on / off   B2 + B3 held together = clear   B4 = octave JX left / right = the previous / next of the 4 patterns, JY down held = clear it (the owner, 2026-11-13: the joystick for the sequencer)

Calls into: [src/modes/rack_seq.inc](./src_modes_rack_seq_inc.md) (49), [src/modes/drums2.inc § DRUMS: the sequencer](./src_modes_drums2_inc_DRUMS_the_sequencer.md) (31), [src/main.cpp § SS2 STATE](./src_main_cpp_SS2_STATE.md) (29), [ritual/core/rack.c](./ritual_core_rack_c.md) (26), [src/modes/tracks.inc](./src_modes_tracks_inc.md) (20), [src/felucca_host.c](./src_felucca_host_c.md) (19), [src/modes/mpc.inc](./src_modes_mpc_inc.md) (16), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (12), [src/audio_engine.cpp § DX7 (FM2's sound since 2026-12-11)](./src_audio_engine_cpp_DX7_FM2_s_sound_since_2026_12_11.md) (11), [src/modes/siren.inc](./src_modes_siren_inc.md) (11), [src/main.cpp § SAMPLE BROWSER](./src_main_cpp_SAMPLE_BROWSER.md) (10), [src/modes/polyr.inc](./src_modes_polyr_inc.md) (8)

Called from: [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (28), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (21), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (18), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (8), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (8), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (8), [src/arp_menu.inc](./src_arp_menu_inc.md) (6), [src/scale_menu.inc](./src_scale_menu_inc.md) (6), [src/modes/siren.inc](./src_modes_siren_inc.md) (6), [src/freeze_ui.inc](./src_freeze_ui_inc.md) (5), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (4), [src/modes/jam.inc](./src_modes_jam_inc.md) (4)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 2144 | `fmFindInst(const char* name, int dflt)` | ---- MODE_FELUCA ("FM1"): the FM-1 custom firmwares' instruments and a 16-step pattern (felucca_host.h) ---- 128 instruments in 8 categories (src/fm1_bank.in... | fe_inst_count, fe_inst_name |
| 2145 | `fmTracksInit()` | setup(), after psramTablesInit(): the tracks' defaults | audioDxFind |
| 2156 | `fmOct(uint8_t t)` |  |  |
| 2200 | `fm1Count()` | (FM2 = DX7: its 128 patches, no kit)   // (FM2: the synths: the kits take the drums' / the sample keys) | audioDxCount, fe_inst_count |
| 2201 | `fm1IsKit(int i)` |  | fe_inst_count |
| 2202 | `fm1Kit(int i)` | 0..FM1_GEN_KITS-1 generated, then the SD ones | fe_inst_count |
| 2203 | `fm1Name(int i)` |  | audioDxName, fe_inst_name, fm1IsKit, fm1Kit |
| 2211 | `fm1CatName(int i)` | FM2 = DX7: its 128 patches in the four banks of 32 they came in | fe_cat_name, fe_inst_cat, fm1IsKit |
| 2213 | `fmKnobLabel(int k)` | K1-K4's names / ranges for the track shown: FM1 its instrument's engine's, FM2 the DX7's (audioDxKnob*) | audioDxKnobLabel, fe_inst_engine, fe_knob_label |
| 2214 | `fmKnobRange(int k, int *mn, int *mx)` |  | audioDxKnobRange, fe_inst_engine, fe_knob_range |
| 2215 | `fm1KeySlot(uint8_t row, uint8_t col)` |  | isAudioFile |
| 2219 | `fm1ScanDir(const String &path, int depth)` | The folders with at least two audio files, under /sample (or the root without it), two levels deep. | isAudioFile |
| 2246 | `fm1ScanKits()` | Once, when first needed (an SD kit reached with P2 / the click, the B4 browser), not at every entry into FM1: even without opening the files it is ~1.2 s on ... | fm1ScanDir, smpBigAlloc |
| 2257 | `fm1SdKitLoad(int k)` | SD kit k on the sample keys: its first 32 audio files, in name order. | audioClearAllKeys, audioKeysBorrow, audioLoadKey, isAudioFile, potPopupShow, sdListDir |
| 2285 | `fm1NoFiles(const char *)` | B4 on a kit: the SD card's folders, one to pick as the bank (the owner, 2026-11-13: "le bouton d'octave permette d'aller parcourir les dossiers de la carte S... |  |
| 2286 | `fm1BrowseOpen()` |  | fm1Kit, fm1ScanKits, msgShow, sdListDir |
| 2302 | `fm1BrowseEnter()` |  | feApplySound, sdListDir |
| 2316 | `fm1BrowsePick()` |  | audioFeAllOff, fe_inst_count, fm1SdKitLoad, msgShow, smpBigAlloc |
| 2336 | `fm1KitsRelease()` | FM1 left: the keys back to SAMPL / SAMPS | audioKeysReturn, fxRandFm |
| 2341 | `fmNoteOn(uint8_t t, uint8_t note, uint8_t vel)` |  | audioDrumLegacyHit, audioFeNoteOn, audioKeyLoaded, audioPlayKey, fm1IsKit, fm1Kit, fxRandFm |
| 2353 | `fmNoteOff(uint8_t t, uint8_t note)` | the kits' hits are one-shots | audioFeNoteOff, fm1IsKit, fmNoteOn |
| 2356 | `feApplySound()` |  | audioFeAllOff, audioFeLoad, fe_inst_count, fm1Count, fm1IsKit, fm1Kit, fm1ScanKits, fm1SdKitLoad |
| 2368 | `fmPatternRelease(uint8_t t)` |  | fmNoteOff |
| 2372 | `fm1SeqClear()` |  | fmSi |
| 2391 | `fm1ClearAskOpen(uint8_t si = 2)` |  | arSeqTake, dxCurPat, dxEnsure, dxGestCopy, dxGestLiveNext, dxGestPick, dxGestQueueNow, dxGestSetNow +101 |
| 2521 | `frzMuted(int u)` | The tracks' cache (2026-12-27, src/freeze_ui.inc): a unit whose loop is heard: its sequencer keeps its place and asks for no note | frzHash, frzHeard, frzKeyTouch, frzLcm, frzSilence, frzStep, frzTick, hwTestSession +12 |
| 2537 | `fm1ClearAskClose(bool validate)` |  | bigPopupShow, dxPatClear, fm1SeqClear, geNewPop, mpPatClear, msgShow, pyPatClear, rkPatClear +3 |
| 2556 | `fm1PatSelect(int p)` | Another pattern: the notes of this one end, the step goes on (a switch in time). | fmSi, seqPatSelect |
| 2563 | `fmQueueAny(uint8_t t, uint8_t p)` | any of GEST's 8 (MASTER): the same rule, track t | fmSi, seqPatSelect |
| 2570 | `fmQueueApply(uint8_t t)` | At the bar's start (the shared tick, before the step plays): the queued pattern takes over, from its step 1. | fmSi, seqAbsStep, seqPatSelect |
| 2578 | `fm1Pages()` | The pages (16 steps each) and the length: B2 held + the joystick (the owner, 2026-11-25). | fm1CurLen |
| 2579 | `fm1ShownPage()` |  | fm1Pages |
| 2584 | `fm1PageStep(int d)` | from SUIVI: the page next to the one shown (wrapping); past the last / first: SUIVI | bigPopupShow, fm1Pages, fm1ShownPage |
| 2598 | `fm1CursorMove(int d)` | The cursor a step left / right (the joystick alone, JX), wrapping on the pattern's length; | fm1CurLen |
| 2605 | `fm1StepHasNote(const Fm1Step& x)` |  |  |
| 2608 | `fm1LenChange(bool twice)` | x2: the pattern twice as long; | bigPopupShow, fm1CurLen, fm1Pages, fm1StepHasNote |
| 2631 | `fm1NextCategory()` | The click: the first instrument of the next category. | audioFeAllOff, feApplySound, fe_cat_count, fe_inst_cat, fe_inst_count, fm1CatName, fm1IsKit, fm1Name +1 |
| 2644 | `fm1InitPatterns()` | The factory patterns, in A minor as the other sequencers' (initGestPresets()): pattern 1 empty (as every mode's, the owner 2026-11-13), then an arpeggio, the... | put |
| 2674 | `fmStepPlay(uint8_t t)` | From the shared sequencer tick, at each new drum2Step (BPM, or the computer's MIDI clock): end the notes whose length ran out, then start the step's own (GES... | arSeqTake, fm1IsKit, fmNoteOff, fmNoteOn, fmOct, fmPatOf, fmPos, fmQueueApply +3 |
| 2697 | `fmChase(uint8_t t)` | The notes under way started again (the cache gives the track back to its engine), the oldest first | fmLen, fmNoteOn, fmOct, fmPatOf, fmPos, fmSi |
| 2714 | `fm1StepRecord(uint8_t note, uint8_t vel)` | A key while recording: stored on the nearest step (this one, or the next when past its half), length set at release. | fm1CurLen, fm1StepHasNote, fmSi, seqStepPut, seqStepRemapMask |
| 2742 | `stepJoyRepeat(float jx)` | Held notes in step entry (2026-12-22, the owner: "si je veux enregistrer des notes maintenues, que je fasse REC on, je maintiens les notes, et je me déplace ... | millis |
| 2750 | `fm1StepExtend(int d)` |  | fm1CurLen, grvClamp, max |
| 2762 | `fm1StepJoy(float jx)` |  | fm1CursorMove, fm1StepExtend, stepJoyRepeat |
| 2766 | `fm1RecordPress(uint8_t row, uint8_t col, uint8_t note, uint8_t vel)` |  | bpmF, fm1CurLen, fm1StepRecord, fmSi, millis, seqStepPut, seqStepRemapKeys |
| 2780 | `fm1RecordRelease(uint8_t row, uint8_t col)` |  | bpmF, fm1CurLen, millis |
| 2831 | `rackPresetOsc(rack_t *r, int row, int wave, int coarse = 0, int fine = 0)` | Factory racks (the owner, 2026-11-13: "des presets au mode RACK, me permettant de tester facilement plusieurs pipelines"): the menu's last family, PRESET, re... | rack_insert_row |
| 2837 | `rackPresetAdd(rack_t *r, int row, module_type_t t)` |  | rack_add_m, rack_insert_row |
| 2841 | `rackPresetFilter(rack_t *r, int row, int type, float cut, float res, float...)` |  | rackPresetAdd |
| 2849 | `rackPresetAim(rack_t *r, int mod, int tgt, int param, float depth)` | A modulator (LFO / ENV / an OSC) aimed at `param` of the module in slot `tgt`, at `depth` (the target's unit). | rack_depth_index |
| 2856 | `rackPresetAcid(rack_t *r)` | saw -> ladder low-pass, high resonance, short envelope -> saturator; delay | rackPresetAdd, rackPresetFilter, rackPresetOsc, rack_clear |
| 2865 | `rackPresetSupersaw(rack_t *r)` | the SSaw engine -> LP24; chorus and reverb on the sum | rackPresetAdd, rackPresetFilter, rackPresetOsc, rack_clear |
| 2875 | `rackPresetPluck(rack_t *r)` | the Karplus string engine -> low-pass; a ping-pong delay | rackPresetAdd, rackPresetFilter, rackPresetOsc, rack_clear |
| 2882 | `rackPresetFmBell(rack_t *r)` | two sines: the second (muted, +19 st) modulates the first's pitch; an envelope on that depth | rackPresetAdd, rackPresetAim, rackPresetOsc, rack_clear |
| 2891 | `rackPresetBranches(rack_t *r)` | branch 1: saw -> low-pass; branch 2: pulse an octave up -> high-pass; a delay on the mix | rackPresetAdd, rackPresetFilter, rackPresetOsc, rack_clear |
| 2901 | `rackPresetPad(rack_t *r)` | two detuned saws -> low-pass swept by a slow LFO; ensemble and a long reverb | rackPresetAdd, rackPresetAim, rackPresetFilter, rackPresetOsc, rack_clear |
| 2913 | `rackPresetModal(rack_t *r)` | the Modal engine -> a tuned resonator a fifth up; reverb | rackPresetAdd, rackPresetOsc, rack_clear |
| 2921 | `rackPresetRing(rack_t *r)` | triangle -> ring modulator -> phaser (per voice); reverb | rackPresetAdd, rackPresetOsc, rack_clear |
| 2930 | `rackPresetVowel(rack_t *r)` | the Vowel engine, its morph swept by an LFO; chorus | rackPresetAdd, rackPresetAim, rackPresetOsc, rack_clear |
| 2939 | `rackPresetCrush(rack_t *r)` | pulse -> bit crusher -> low-pass with an envelope -> cabinet | rackPresetAdd, rackPresetFilter, rackPresetOsc, rack_clear |
| 2951 | `rackPresetFm2Lead(rack_t *r)` | More factory racks (the owner, 2026-11-13: "rajouter plus de preset"), among them ones standing for the modes removed that day (AMBNT -> AMBIENT, SERUM -> WA... | rackPresetAdd, rackPresetFilter, rackPresetOsc, rack_clear |
| 2959 | `rackPresetFoldBass(rack_t *r)` | the Fold engine an octave down -> ladder with an envelope -> saturator | rackPresetAdd, rackPresetFilter, rackPresetOsc, rack_clear |
| 2967 | `rackPresetAddOrgan(rack_t *r)` | the additive engine -> chorus -> a small reverb | rackPresetAdd, rackPresetOsc, rack_clear |
| 2975 | `rackPresetDust(rack_t *r)` | the Dust engine, dense -> low-pass -> a long reverb (rain) | rackPresetAdd, rackPresetOsc, rack_clear |
| 2986 | `rackPresetStrings(rack_t *r)` | the string engine -> ensemble -> reverb | rackPresetAdd, rackPresetOsc, rack_clear |
| 2993 | `rackPresetAmbient(rack_t *r)` | AMBNT's drone: two detuned saws and a sub, a low-pass breathing on a slow LFO, a big reverb | rackPresetAdd, rackPresetAim, rackPresetFilter, rackPresetOsc, rack_clear |
| 3005 | `rackPresetWavetable(rack_t *r)` | SERUM's moving wavetable: the SSaw engine, its morph swept by an LFO -> LP24 -> chorus | rackPresetAdd, rackPresetAim, rackPresetFilter, rackPresetOsc, rack_clear |
| 3015 | `rackPresetSquelch(rack_t *r)` | a pulse -> ladder, very resonant, short envelope -> saturator; delay | rackPresetAdd, rackPresetFilter, rackPresetOsc, rack_clear |
| 3025 | `rackPresetFlangePad(rack_t *r)` | two detuned saws -> flanger -> reverb | rackPresetAdd, rackPresetFilter, rackPresetOsc, rack_clear |
| 3034 | `rackPresetTremKeys(rack_t *r)` | a triangle -> tremolo -> reverb (an electric piano's wobble) | rackPresetAdd, rackPresetOsc, rack_clear |
| 3042 | `rackPresetPunchBass(rack_t *r)` | a sine an octave down with a saw -> compressor -> cabinet | rackPresetAdd, rackPresetFilter, rackPresetOsc, rack_clear |
| 3051 | `rackPresetSpectral(rack_t *r)` | a saw -> the spectral processor on the sum -> reverb | rackPresetAdd, rackPresetFilter, rackPresetOsc, rack_clear |
