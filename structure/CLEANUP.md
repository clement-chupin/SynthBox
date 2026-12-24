# Code to remove at the final clean-up

The owner, 2026-11-13: "ne le nettoie pas pour l'instant, mais remplis correctement des .md permettant de garder en
mémoire le code qui doit être supprimé dans le futur, de cette manière, quand on clôturera le software, on pourra
faire un clean final, mais pour l'instant, en développement, on garde un maximum de matière".

**Rule while the software is in development:** code that a removal or a merge leaves unreachable **stays in the
tree**. It is listed here instead of deleted. Each removal or merge adds its own entries. The final clean-up, when
the software is closed, works through this file.

Each entry gives:
- **Where:** the symbols to grep (line numbers move, so none are given).
- **Why dead:** what stopped reaching it.
- **Keep:** what must survive.
- **Check:** how to verify the removal.

Everything here compiles and does nothing at run time, unless an entry says otherwise.

How to find more: build `src/main.cpp` with `-Wunused-function -Wunused-variable -Wunused-const-variable`; the simulator's
build line is in `make -C simulator/build VERBOSE=1`. Most entries below are invisible to that, because a dead overlay
still references its data.

## 0. Deleted outright on 2026-12-09 (not listed: nothing left to clean)

The owner: "renommer DRUMS2 en DRUMS, supprimer définitivement METAL et DRUMS, intégrer ALEA, TRIG et MACHINE dans DRUMS" — an
explicit exception to the rule above. METAL (`src/modes/metal.inc`), the old DRUMS (MODE_TRIBE), ALEA, TRIG and MACHINE
(`src/modes/machine.inc`) were removed with their state, runner metrics and tests; DRUMS (MODE_DRUMS2, `src/modes/drums2.inc`) has
their features; METAL / MACHINE's tables and editors moved to `src/modes/drum_voices.inc`, their engines stay in audio_engine.cpp.
Entry 3a below (MODE_DRUM2, GEST's drums) still applies. `alAudioSeconds()` stays (DRUMS's SAMPLE walk, `sdprobe`).

## 0b. Deleted outright on 2026-12-10 (the owner: "pour libérer de l'espace, supprime le code inutilisé, tu peux également supprimer les modes : OMNI I303 LIFE SWRN EXP2 EXP3")

