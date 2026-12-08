# src/main.cpp § RACK STATE (MODE_RACK)

src/main.cpp, lines 2653-3481, 69 functions.

> ---- MODE_FELUCA ("FM1"): the FM-1 custom firmwares' instruments and a 16-step pattern (felucca_host.h) ---- 128 instruments in 8 categories (src/fm1_bank.inc: Felucca's factory sounds, Baud Girl's VA pack and GrvEP's own on their engines; the owner, 2026-11-13). Template SYNTH: P2 = the instrument (all of them in a row), click = the next category P3 = BPM (as everywhere)   P4-P7 = its engine's four knobs (Felucca's HOME knobs; VA: Cutoff, Res, Env, Decay) B1 = FX   B2 = play / stop the pattern   B3 = record on / off   B2 + B3 held together = clear   B4 = octave JX left / right = the previous / next of the 4 patterns, JY down held = clear it (the owner, 2026-11-13: the joystick for the sequencer)

Calls into: [ritual/core/rack.c](./ritual_core_rack_c.md) (26), [src/main.cpp § SS2 STATE](./src_main_cpp_SS2_STATE.md) (20), [src/felucca_host.c](./src_felucca_host_c.md) (17), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (12), [src/audio_engine.cpp § FELUCCA / BAUD (MODE_FELUCA, "FM1")](./src_audio_engine_cpp_FELUCCA_BAUD_MODE_FELUCA_FM1.md) (12), [src/modes/siren.inc](./src_modes_siren_inc.md) (10), [src/modes/metal.inc](./src_modes_metal_inc.md) (9), [src/modes/machine.inc](./src_modes_machine_inc.md) (9), [src/main.cpp § TRIG — Elektron-style trigs (the owner, 2026-11-21)](./src_main_cpp_TRIG_Elektron_style_trigs_the_owner_2026_11_21.md) (8), [src/main.cpp § TRIBE — an Electribe-style rhythm machine (the owner, 2026-11-21)](./src_main_cpp_TRIBE_an_Electribe_style_rhythm_machine_the_owner_2026_11_21.md) (7), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (6), [src/main.cpp § THE SEQUENCERS' PATTERNS (DRUMS, 303S, SYNS, SAMPS, GEST)](./src_main_cpp_THE_SEQUENCERS_PATTERNS_DRUMS_303S_SYNS_SAMPS_GEST.md) (6)

Called from: [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (27), [src/main.cpp § ENCODER READING](./src_main_cpp_ENCODER_READING.md) (15), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (11), [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (8), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (6), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (6), [src/main.cpp § SS2 STATE](./src_main_cpp_SS2_STATE.md) (3), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (3), [src/main.cpp § SETUP](./src_main_cpp_SETUP.md) (3), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (2), [src/main.cpp § MIDI IN (proposition 07)](./src_main_cpp_MIDI_IN_proposition_07.md) (2), [src/project.inc](./src_project_inc.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 2653 | `fmFindInst(const char* name, int dflt)` | ---- MODE_FELUCA ("FM1"): the FM-1 custom firmwares' instruments and a 16-step pattern (felucca_host.h) ---- 128 instruments in 8 categories (src/fm1_bank.in... | fe_inst_count, fe_inst_name |
| 2654 | `fmTracksInit()` | setup(), after psramTablesInit(): the tracks' defaults | fmFindInst |
| 2665 | `fmOct(uint8_t t)` |  |  |
| 2704 | `fm1Count()` | (FM2: the synths: the kits take the drums' / the sample keys) | fe_inst_count |
| 2705 | `fm1IsKit(int i)` |  | fe_inst_count |
| 2706 | `fm1Kit(int i)` | 0..FM1_GEN_KITS-1 generated, then the SD ones | fe_inst_count |
| 2707 | `fm1Name(int i)` |  | fe_inst_name, fm1IsKit, fm1Kit |
| 2712 | `fm1CatName(int i)` |  | fe_cat_name, fe_inst_cat, fm1IsKit |
| 2713 | `fm1KeySlot(uint8_t row, uint8_t col)` |  | isAudioFile |
| 2717 | `fm1ScanDir(const String &path, int depth)` | The folders with at least two audio files, under /sample (or the root without it), two levels deep. | isAudioFile |
| 2744 | `fm1ScanKits()` | Once, when first needed (an SD kit reached with P2 / the click, the B4 browser), not at every entry into FM1: even without opening the files it is ~1.2 s on ... | fm1ScanDir, smpBigAlloc |
| 2755 | `fm1SdKitLoad(int k)` | SD kit k on the sample keys: its first 32 audio files, in name order. | audioClearAllKeys, audioKeysBorrow, audioLoadKey, isAudioFile, potPopupShow, sdListDir |
| 2783 | `fm1NoFiles(const char *)` | B4 on a kit: the SD card's folders, one to pick as the bank (the owner, 2026-11-13: "le bouton d'octave permette d'aller parcourir les dossiers de la carte S... |  |
| 2784 | `fm1BrowseOpen()` |  | fm1Kit, fm1ScanKits, msgShow, sdListDir |
| 2800 | `fm1BrowseEnter()` |  | feApplySound, sdListDir |
| 2814 | `fm1BrowsePick()` |  | audioFeAllOff, fe_inst_count, fm1SdKitLoad, msgShow, smpBigAlloc |
| 2834 | `fm1KitsRelease()` | FM1 left: the keys back to SAMPL / SAMPS | audioKeysReturn |
| 2838 | `fmNoteOn(uint8_t t, uint8_t note, uint8_t vel)` | A note of FM1, played or from the pattern: the synth instrument, or a kit's key. | audioDrumLegacyHit, audioFeNoteOn, audioKeyLoaded, audioPlayKey, fm1IsKit, fm1Kit |
| 2850 | `fmNoteOff(uint8_t t, uint8_t note)` | the kits' hits are one-shots | audioFeNoteOff, fm1IsKit, fmNoteOn |
| 2856 | `fePlayMode(AppMode m)` |  |  |
| 2866 | `omniStrumHit(uint8_t note, float vel)` | The strum plate plays the chord's own FM1 instrument (the owner, 2026-11-16: "que l'arpège corresponde au même instrument que l'accord"): each note held omni... | audioFeNoteOff, audioFeNoteOn, millis |
| 2884 | `omniStrumTick(bool all)` | from loop(): the notes whose time is up (all: every one, leaving OMNI) | audioFeNoteOff, millis |
| 2894 | `omniFeLoad()` |  | audioFeAllOff, audioFeLoad, fe_inst_count, fe_inst_name |
| 2899 | `feApplySound()` |  | audioFeAllOff, audioFeLoad, fe_inst_count, fm1Count, fm1IsKit, fm1Kit, fm1ScanKits, fm1SdKitLoad |
| 2911 | `fmPatternRelease(uint8_t t)` |  | fmNoteOff |
| 2915 | `fm1SeqClear()` |  | fmSi |
| 2934 | `fm1ClearAskOpen(uint8_t si = 2)` |  | alCurPat, alLenChange, alPatClear, alPatLen, lpStepTick, mcCurPat, mcLen, mcLenChange +34 |
| 2981 | `fm1ClearAskClose(bool validate)` |  | alPatClear, bigPopupShow, fm1SeqClear, mcPatClear, msgShow, mtPatClear, seqPatClear, seqPatSelect +3 |
| 2996 | `fm1PatSelect(int p)` | Another pattern: the notes of this one end, the step goes on (a switch in time). | fmSi, seqPatSelect |
| 3003 | `fmQueueAny(uint8_t t, uint8_t p)` | any of GEST's 8 (MASTER): the same rule, track t | fmSi, seqPatSelect |
| 3010 | `fmQueueApply(uint8_t t)` | At the bar's start (the shared tick, before the step plays): the queued pattern takes over, from its step 1. | fmSi, seqAbsStep, seqPatSelect |
| 3018 | `fm1Pages()` | The pages (16 steps each) and the length: B2 held + the joystick (the owner, 2026-11-25). | fm1CurLen |
| 3019 | `fm1ShownPage()` |  | fm1Pages |
| 3024 | `fm1PageStep(int d)` | from SUIVI: the page next to the one shown (wrapping); past the last / first: SUIVI | bigPopupShow, fm1Pages, fm1ShownPage |
| 3038 | `fm1CursorMove(int d)` | The cursor a step left / right (the joystick alone, JX), wrapping on the pattern's length; | fm1CurLen |
| 3045 | `fm1StepHasNote(const Fm1Step& x)` |  |  |
| 3048 | `fm1LenChange(bool twice)` | x2: the pattern twice as long; | bigPopupShow, fm1CurLen, fm1Pages, fm1StepHasNote |
| 3071 | `fm1NextCategory()` | The click: the first instrument of the next category. | audioFeAllOff, feApplySound, fe_cat_count, fe_inst_cat, fe_inst_count, fm1CatName, fm1IsKit, fm1Name +1 |
| 3083 | `fm1InitPatterns()` | The factory patterns, in A minor as the other sequencers' (initGestPresets()): pattern 1 empty (as every mode's, the owner 2026-11-13), then an arpeggio, the... | put |
| 3113 | `fmStepPlay(uint8_t t)` | From the shared sequencer tick, at each new drum2Step (BPM, or the computer's MIDI clock): end the notes whose length ran out, then start the step's own (GES... | fm1IsKit, fmNoteOff, fmNoteOn, fmOct, fmPatOf, fmPos, fmQueueApply, fmSi |
| 3137 | `fm1StepRecord(uint8_t note, uint8_t vel)` | A key while recording: stored on the nearest step (this one, or the next when past its half), length set at release. | fm1CurLen, fm1StepHasNote, fmSi |
| 3163 | `fm1RecordPress(uint8_t row, uint8_t col, uint8_t note, uint8_t vel)` |  | bpmF, fm1CurLen, fm1StepRecord, fmSi, millis |
| 3179 | `fm1RecordRelease(uint8_t row, uint8_t col)` |  | bpmF, fm1CurLen, millis |
| 3223 | `rackPresetOsc(rack_t *r, int row, int wave, int coarse = 0, int fine = 0)` | Factory racks (the owner, 2026-11-13: "des presets au mode RACK, me permettant de tester facilement plusieurs pipelines"): the menu's last family, PRESET, re... | rack_insert_row |
| 3229 | `rackPresetAdd(rack_t *r, int row, module_type_t t)` |  | rack_add_m, rack_insert_row |
| 3233 | `rackPresetFilter(rack_t *r, int row, int type, float cut, float res, float...)` |  | rackPresetAdd |
| 3241 | `rackPresetAim(rack_t *r, int mod, int tgt, int param, float depth)` | A modulator (LFO / ENV / an OSC) aimed at `param` of the module in slot `tgt`, at `depth` (the target's unit). | rack_depth_index |
| 3248 | `rackPresetAcid(rack_t *r)` | saw -> ladder low-pass, high resonance, short envelope -> saturator; delay | rackPresetAdd, rackPresetFilter, rackPresetOsc, rack_clear |
| 3257 | `rackPresetSupersaw(rack_t *r)` | the SSaw engine -> LP24; chorus and reverb on the sum | rackPresetAdd, rackPresetFilter, rackPresetOsc, rack_clear |
| 3267 | `rackPresetPluck(rack_t *r)` | the Karplus string engine -> low-pass; a ping-pong delay | rackPresetAdd, rackPresetFilter, rackPresetOsc, rack_clear |
| 3274 | `rackPresetFmBell(rack_t *r)` | two sines: the second (muted, +19 st) modulates the first's pitch; an envelope on that depth | rackPresetAdd, rackPresetAim, rackPresetOsc, rack_clear |
| 3283 | `rackPresetBranches(rack_t *r)` | branch 1: saw -> low-pass; branch 2: pulse an octave up -> high-pass; a delay on the mix | rackPresetAdd, rackPresetFilter, rackPresetOsc, rack_clear |
| 3293 | `rackPresetPad(rack_t *r)` | two detuned saws -> low-pass swept by a slow LFO; ensemble and a long reverb | rackPresetAdd, rackPresetAim, rackPresetFilter, rackPresetOsc, rack_clear |
| 3305 | `rackPresetModal(rack_t *r)` | the Modal engine -> a tuned resonator a fifth up; reverb | rackPresetAdd, rackPresetOsc, rack_clear |
| 3313 | `rackPresetRing(rack_t *r)` | triangle -> ring modulator -> phaser (per voice); reverb | rackPresetAdd, rackPresetOsc, rack_clear |
| 3322 | `rackPresetVowel(rack_t *r)` | the Vowel engine, its morph swept by an LFO; chorus | rackPresetAdd, rackPresetAim, rackPresetOsc, rack_clear |
| 3331 | `rackPresetCrush(rack_t *r)` | pulse -> bit crusher -> low-pass with an envelope -> cabinet | rackPresetAdd, rackPresetFilter, rackPresetOsc, rack_clear |
| 3343 | `rackPresetFm2Lead(rack_t *r)` | More factory racks (the owner, 2026-11-13: "rajouter plus de preset"), among them ones standing for the modes removed that day (AMBNT -> AMBIENT, SERUM -> WA... | rackPresetAdd, rackPresetFilter, rackPresetOsc, rack_clear |
| 3351 | `rackPresetFoldBass(rack_t *r)` | the Fold engine an octave down -> ladder with an envelope -> saturator | rackPresetAdd, rackPresetFilter, rackPresetOsc, rack_clear |
| 3359 | `rackPresetAddOrgan(rack_t *r)` | the additive engine -> chorus -> a small reverb | rackPresetAdd, rackPresetOsc, rack_clear |
| 3367 | `rackPresetDust(rack_t *r)` | the Dust engine, dense -> low-pass -> a long reverb (rain) | rackPresetAdd, rackPresetOsc, rack_clear |
| 3378 | `rackPresetStrings(rack_t *r)` | the string engine -> ensemble -> reverb | rackPresetAdd, rackPresetOsc, rack_clear |
| 3385 | `rackPresetAmbient(rack_t *r)` | AMBNT's drone: two detuned saws and a sub, a low-pass breathing on a slow LFO, a big reverb | rackPresetAdd, rackPresetAim, rackPresetFilter, rackPresetOsc, rack_clear |
| 3397 | `rackPresetWavetable(rack_t *r)` | SERUM's moving wavetable: the SSaw engine, its morph swept by an LFO -> LP24 -> chorus | rackPresetAdd, rackPresetAim, rackPresetFilter, rackPresetOsc, rack_clear |
| 3407 | `rackPresetSquelch(rack_t *r)` | a pulse -> ladder, very resonant, short envelope -> saturator; delay | rackPresetAdd, rackPresetFilter, rackPresetOsc, rack_clear |
| 3417 | `rackPresetFlangePad(rack_t *r)` | two detuned saws -> flanger -> reverb | rackPresetAdd, rackPresetFilter, rackPresetOsc, rack_clear |
| 3426 | `rackPresetTremKeys(rack_t *r)` | a triangle -> tremolo -> reverb (an electric piano's wobble) | rackPresetAdd, rackPresetOsc, rack_clear |
| 3434 | `rackPresetPunchBass(rack_t *r)` | a sine an octave down with a saw -> compressor -> cabinet | rackPresetAdd, rackPresetFilter, rackPresetOsc, rack_clear |
| 3443 | `rackPresetSpectral(rack_t *r)` | a saw -> the spectral processor on the sum -> reverb | rackPresetAdd, rackPresetFilter, rackPresetOsc, rack_clear |