Removed with their `AppMode` / `MenuItem` values, menu entries, state, tests and goldens: OMNI and OMNI2 (with OMNI's FM1 strum
and audio_engine.cpp's strum voices: entries 2.1 / 2.1b are done), I303 (its wave overlay, `MIR_I303`, `audioI303SetAmpEnv()` /
`audioI303Init()`), LIFE (`src/modes/life.inc`), SWARM, EXP2, EXP3 (GEN keeps EXP2's scales as `kGenScales`). Also gone: the
overlays OVERLAY_PKMN, OVERLAY_MOD2_ALGO, OVERLAY_FELU_ALGO, OVERLAY_PRESETS with their key handlers, drawings and apply functions
(1.1-1.3: only their DATA is left, `kPokemon[]`, `kMod2Algos[]`, `kFeluAlgos[]`, `kPresets[]`), SERUM's mod* state, MOD2's
slide*, `drawPkmnTypeIcon()` / `drawXBMScaled2x()`, `slNextFile()` (3a7), config.h's `btnLabels` / `modShapeNames` / `fxNames` /
`mod2*Names`, and every function / variable the compiler reported unused (`-Wunused-*`). Firmware 2 193 898 -> 2 151 050 bytes,
static RAM 143 876 -> 142 484.

## 1. Modes removed on 2026-11-13

The owner removed these modes because their sounds are in FM1 (SYNTH, PRSET, PKMN), can be built in RACK (SERUM,
MOD2, FELU, AMBNT), or already exist in DRUMS (X0X). Their `AppMode` / `MenuItem` values, menu entries and per-mode
dispatch are already gone (CLAUDE.md, "Modes removed, merged"). What remains:

### 1.1 PKMN (MODE_POKEMON): its overlay and data — overlay deleted 2026-12-10 (0b), data left

- **Where** (`src/main.cpp`):
  - `OVERLAY_PKMN`: the enum value, its key handler in `overlayKeyEvent()`, its box drawing, its 10 ms poll in `loop()`.
  - `pkmnApply()`, `pkmnSelected`.
  - `drawPkmnTypeIcon()`, `drawXBMScaled2x()`.
- **Where** (`src/sprites/pokemon_sprites.h`): `kPokemon[]`, the 25 Pokémon with their gain and wavefold.
- **Why dead:** only MODE_POKEMON opened OVERLAY_PKMN.
- **Keep:** the sprites, `kPkmnSprites` in `src/sprites/pokemon_sprites.h`. The owner: "garde les sprites, on les
  utilisera plus tard". At the clean-up, keep the bitmaps even if `kPokemon[]`'s sound fields go.

### 1.2 MOD2 (MODE_MOD2): its algorithm browser — overlay deleted 2026-12-10 (0b), data left

- **Where** (`src/main.cpp`):
  - `OVERLAY_MOD2_ALGO`: the enum value, its key handler and its drawing.
  - `mod2AlgoApply()` and its forward declaration.
  - `mod2AlgoIdx`, `mod2LfoRate`, `mod2LfoDepth`, `mod2LfoMode`, `mod2PlayMode`, `mod2LastNote`.
  - `slideFromNote`, `slideToNote`, `slideStartMs`, `slideActive`: MOD2's glide.
- **Where** (`src/config.h`): `kMod2Algos[]`, `MOD2_LFO_MODE_COUNT`, `mod2LfoModeDest`, `mod2LfoModeShape`,
  `mod2LfoModeNames`, `mod2PlayModeNames`, `Mod2PlayMode` / `MOD2_PLAY_COUNT`.
- **Why dead:** only MODE_MOD2 opened its overlay.

### 1.3 FELU (MODE_FELU) and PRSET (MODE_PRESETS): Felucca-inspired algos and their curated bank — overlay deleted 2026-12-10 (0b), data left

- **Where** (`src/main.cpp`):
  - `OVERLAY_FELU_ALGO`: the enum value, its key handler, its drawing, its place in the `is4col` lists.
  - `OVERLAY_PRESETS`: the enum value, its key handler, its drawing, its 10 ms poll.
  - `feluAlgoApply()`, `presetApply()` and their forward declarations; `presetCurIdx`.
- **Where** (`src/config.h`): `kFeluAlgos[]` (FeluAlgoDef), `feluAlgoIdx`, `feluP[]`, `kPresets[]`, `PRESET_COUNT`,
  `kPresetCatNames`, and the `// ==================== MODE_PRESETS` section.
- **Why dead:** these were GrvEP's approximations of Felucca's engines, before the real ones were vendored (`felucca/`,
  MODE_FELUCA).
- **Keep:** all of `felucca/` and `src/felucca_host.*`. Those are the real engines.

### 1.4 SERUM (MODE_MODULAR) and AMBNT (MODE_AMBIENT): their own UI state

- **Where** (`src/main.cpp`):
  - SERUM's: `modOscTable`, `modOscBTable`, `modFocusIdx`, `modLfoPhase`, `modOscAPos`, `modOscBPos`, `modCutoff`,
    `modReso`, `modLfoRate`, `modLfoDepth`, `MOD_OSCB_DETUNE_SEMIS`.
  - AMBNT's: `ambFocusIdx`, `ambLfoPhase`, `ambDrone`.
- **Where** (`src/config.h`): `modShapeMap`, `modShapeNames`.
- **Keep:**
  - the "mod" engine and its facade, `audioModular*()` in `src/audio_engine.cpp`;
  - `kAmbientPresets[]`, `ambApplyPreset()`, and the `amb*` variables it writes (`ambOscTable`, `ambOscBTable`,
    `ambOscAPos`, `ambOscBPos`, `ambCutoff`, `ambReso`, `ambLfoRate`, `ambLfoDepth`, `ambDetuneSemisB`).

  NOOB2 still plays through all of them.
- **Check:** compile; test `05_modes_fusionnes` (NOOB -> NOOB2).

### 1.5 X0X (MODE_DRUMS2 / MODE_DRUMS3): the synthesized 808 / 909 kit

- **Where** (`src/config.h`): `DRUMS_KIT_808`, `DRUMS_KIT_909`, `DRUMS_PADS`, `DRUMS_STEPS`, `DRUMS_BD..DRUMS_OH`,
  `DRUMS2_OSC_BASE`, `DRUMS3_OSC_BASE`.
- **Where** (`src/audio_engine.cpp` / `.h`): `audioDrumSynthHit()`, `audioDrumSynthAllOff()`. Nothing in
  `src/main.cpp` calls them any more.
- **Where** (`src/main.cpp`): `drumsLastP2`.
- **Probably dead, to verify first:**
  - **What:** pads 8-15 of `kPadSetup` (the DRUMS2/3 half) and their `kPadNeutralPitch` entries, together with the
    cooked sample `CK_TOM_HI` if nothing else uses it.
  - **Gain:** they are cooked and loaded at every boot, costing Pads heap and boot time.
  - **Verify:** grep every `triggerPad` / `triggerPadTuned` / `sendDrumBlob` call for an index >= 8. DR2 and GROOVE
    use `playDrum()` on pads 0-7.
- **Check:** test `08_choke_hihat` (DRUMS part); also watch the `[HEAP] pads` boot line before and after.

### 1.6 SYNTH (MODE_SYNTH)

The mode is gone, but its sounds are not: the main engine, `SynthShape` / `currentShape`, `envTable`, the arpeggiator
and `OVERLAY_INSTR` are all still used by SYNS, NOOB, I303, STONE and the others.

- **Where** (`src/main.cpp`): `OVERLAY_INSTR`'s browser, `synthTemplatePresetOverlay()` (it now returns OVERLAY_NONE
  for every mode).
- **Why it might be dead:** the B4 "INSTR" browser was SYNTH's.
- **Verify:** check every remaining `s_overlay = OVERLAY_INSTR` / `synthTemplatePresetOverlay(` caller first.
- **Where** (`src/config.h`): `shapePatch` (flagged unused by the compiler).

## 2. Modes merged on 2026-11-13

### 2.1 OMNI2 (MODE_OMNI2): OMNI on the ambient engine — **DONE 2026-12-10 (0b)**

- **Why dead:** OMNI's P2 now picks an FM1 instrument (`omniFeInst`). It no longer sweeps past the shapes into the
  ambient presets, which was the only way to reach OMNI2. `MENU_OMNI2` is in no menu tab.
- **Where** (`src/main.cpp`):
  - every `MODE_OMNI2` case: about 26 sites (labels, draw, keys, pots, chord envelope, strum, MIDI routing);
  - the OMNI2 state: `omni2Preset`, `omni2Root`, `omni2ChordPressMs`, `omni2ChordNotes`;
  - `omniSetVoice()`, `omniCurVoice()`, `twinVoiceFromPot()` (if NOOB no longer uses it), `MENU_OMNI2`.
- **Where** (`src/config.h`): the enum values.
- **Also dead in OMNI itself:**
  - **What:** `omniEnvDepth` / `omniModAmt` and the pitch-bend / wavetable-position envelope tick that reads them.
  - **Why:** OMNI's P6 / P7 are now the FM1 instrument's knobs, so both stay at 0.
- **Check:** tests `09_omni_strum`, `05_modes_fusionnes`.

### 2.1b OMNI's own strum voices (2026-11-16: the strum plays OMNI's FM1 instrument, `omniStrumHit()`) — **DONE 2026-12-10 (0b)**

- **Where** (`src/audio_engine.cpp`): the hand-written strum voices, `audioStrumPluck()`, `strumTick()`, the
  `STRUM_*` waves and their mix into `audioEngineRenderBlock()`.
- **Where** (`src/main.cpp`): `omniStrumWave`.
- **Why dead:** only OMNI2's branch of the strum still calls them, and OMNI2 is unreachable (2.1). CLAUDE.md's
  "OMNI's strum" mention of them goes with them.

### 2.2 EUCLI's own clock (MODE_EUCLI is now GROOV's second page)

- **Already removed:** `eucliTick()`, `euPlayhead`, `euPlaying`, `euLastStepMs`, `euDblPendingAt`, `euDblPitch`.
- **What stays, deliberately:** MODE_EUCLI, as the page's own AppMode. Its key / pot / draw dispatch is the page.
- **Where:** `MENU_EUCLI` and its `dispatchMenuItem()` case are reachable from no menu tab.
- **Where** (`src/main.cpp`): the `EUCLI_MOD_PITCHRAND` lane modifier, `drum2PitchRandAmt` as edited from EUCLI, and
  the RAND AMT pot label.
- **Why dead:** `euWriteLane()` writes RAND PITCH as plain hits, because GROOVE has no random-pitch step. Either give
  GROOVE that alt at the clean-up, or remove the modifier.
- **Check:** test `33_groove_eucli`.

### 2.2b GROOVE's grid page (MODE_GROOVE), off the menu on 2026-11-13

- **Why:** the owner: "dans GROOV, je n'aime pas le mode groove, j'aime bien le mode eucli, garde que le mode eucli".
  MENU_GROOVE was replaced by MENU_EUCLI in the SEQNC tab.
- **Keep:** GROOVE's **engine**, because EUCLI plays on it:
  - the clock and per-track step: `grvPlaying`, `grvLastStepMs`, `grvStep`;
  - the track data: `grvLen`, `grvOn`, `grvAlt`;
  - the triggers and their state: `grvTriggerDrum()`, `grvDblPendingAt` / `grvDblPitch`, `grvTrackAudible()`, and
    `grvMute` / `grvSolo` (read by it);
  - the "GROOVE SEQUENCER" block in `loop()`;
  - the `case MODE_EUCLI` labels added beside GROOVE's in `seqIsPlaying()` / `seqTransportToggle()`.
- **Dead** (`src/main.cpp`), everything that only the grid page reaches:
  - every `case MODE_GROOVE:` block: labels, B1-B4, draw (header with "Clic:EUCLI"), keys, pots;
  - GROOVE's B2 FX-punch hold path (`currentMode == MODE_GROOVE && fxTriggerBtn...`, and its poll in `loop()`);
  - the joystick-X track-focus block (`currentMode == MODE_GROOVE && !menuOpen`) and the 303 slide
    (`grvSlideActive`, `grvSlide*`);
  - `grvFocusTrack`, `grvWriteAlt`, `grvWriteNote`, `grvSwing`;
  - the synth / 303 tracks: `grvTriggerSynth()`, `grvTriggerT303()`, `grvSynthNoteOffAt`, `grvT303*`, `grv303*`;
  - the pattern bank: `grvOnPats`, `grvAltPats`, `grvLenPats`, `grvActivePat`, `grvPatFilled`, `grvCopied`,
    `grvCopyPat`, `grvRecomputeActivePatFilled()`;
  - `MENU_GROOVE` and the GROOVE -> EUCLI joystick-click branch.
- **Check:**
  - the engine part must fold into EUCLI before the rest goes, keeping only drum tracks 0-7;
  - test `33_groove_eucli`; test `20_midi_clock` (DRUMS) for the shared seqStepDue().

### 2.3 The sequencers' per-mode pattern banks

The old banks are already removed: DRUM2's `drum2Pat*` 4-slot bank and 303S's `kT303S2RealPatterns` browser. They
were replaced by the shared bank (`seqPatSelect()` and the others).

- **Where** (`src/main.cpp`): the GEST "LIVE" bar-start block in the shared sequencer tick (`gestSaveDrum` /
  `gestSave303`...).
- **Why:** it does by hand what `seqPatStore()` / `seqPatLoad()` now do.
- **What to do:** fold it onto them, rather than simply deleting it.
- **Material removed, not dead code:** `kT303S2RealPatterns` held four real 303 lines (Josh Wink, Fast Eddie, DJ Tim &
  Misjah, New Order), dropped because they are not in A minor. Recover them from git (`HEAD`) if the owner wants them
  back, e.g. in GEST's slots 5-8.

### 2.3a SYNS (MODE_SYSEQ), replaced by FM1 on 2026-11-13 ("je veux remplacer SYNS par FM1")

- **Why dead:** off the menu (MENU_SYSEQ), and GEST's row 3 and drill-down are FM1's now. Its live pattern
  buffers stay empty, so it plays nothing on the shared clock.
- **Where** (`src/main.cpp`):
  - every `case MODE_SYSEQ` (labels, keys, pots, draw, B1-B4, MIDI route, entry / exit hooks) and the arp's SYNS
    branch;
  - the state: `syseqNotes`, `syseqVels`, `syseqAlt`, `syseqActive*`, `syseqSelStep`, `syseqSeqView`;
  - OVERLAY_SYSEQ, `syseqSilence()`, and the SYNS block of the shared tick;
  - `synsFeInst`, `synsFeLoad()`, `synsNoteOn()` / `synsNoteOff()`;
  - `g_synsPats` / `GestSynsPat` and SYNS's 4 factory chord patterns in `initGestPresets()`. Their content
    (Am F G E chords, pad, stabs, a lead) could become FM1 factory patterns.
- **Keep:** the shared clock (`drum2Playing` / `drum2Step`), which DRUMS / 303S / FM1 / SAMPS play on.
- **Also dead:** FM1's own clock is gone (`fm1SeqTick()`, `fm1Seen16`); nothing is left of it to remove.

### 2.3b SYNS's main-engine sound (SYNS plays FM1 since 2026-11-13)

- **Where** (`src/main.cpp`):
  - the `newMode==MODE_SYSEQ` entry hook's `audioSetShape(currentShape)` / `audioSetEnvelope(...)`;
  - in OVERLAY_SYSEQ, the options that set the main engine for SYNS (envelope, shape), if any is left;
  - `syseqSelNote`.
- **Why dead:** SYNS's notes go to FM1's host (`synsNoteOn()`).
- **Keep:** the main engine and the SynthShapes. NOOB, LPLY, EXP, GEN, SWARM, LIFE and the shape tests still play
  them.
- **FM1's factory melody:** `mel` in `fm1InitPatterns()`. It was pattern 4, and is no longer placed since pattern 1
  became empty; either give it a pattern or drop it.

### 2.4 FM1's category jump

- **Where** (`src/main.cpp`): `fm1NextCategory()`.
- **Why dead:** it was the joystick click's action, until the owner gave the click to "leave the mode" (2026-11-13).
  Only P2 changes the instrument now.
- **Keep:** keep it if a category jump comes back on another control.

### 2.5 The FX merged into the 4x4 grid (2026-11-16)

RES and RESECHO became DELAY's types, REP DRIVE's FOLD, BITCRS was replaced by CRUSH (CLAUDE.md, "The FX grid").

- **Where** (`src/audio_engine.cpp`): `audioSetResDelay()`, `audioSetResoEcho()`, `g_fxResDelayMod`,
  `g_fxResoDelayMod` (never created now), `g_resDelayOn` / `g_combOn` and their stages `ST_RES` / `ST_RESO` in
  `applyMasterFx()`; `audioSetDelay()` (DELAY goes through `audioSetDelayType()`); `setDelayModule()` once those go.
  Their declarations in `src/audio_engine.h`.
- **Where** (`src/main.cpp`): `fxDriveTypName()` / `fxFiltTypName()` are still read by some screens, keep them;
  `kDelaySubdiv` is still DELAY's.
- **Why dead:** no `fxList[]` slot maps to those stages any more (`kFxIdxToStage[]`). **Keep** `ST_FOLD` and
  `audioSetWavefold()`: the 303's patches and the EXP modes still fold through them.

### 2.6 GEST2 (MODE_DR2) off the menu on 2026-12-14 (the owner: "supprime le mode GEST2")

MENU_DR2 left SEQNC's list (`kMenuCatSeq[]`); the mode itself is still built and reachable only by the runner's `mode GEST2`.
To delete: `MODE_DR2` / `MENU_DR2` (config.h, mode_table.inc's "GEST2" line, the `case MENU_DR2` in `selectMenuItem()`,
menu_game.inc's drum icon case), every `case MODE_DR2` in main.cpp (button maps, labels, enter / exit, seqIsPlaying, B1's live
record, draw ("GEST2 ..." header), LEDs, keys, pots, the joystick's rhythm / 303 slot branches) and its `dr2*` state
(main.cpp ~631-890: `dr2Instrument`, `dr2Vel`, `dr2Mod`, `dr2Playing`, `dr2RecArmed`, `dr2Sel*`, `DR2H_*`). Keep `DR2_STEPS`
(DRUM2's step count) and `DRUM2_PADS`.

### 2.7 SAMPS off GEST's grid (2026-12-14: its 4th row is DX7, `kGestSi[]`) — back on 303S's row on 2026-12-16 (2.9): reached again

### 2.9 303S (MODE_303S2) off the menu on 2026-12-16 (the owner: "supprimer le mode 303S, remplacé par SAMPS dans GEST")

MENU_303S2 left SEQNC's list (`kMenuCatSeq[]`), GEST's row 2 is SAMPS (`kGestSi[]` {0, 3, 2, SEQ_FM2}), MASTER's 303 track no longer
opens it (its gain / meter / pattern still work: the T303 bus). Its key lighting lives on in the note modes (`noteKeyLeds()`, beat_menu.inc).
Still built, reached by the runner's `mode 303S` (tests sim/01, 28, 31, 41, sim_hwv2/01, 25, 43). To delete: `MODE_303S2` / `MENU_303S2`
(config.h, mode_table.inc's "303S" line, `case MENU_303S2`), every `case MODE_303S2` in main.cpp (button maps, labels, enter / exit, draw,
its LED case, keys, pots, joystick, the shared tick's 303S playback and its `s303s2*` ring), GEST's sequencer 1 branches (LIVE's
`gestSave303`, B4's clear / paste), `g_303sPats`, MASTER's 303 track (kMixSeq / kMixMenu / MIX_303) if no other mode uses the T303 engine,
hwv2PatSi's case, those tests.

### 2.8 RACK's original Delay (2026-12-15: DL plays the engine's Delay2, the same sound cheaper)

`MOD_DELAY2` ("D0", "Delay ref": rack.h / rack.c, rack_graph.cpp's node type T_DELAY, rack_prices.inc's two lines, tools/rack_cost's "D0")
is off RACK's menu; only test `sim_hwv2/82_rack_delay_optimise` adds it (to compare with DL bit for bit). The engine's `Delay` itself
stays (the master FX DELAY and Delay2's base). Removing `MOD_DELAY2` shifts no saved rack (it is the last type) but drops that test.

## 3. Older dead code (found on 2026-11-13, not caused by the removals)

- **MODE_303S, the original 303 step sequencer:**
  - **Why dead:** `MENU_303S` is in no menu tab (see `structure/HANDOFF.md`). MODE_303S2 is the "303S" the menu shows.
  - **What:** its whole mode, about 38 references.
  - **Before removing:** check its `s303*` state against 303S2's.
- **Compiler-flagged unused** (`-Wunused-*`):
  - `src/config.h`: `fxNames`, `btnLabels`;
  - `src/main.cpp`: `checkDoubleClickId()`, `draniBrowse`, `draniLoadFolder()`, `syseqSelNote`, `kDrum2Remap`,
    `t303SustainOn`, `lp303DrillRef`, `omniStrumNote`, `omniStrumTime`, and the locals `ssnn`, `kLanimNames`,
    `lpGrvFx`, `lpEuFx`.
- **`src/audio_engine.cpp`, two blocks marked `TEMP DBG`:** the USB audio card's IN FIFO stale-data test and its
  `g_micActive` guard. They predate this session; check with the owner before removing (the card is off by default,
  `GRVEP_USB_AUDIO_CARD`).

## 3a. Unreachable since 2026-11-25 (DRUMS / TRIBE's FX drums)

- `audio_engine.cpp`: `CK_TOM_HI` / `/grvsmp/tomhi.smp` is no longer cooked (`cookAndLoadDrumSamples()` skips it; pad 11 plays
  `CK_TOM`): it served only DRUMS2/3's pad 11, which no mode plays (`audioDrumSynthHit()` has no caller since X0X left the
  menu; pads 10 / 13 serve `audioDrumLegacyHit()` since 2026-11-25). Its spec line, its enum value and `buildTomGraph()`'s second use stay; delete them with pad 11.
- `main.cpp`: `kDrum2Remap[]` still lists the old AMY sample indexes of HHC / RDE (unused by the engine, see its comment).
- `audio_engine.cpp`: `audioDrumLegacyHit()` keeps the DRUM2 pads' old layout alive for FM1's kits and OMNI's rhythm (the clap
  and the tom on pads 13 / 10): when those tables move to the new layout, it and pads 8-15 can go together.

## 3a2. The old DRUMS (MODE_DRUM2), off the menu on 2026-11-25

- **Why:** the owner: "remplace DRUMS par TRIBE, le tout nommé par DRUMS". `MENU_TRIBE` took MENU_DRUM2's place in the SEQNC
  tab, under the name DRUMS; MODE_DRUM2 is named "DRUM2".
- **Still reachable:** GEST's drum row drills into it (`kGestSeqMode[]`), as the editor of GEST's drum patterns
  (`g_drumPats`, `drum2Seq`), which play on the shared clock. Decide with the owner whether that row should open TRIBE (and
  TRIBE's patterns join GEST's bank) before deleting anything.
- **Dead** (`src/main.cpp`): `MENU_DRUM2` and its `dispatchMenuItem()` case.

## 3a3. The one-deck DJ, replaced on 2026-12-01 (two decks: `src/modes/dj.inc`)

`kDjOld` (false, next to `djBrowsing` in main.cpp) switches off its code paths: the exit / entry blocks, the joystick's click browser,
the click-held stutter, the scratch / grain spray of the 10 ms tick, the shared SD navigation, `djGateHeld`'s play modes. Its key,
pot, button, draw and label `case MODE_DJ:` blocks are unreachable (the mode's hooks run first). Removable with them: `djBrowsing`,
`djLastP1`, `djGateMode()`, `DJ_STUTTER_HOLD_MS`, `DJ_SCRATCH_DEADZONE`, and audio_engine.cpp's grain / scratch DJ code
(`audioDJScratch*`, `audioDJSetGrainAmount`, `kPadDJGrain`) if nothing else takes them up.

## 3a4. The first LOOP (a bar in 16 slices), replaced on 2026-12-02 (a looper of the input: `src/modes/loop.inc`)

- `src/modes/loop_slices_old.inc` (not `#include`d): the bar of the output / input captured on the clock, its 16 slices
  (`audioKeySliceMarks()`, still in audio_engine.cpp, now unused), the 16-step slice sequencer. `lpStepTick()` stays as an empty
  hook (main.cpp's shared step block calls it).
- main.cpp's `hwv2FoldAltName()` keeps a `MODE_LOOP` case ("TR1-8"): LOOP is COLS now, never FOLD.

## 3a5. MODE_MIDI's LaunchPad lighting, replaced on 2026-12-04 (the notes received light the keys that send them)

- main.cpp's `midiLedVel[][]` (only cleared now: nothing sets it) and its `memset()` in MODE_MIDI's reset.

## 3a6. The old SAMPL (MODE_SAMPLE) on HWV2, merged into MICRO on 2026-12-06

The menu's SAMPL opens MODE_MICRO on HWV2 (`selectMenuItem()`), MENU_MICRO is off HWV2's SAMPL tab; HWV1 keeps both as before.
Unreachable on HWV2 (still built, still HWV1's): MODE_SAMPLE's browser / key handling / draw / LEDs in main.cpp (`sampleMap[][]`,
`samplePlayMode`, `g_sampleSqlLoop` / `sampleSqlStartHead()`, `smpAutomap()` / `smpAutoRefill()`, `kSmpKeys` / `kSmpCols`, OVERLAY_SAMP_OPT),
reachable only with the runner's `mode SAMPL` (tests 35, 81). A theme's `ONGLET=` listing both SAMPL and MICRO shows two tiles that open
the same mode (docs/themes/chateau).

## 3a7. SLICER's B3 "next file" (2026-12-07) — **DONE 2026-12-10 (0b)**

B3 became the run (`slRun`, the owner: "je veux supprimer la possibilité de switch de samples via B3"): `slNextFile()` in
`src/modes/slicer.inc` is no longer called. Its global pitch / level / length / shift (`slSemis`, `slLen`, `slShiftMs`, `slNudge`) were
replaced by each slice's own window, speed and pitch (deleted in the edit, not kept: they were state, not material).

## 3a8. The FM voices split over the two cores (2026-12-07, off)

`src/audio_engine.cpp`'s `kFeSplit` is false: `feStart()`'s branch that gives audio2 every other voice of an FM part, `g_sideK`,
`sideBalance()` (its balance) and the bridge metric `sidek` are unreachable. Measured on HWV2: a voice costs ~3.5x more on core 0 while
core 1 renders (memory contention), the chord cost more than on one core. `felucca_host.c`'s per-thread `g_pt` and `fe_render_voices()`
/ `fe_render_begin()` / `fe_render_end()` / `fe_render_stopped()` stay in use (the normal render goes through them).

## 3a9. The old GRANU (MODE_GRANULAR2), off the menu on 2026-12-08

The owner: "je veux repenser le mode GRANU : manipulation d'un seul sample, le tout sur une même page". The menu's GRANU
(`MENU_GRANULAR2`) opens MODE_GRAIN (`src/modes/grain.inc`, the granular DSP in audio_engine.cpp's "GRANU" section). MODE_GRANULAR2
(4 samples, a slice a key; main.cpp's `gran2*`, `Gran2State`, its draw / keys / pots) stays reachable only by the runner's `mode GRANU`
(its tests 44 and others), and audio_engine.cpp's `GRAN2_*` engine stays in use: SLICER plays on it (`GRAN2_SLICER_IDX`). Its
`inrec.inc` "record the input" line (`irBrowserMode()`) still lists MODE_GRANULAR2.

## 3a10. MODE_BREAK, merged into SLICER on 2026-12-08 (HWV2)

The owner: "fusionner SLICER et BREAK : intégré dans SLICER le mode BREAK, accessible via B3". HWV2's SAMPL tab no longer lists
MENU_BREAK; SLICER's B3 runs BB Gen's generator on its slices (`slBrk*` in `src/modes/slicer.inc`, a copy of main.cpp's
`breakSelectNext()` on slN slices). MODE_BREAK's code (main.cpp's "BREAK STATE" block, `breakSelectNext()`, `breakHeld*()`, its loop()
sequencer, draw, keys, B4's reseed / sync, `irBrowserMode()`'s MODE_BREAK) stays: HWV1's menu still has it, the runner's `mode BREAK`
(tests/sim/14_break, 01) reaches it on HWV2. `slNextFile()` (SLICER's B3 "next file" until 2026-12-08) is unreachable again (3a7).

## 3a12. STONE and GRANU (MODE_GRAIN), merged into SLICER on 2026-12-10 (HWV2)

The owner: "fusionner les modes STONE, GRANU, BREAK et SLICER : SLICER sera le nom du nouveau mode [...] BREAK [...] sera supprimé [...]
GRANU est un algorithme différent de SLICER, je veux conserver les 2". HWV2's SAMPL tab lists SAMPLE, DJ, SLICER, BEAT, LOOP, DUO
(MENU_STONE, MENU_GRANULAR2 and MENU_BREAK off it; BREAK was still listed there despite 3a10). SLICER took: STONE's window and pitch
play (its encoders A / B, the keys at a pitch: `slW0` / `slW1`, `slPitch`, the engine's 17th window `SL_WIN`), GRANU's engine
(`slg*`, audio_engine.cpp's "GRANU" section, now with a part of the file `audioGrainLoad(path, from, to)` and a place per voice
`audioGrainNotePos()`), BREAK's generator (3a10). Left, reachable on HWV1 and by the runner's `mode STONE` / `mode GRANU` / `mode BREAK`:
MODE_STONE (main.cpp's STONE state, `stoneEnc()`, `sampleWinEdit()`'s STONE use, its draw / keys / pots, `audioStone*` in audio_engine.cpp,
the Pads' `kPadStone` voices), MODE_GRAIN (`src/modes/grain.inc`: its UI only; the engine is SLICER's), MODE_BREAK (3a10). Their tests
(`sim_hwv2/15_zoom_defilant`'s STONE part, `46_granu_evilpet`, tests/sim/14_break) still run them through `mode`.

## 3a11. The HWV2 simulator's plain window, replaced by the skin on 2026-12-08

`simulator/sim_window_hwv2_plain.cpp.old` (not built): the HWV2 desktop window drawn in flat shapes, before the window took the
videos' habillage (`simulator/sim_window_hwv2.cpp`, `simulator/skin/`). Delete it once the skin window has served a while.

## 3a13. GEST's DRUM2 row, replaced by DRUMS on 2026-12-17

GEST's top row now picks / copies / clears / cycles MODE_DRUMS2's own patterns. Left unreachable in main.cpp's GEST B4 handler:
the two `} else if (false) {` branches (clear and paste of `g_drumPats[]` for sequencer 0), and in the LIVE block the
`gestSaveDrum` lambda and the `si==0` branches after `if (si == 0) { dxGestLiveNext(...); continue; }`. DRUM2 itself (MODE_DRUM2,
`g_drumPats`) still plays in the background on the shared clock with its active pattern (slot 1, empty by default).

## 3a14. The Pokémon data, out of every build since 2026-12-17

`src/sprites/pokemon_sprites.h` (from `tools/gen_pokemon_sprites.py`) and main.cpp's `PokemonType` / `kPokemon[]` / `pkmnApply()`:
nothing calls them since the PKMN mode went (2026-11-13). Content under Nintendo / The Pokémon Company's rights (proposition 15):
behind `#if defined(GRVEP_PKMN)`, which no build defines. Delete them at the final clean-up.

## 3a15. MPC's B3 "N MES", replaced on 2026-12-18

`mpLenNext()` (src/modes/mpc.inc, `[[maybe_unused]]`): B3 cycled the loop's bars 1 / 2 / 4 with a popup. B3 is now the drum's sound
pages; the bars are BEAT's panel (F2 twice, MESURES) and K3 on the JEU page.

## 3a16. MPC's FX row, replaced by the charleys on 2026-12-18

src/modes/mpc.inc: `kMpFxName` / `kMpFxCol` / `kMpFxHue` (`[[maybe_unused]]`), `mpFxWant` (never set now), `mpFxSet()` / `mpFxSync()`,
ROLL (`mpRollTick()`, `kMpRollName` / `kMpRollTicks`, `MpMem::roll`, `mpRollDiv` from the joystick's Y), the metric `mpfx` /
`mprollhits` (always 0). The keys no longer reach them (the top row = the charleys).

## 3a17. NOOB, NOOB2 and GEN, off the menu since 2026-12-18 (GENE)

The GENER tab is GENE and EXP: MENU_NOOB / MENU_GEN are no longer listed (`kMenuCatGener`); their modes, code and tests stay
(`mode NOOB` / `mode GEN` in the runner still reach them). GENE (src/modes/gene.inc) replaces them; MOD was deleted outright (the owner).

## 3a18. EUCLI and GROOVE: DELETED (2026-12-18)

The owner: "supprime vraiment EUCLI et GROOVE". MODE_EUCLI / MODE_GROOVE, MENU_EUCLI / MENU_GROOVE, the GRV_* defines, main.cpp's
"GROOVE STATE" / "EUCLI STATE" blocks and every case of theirs (keys, pots, draw, LEDs, joystick, transport, GROOVE's clock and 303
slide), `drum2PitchRandAmt`, `kDrum2DefaultVolume`, test sim/33 and its golden are gone (not kept: the owner asked "vraiment"). The
recents key is "recent4". Still unused: polyr.inc's `pyRotate()` and `PyMem::rot` (POLY's DECALAGE; the field kept for the projects'
size).

## 3a19. POLY (MODE_POLYR), off the menu since 2026-12-18 (merged into DRUMS)

DRUMS's POLY (src/modes/drums2.inc, `DxPoly`) does what POLY did, on DRUMS's own patterns. MENU_POLYR is no longer in `kMenuCatSeq`;
src/modes/polyr.inc stays whole (`PyMem` and its `kPj[]` line "pyMem", `fm1ClearSi` 11, the METAL engine's pads 24..31 it uses,
`METAL_ENGINE_PADS` 32, the runner's `py*` metrics, test sim_hwv2/50_poly, `mode POLY` in the runner; the CHATEAU theme's ONGLET still
names it). Remove it together with those.

## 3a20. The FX library and the metronome (2026-12-19)

- **WOBBLE (the punch's cell)** became RAND (`PUNCH_RAND`, `FX_RAND`): its `fxPunchSetKind()` case is gone; nothing left in the engine.
- **BEAT's own metronome** (`kBtMetro[]`, `btMetro`): the metronome is the BEAT panel's METRONOME line (`g_set.metro`, a level) for every
  sequencer; BEAT's F4 options line shows / edits it. `kBtMetro` and `btMetro` are unused; `btMetro` is still in BEAT's own saved state.
- **MPC's metronome**: `MpMem::metro` is now `bank` (F4 = DRUMS 1-8 / 9-16; the same byte, so an older project's metronome on loads
  as the bank 9-16). `mpClick()` is gone.

## 3a21. The modes as RACK modules (2026-12-19)

- **`rackOctave`** (main.cpp): RACK's F4 octave on HWV2 is BEAT's OCTAVE line now; the variable is still read by the first board and
  marked `[[maybe_unused]]`.
- **Limit, not dead code**: DRUMS and MPC share the DRUMS bus (`g_grvModeIn[2]`), which also carries the Pads' sample keys (SAMPS,
  MICRO): routing it into the rack takes them along. Separating them needs the Pads engine's voices tagged by owner.

## 3a22. ECO at 16 kHz (2026-12-20)

- **`felucca/src/fe_tables_32k.h`**: ECO's Felucca tables at 32 kHz, no longer included (`fe_tables_16k.h` now); its generator's
  `--fs 32000` still makes it byte for byte.
- **Braids' `sr32000` tables** (`engine/mi/braids/resources_sr.cpp`): no rate uses them whole any more; their
  `lut_oscillator_increments` is 16 kHz's (an octave shift less, `braids_inc_sub`), the rest is unused.
- **Limits, not dead code**: Braids' percussions (its snare / cymbal / kick, fixed-point decays) and the DUST / TWIN textures ring
  longer or louder at 16 kHz; every DSP with a frequency above 8 kHz (ER Freq, RG's ring at 10 kHz...) is clamped there.

## 3b. Already deleted before this rule (recoverable from git `HEAD`, commit 0e77086)

Deleted on 2026-11-13, before the owner asked to keep everything:

- **X0X's whole sequencer** (`src/main.cpp`, the "DRUMS2/DRUMS3 STATE" section): `drumSTick()`, `drumSPatCycle()` /
  `drumSPatClear()`, `drumSInitState()`, `drumSDblPoll()`, `drumsSetKit()`, the `drumS*` arrays and
  `kDrumSDefault*`.
- **DRUM2's own 4-slot bank:** `drum2PatSave()` / `drum2PatLoad()` / `drum2PatCycle()` / `drum2PatClear()` and the
  `drum2Pat*` arrays.
- **303S's preset browser:** `s303s2PatCycle()` / `s303s2PatClear()` and `kT303S2RealPatterns`.
- **EUCLI's own clock:** `eucliTick()` and its state.
- **Per removed mode:** its `case` blocks (draw, keys, pots, buttons, entry hooks) and its `drawScreen()` page.

Bring any of it back with `git show HEAD:src/main.cpp`, if the material is wanted again.

## 4. Before calling the clean-up done

- `tests/run_sim_tests.sh`: everything passes.
- `pio run -e esp32-s3-devkitc-1`: builds.
- The RAM budget:
  - `tools/check_ram_budget.py` should show a lower figure;
  - flash, read the `[AUDIO] I2S running; internal free` boot line, then run `--update`.
- Grep that none of the symbols above is left.
- Update CLAUDE.md, `structure/SOFTWARE.md` and `docs/GUIDE_UTILISATEUR.md` where they still name what went.
- Empty this file down to what was deliberately kept.
