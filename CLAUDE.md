# GrvEP-fusion — context for Claude

**This is a fork of GrvEP** (same portable groovebox/synthesizer firmware for an ESP32-S3:
30+ modes, SD-card sample playback, OLED, 4×8 key grid, joystick, 7 potentiometers,
addressable LEDs), forked to run a friend's own graph-based DSP engine (from
`SevenistSynth_RitualMachine`, same hardware: https://github.com/sevenist/SevenistSynth_RitualMachine,
cloned locally at `~/projects/SevenistSynth_RitualMachine`) underneath GrvEP's own UI/UX.
**AMY, GrvEP's original synth engine, was removed on 2026-11-01**; the goal now is a custom
DSP optimized for the ESP32-S3 on top of that engine. `structure/MIGRATION_PLAN.md` holds the
plan and per-mode status (phases A-D done 2026-11-01 — CRUNCH and TRACKER were removed; what's
left is phase E, the DSP work); `python3 tools/amy_report.py` checks no facade function is
empty. Proposition 18 (his rack, FM, Strings and sample tools in GrvEP's modes) is under way:
MODE_RACK (steps 1-2) is in; saving racks, FM, Strings and the sample tools are next.

The same application code (`src/`) runs on four targets. **Read this whole file before
touching build config, the audio path or the vendored engine.**

## HWV2 — the 20-key board, the main target since 2026-11-29

The owner received the friend's second prototype (HWV2, "GRV-mini"): a 4×4 + a function row F1-F4 (20 keys, on a CH32V006 scanner),
a 128×160 colour TFT, 8 pots with end stops and an LED each (VOLUME, K1-K4, R1-R3), 2 detented encoders with pushes, PLAY + B1-B3,
a 6-LED VU meter, the ES8388 codec, a 4-bit SDMMC card. **This tree now continues on it**; the 32-key version (HWV1) is saved in
`~/projects/SynthBox_32` (a local git repo, no GitHub remote yet) and still builds here (the default env). The HWV2 layer came from
`~/projects/GrvEP-mini` (its plan: `structure/HWV2_PLAN.md`; the friend's 096222f cold-start fixes added: codec retries, panel set up again).
- Build / flash: `pio run -e hwv2 -t upload --upload-port /dev/ttyACM1` (~9 min a full build, ~2 after a main.cpp change; it also builds and writes the transfer firmware in app1, MODE_XFER below): the CH343
  (`/dev/ttyACM1`, also the serial log and `tools/hw_test.py`). The module's own USB is `/dev/ttyACM0` only under the friend's firmware
  (ours makes it a USB MIDI device). Simulator: `cd simulator && ./build.sh hwv2`
  (`build_hwv2/`), suite `tests/run_sim_tests.sh --hwv2` (`tests/sim/` then `tests/sim_hwv2/`; a screen that differs on HWV2 by design has
  its golden in `golden/hwv2/NAME`, used first by the HWV2 runner). `screen ppm FILE` (HWV2 runner): the screen in its colours.
- **The owner's choices (2026-11-29)**: K1-K4 absolute with a **catch** (they act once they reach the value they edit: `potLive()`'s
  value where the mode has one, else `pots[].value`; LED dim until caught; `hwv2PotsToAccum()`; **the ends** (2026-12-15, the owner: "ça bloque à 0.99"): the last 1.5 % of each end count as the end, and reaching it moves the value exactly to its end (a knob at its stop does not always read 0 / 1, and its last creep was under the movement threshold); runner / bridge `ktgt1..4`, test `sim_hwv2/81_potards_butees`; **the value kept on the knob** (2026-12-23, the owner: "à 50 % [...] ça bloque vers 80 %"): FM1 / DX7 had no `potLive()` case, so the catch compared the knob with `pots[].value` (unrelated) and the instrument's value ran ahead / behind; now their knobs' own values (kits: TUNE / DECAY, a whole travel = the whole range on HWV2), and past 2 % (`kFollow`) a value behind the knob is brought back to it, one ahead waits; FM1's automation lanes are absolute now; test `sim_hwv2/120_potard_lent`), **R1-R3 global macros** (R1 a DJ filter
  on FILT: LP left / off at the centre / HP right; R2 REVERB's level; R3 DELAY's; 0 = the FX off; `hwv2MacroApply()`), VOLUME = the
  master volume where it sits (`gVolGlobal` = 2·pos², always: no catch, from the boot; 2026-12-04, the PARAM default volume no longer applies on HWV2; the runner's `vol` sets the knob); **notes in fourths** (`HWV2_LAYOUT_NOTES`, `hwv2LayoutFor()`:
  FM1 (not its kits), LPLY, I303, RACK, SYNS; the 16-step sequencers FOLD: their 16 steps; the rest COLS: the old grid's left half),
  **a full colour redesign, mode by mode**. 2026-11-30 (the owner): **F1-F4 = the old B1-B4** (play, rec, FX, pattern; PLAY was B1 too until 2026-12-03: the automation's button now),
  **no octave keys** ("les 16 touches sont suffisantes"). Then (2026-11-30, the owner: "dans un mode, les boutons, les potentiomètres
  et le joystick permettent de manipuler ce mode de la manière la plus facile et complète possible"): **B1-B3 = the current mode's
  buttons** (`hwv2ModeBtn()`, labelled in the strip; the quick accesses are gone): FOLD = the top two rows 8 steps (grid row 3; B1: row 2,
  steps 9-16), the bottom two the 8 pads / parts (grid row 0; B2: row 1, their 2nd function: alterations, mutes, dice, pads 9-16),
  B3 DRUMS's page of 16 (`hwv2Page()` bits 1 / 2); COLS: B1 the old grid's other half (`hwv2ColsUsesHalf()`); NOTES: none yet. A grid
  overlay forces COLS and gives the mode its page back after. **The encoders (2026-12-01**, the owner, every mode, DRUMS included): **A turned = the BPM**
  (1 a detent, always: no fast step since 2026-12-04, banner), **A pushed = the menu** (opens it; in it: back to the tabs, then closes it); **B turned = the mode's
  pattern** (`hwv2PatSi()` / `hwv2PatStep()`: DRUMS, TRIG, ALEA, SIREN, FM1/FM2, DRUM2, 303S, SAMPS; queued at the bar's end as their
  other pattern keys), else P2 (its page / selection; turned while pushed: P2 in the pattern modes too); **B pushed in a pattern mode
  = "SUPPRIMER PAT X"** (`fm1ClearByEnc`, at the release, OK preselected): pushed again = cleared, any key / button / A's push / a turn
  cancels (a key that cancels does nothing else); elsewhere B pushed = the mode's action (the old joystick click, `hwv2ClickHeld()`).
  In the menu: A = P2, B = its items (P3), B pushed = select. Runner `clearask`; test `sim_hwv2/09_encodeurs_motifs`.
  **FM1 / FM2 (2026-12-03**, the owner: "l'encodeur B serve à changer l'instrument, et B1-3 les patternes"): B turned = the instrument
  (`fm1InstStep()`), pushed = the next category; B1 / B2 the previous / next pattern, B3 the clear popup (`s_fm1ClearByB3`: "B3: OUI",
  B3 again clears); `hwv2Fm1Inst()`. Runner `fm1instno`, `fm1cat`; test `sim_hwv2/18_fm1_encodeur_boutons`.
  **FM1 / DX7's joystick on HWV2 = the sound only** (2026-12-18, the owner: "je ne veux plus que le joystick serve à changer les patternes ou la longueur, on peut le faire via le menu de F2 [...] du bending"): `fm1JoyNav()` (cursor / pattern), B2 held + the joystick (pages / length) and B4 held + the joystick are HWV1 only; on HWV2 the stick always bends (+-1 semitone in FM1 and DX7 since the same day, the owner: "un demi ton, pas un ton entier") / opens the filter (`audioFeJoy()`), except in the clear popup and the bank browser. tests/sim's FM1 scripts do HWV1's joystick lines as `hwv1only` and HWV2's buttons as `hwv2only` (the runner's prefix, its twin); `70_motifs_longs` is `#@HWV1`. **GAMME / BEAT: the joystick down = the line below** (it was inverted).
  **FM1 / DX7's K1-K4 vs the FX** (2026-12-21, the owner: "un lien en trop entre les K1-4 de l'instrument et les K1-4 du FX [...] si je
  quitte ce menu pour revenir à l'instruments, avec potentiellement des FX actifs, je veux que les K1-4 règle l'instrument"): the knobs
  are the FX's only while the FX grid is open (`s_overlay == OVERLAY_FX`), whatever FX is on; closed, the instrument's (an automation
  lane recorded on the instrument stays on it when an FX is turned on later). Runner metrics `fxsel`, `fxvNAMEp`; test
  `sim_hwv2/103_fm1_k_fx_separes`.
  **A list on K1-K4** (a type, a wave: `potEnum()`): the knob's catch steps the value until it is the one the knob points at (2026-12-09:
  it stopped 0.65 of a value short, so FX > DELAY > K4 could not reach RESO / the last type).
  **DRUMS: several step keys held** edit together (`trHeldSet`, each step its own released-untouched-goes-off bit; P4-P6 and row 1
  apply to all, each from its own value; help "N PAS"). DRUMS's help names the keys as on this board (HAUT / BAS / B2>BAS / F1-F4). Test `sim_hwv2/01` (the runner's `tribesel`).
  **MODE_INPUT** (`src/modes/input.inc`, AUTRE tab): every control's name and state, the mux's raw readings, the last change also on
  the serial port as `[IN] ...`. The joystick's push is debounced and ignored until seen up, as the friend's buttons; the boot log
  prints `[INPUT] raw at boot: ...`.
  **Each knob has its colour** (`kGrvKnobCol[]` in `include/grv_color.h`, the owner: "voir quel élément est affecté par quel potard"):
  VOLUME white, K1 red, K2 yellow, K3 green, K4 blue, R1 cyan, R2 violet, R3 pink: its LED, the banner, and on screen what it edits
  (`GC_POT(i)` for P4..P7; done in FM1's rows, SIREN's rows, the pot popup's cells, DRUMS's value line and help, INPUT). On HWV2 the
  screen names P4..P7 after the knobs (`GRV_POT_FMT` "K%d"). The pot popup (`drawPotPopup()`) shows them as on the panel (2026-12-01): four cells left to right, K1 / K3 a tile higher than
  K2 / K4, each its gauge.
- **Colour** (`include/grv_color.h`, `src/hwv2/color_hwv2.cpp`): modes keep drawing 1-bit with u8g2; each 8×8 tile has a foreground /
  background from a 16-colour palette (320 bytes; no 40 KB colour frame: PSRAM). `colClear()` with the frame, `colRect()` in a mode's
  drawing, the unset tiles themed when sent (`hwv2ColTheme()`: the header in `modeAccent()`, the rest white). Done: menus (classic: cells
  on tiles in their mode's colour; game: lands and houses), popups / banners, DRUMS, TRIG, FM1, SIREN. Next: MASTER (its 12 px rows are
  off the tiles), then every other mode. On HWV1 every `col*()` is an empty inline. Run `screen ppm` and look before calling a screen done.
  **Since 2026-12-08 the colours are 4 x 1 strips, not 8 x 8 tiles** (the owner: "les couleurs des textes ont tendances à baver, on
  dirait que la case de la couleur dépasse de celle de son texte"): `g_colAttr` = 32 x 160 bytes (5 KB of PSRAM, taken at the first
  `colClear()`; `colAttr(x, y)`), so a `colRect()` is exact in height and spills 3 px sideways at most; the display compares a tile's
  strips by a checksum (`colTileSum()`); the theme colours the header's rows 0-9 (its title and the line under it). **A `colRect()` must
  cover what it colours**: one smaller than its element, that leaned on the tiles' rounding, leaves part of it white (GAMME's selected
  line, the steps' bottom line in METAL / MACHINE / SIREN: fixed). To compare two builds' colours over the suite: the runner's
  `GRV_COLDUMP=DIR` writes the screen in colour at each golden; a `-DGRV_COL_TILES` build emulates the old tiles.
- Tests: `tests/sim_hwv2/` 01 pages, 02 knobs (catch, macros, volume, encoders), 03 buttons / menu, 04 screen / LEDs, 05 notes in fourths.

## MODE_MICRO — the device's audio input (2026-11-30, `src/modes/micro.inc`)

The owner: "un mode micro permettant de lire, d'enregistrer et de jouer les entrées de l'appareil". HWV2's ES8388 ADC is now on: the
I2S port runs full duplex (RX on GPIO 34, `src/audio_out_esp32.cpp`: each block's input read without waiting and handed to
`audioInputBlock()` before the render), the codec's start powers the ADC (input 1, +12 dB PGA, I2S 16 bits; `codec_es8388_input(sel,
gainDb)` changes it). audio_engine.cpp's "MICRO" section: the monitor mixed before the master FX (`audioInputSetMonitor()`), the peak,
a 32 KB PSRAM record ring (taken at the first REC) that the mode's tick writes to `/REC/MICnnn.wav` (mono 16-bit 44.1 kHz), then the take
goes on the key it was recorded from, **playable the moment it stops** (2026-12-01, the owner: "comme n'importe quel sampler": `SmpLiveWriter` in `src/smp_import.*` writes the WAV's `.smp` cache while it records, valid for the WAV's final size, so no conversion; no normalisation pass: the take's peak gives `MicSlot::boost`, played through `PadBlob::boost`, a marked GrvEP-fusion change, x2^n after the level; LOOP the same). Encoders (2026-12-01): A / B = the selected key's start / end, a pixel of the view a detent, the view = the window +-25 % (`micView()`: the zoom follows), B pushed = the page; B1 the play mode, B2 REC, B3 delete (again: confirmed; anything else cancels; `micModeBtn()`, `audioUnloadKey()`, the WAV removed). Test `sim_hwv2/10_micro_sampler` (`micboost`, `micdelask`). **2026-12-05** (the owner: "réduire un peu le bruit d'entrée", "record sans devoir faire B2 à chaque fois", "le nom du sample [...] joué, ainsi que les fonction F1-4"): the input goes through a 60 Hz high-pass and a soft gate (`audioInputSetGate()`, a downward expander; B1 on the page ENTREE: OFF / FAIBLE / MOYEN (default) / FORT, off again at MICRO's exit); board, input 1 at +12 dB, nothing plugged: noise RMS ~4.3 samples, gated 1.1 / 0.5 / 0.1. An EMPTY key recorded at once (until 2026-12-06: it opens the files now, see SAMPL = MICRO below). The header names the selected key's take (`MIC012`, `>` while it sounds), an F1-F4 row (`fKeysDraw()`) sits at 112. Runner / bridge `micgate`, `micnoise`, `micgated` (RMS x 10); test `sim_hwv2/31_micro_bruit`. Then the same day: the noise reduction is continuous on K3 (page ENTREE; 0 off, 20..400 samples threshold, -10..-34 dB floor; `micgate` = %), the channel on B1 there; another key while recording ends the take and records on it; **K4 (SAMPLE) = a pitch shifter keeping the duration** (`MicSlot::shift`, saved in MICKEYS.TXT's 7th column): `src/grv_pitch_shift.h`, GrvEP's own engine module (two Hann-windowed heads on a 2048-sample line, straight through at 0) registered into the Pads engine (no vendored change) on the Pads' bus C (outputs 6 / 7 -> it -> the master), MICRO's keys on that bus (`audioKeysSetBus()`, `audioKeyPitchShift()`: one shifter, the key played last sets it). K1-K3 / K4 on a sounding key no longer restart it (that glitched, and flooded the 32-deep queue): `micLiveSend()`, every 30 ms at most, `audioKeyWin(..., trig false, liveWindow true)` (PadBlob::live_window). Test `sim_hwv2/33_micro_pitch_live` (`micshift`, the runner's `jump`). **16 samples, one per key** (the owner: "enregistrer et lire plusieurs samples via les touches
[...] les raccourcir, les allonger, un peu comme le mode stone"): the sample keys 0-15 borrowed while in the mode (`audioKeysBorrow()` /
`audioKeysReturn()`), COLS layout, a key held plays its window (`audioPlayKeyWin()`: start / end, loop with STONE's crossfade,
reversed, transposed; `audioKeyViewWave()` the screen's waveform); the keys' map is `/REC/MICKEYS.TXT`, the takes numbered after the
card's last. F2 arms REC, the next key records while held (a tap: latched until F2 or the key); page SAMPLE (encoder A): K1 start,
K2 length, K3 pitch, K4 once / reversed / loop / reversed loop (the last key touched); page ENTREE: K1 gain, K2 monitor, K3 channel, K4 the monitor's low-pass against feedback (`audioInputSetTone()`, 4 kHz, not on the recording).
The page ENTREE and a recording show the input as an **oscilloscope** (2026-12-01, `micScope()`: `audioInputScope()`, the input's last
2048 samples; 512 from a rising zero crossing, autoscaled; runner `micscope`); the monitor follows the master volume (`g_masterVolume` / 0.7).
F3 = FX (`fxTriggerBtn()`; a 4 x 4 overlay switches any mode to the COLS layout while open, `hwv2QuickTick()`). F1 / PLAY = monitor
(the `play` hook), F4 = the files since 2026-12-06 (input 1 / 2: B1 on ENTREE; **which is the mic and which the line in is unknown: the
schematic is not in the friend's repo — ask the owner what they found**). Runner:
`micin FREQ AMP` (a sine at the input), `micmon`, `micrec`, `mictakes`, `micin`, `micsamples`, `micpeak`, `micready`, `micslot`, `micpage`,
`micstart`, `miclen`, `micsemis`, `micmode`, `micfilled`, `micarm`; test
`sim_hwv2/06_micro`. Not yet run on the board.

**SAMPL = MICRO (2026-12-06**, the owner: "regrouper le mode micro et le mode samples, ils ont basiquement le même but, c'est juste la
source qui est différente"; picked: the name SAMPL, an empty key = the browser, SOLO and SQL kept): on HWV2 the menu's SAMPL opens MODE_MICRO
(MENU_MICRO off the tab; HWV1 unchanged; the old SAMPL's code: CLEANUP 3a6). A key holds a take or a card's file (`MicSlot::take` `MIC_FILE`,
its path in `s_micPath[]`, PSRAM; MICKEYS.TXT's 8th field, to the line's end), edited alike. The browser (`src/modes/browser.inc`: DJ's,
moved out of dj.inc, shared with SLICER) opens on an empty key or with F4 (the selected key's file replaced): line 0 records the input on
the key (latched), line 1 the folder's files on the keys from that one on, then the folder (B turned / joystick Y, A x6, B pushed / JX right
opens, JX left the parent; the same key or F4 closes). Recording: F2 armed, then a key (no longer an empty key alone). B2 (page SAMPLE)
= the play: TENU / SOLO (a key stops the others) / FILE (`micQAdd()`: the keys pressed loop, each its window once, `micWinMs()`); B3 on a
file = RETIRER (off the key, never off the card). The input 1 / 2 moved to B1 on the page ENTREE (E1 G .. E2 G+D). Runner `micdir PATH`,
metrics `micbrowse`, `micbrcur`, `micplaymode`, `micqueue`, `micqhead`, `micisfile`; test `sim_hwv2/34_sampl_fichiers`.
**One look for every browser** (2026-12-22, the owner: "je veux que le navigateur de fichiers dans SAMPL soit le même partout, il est bien
(notament dans SAMPS)"): the modes on the old list (`sdFiles[]`, 32 entries: SAMPS's FICHIERS view, MEDIA, FM1's bank) draw it with
`sdBrowserDraw(y0, rows, hint)` (main.cpp, after `drawSs2Slots()`): SAMPL's style (the folder on a grey bar, 8 px lines, the cursor inverted,
folders sand, files cyan, RECORD INPUT red). Their data and controls are unchanged (still 32 entries, not browser.inc's 160); MEDIA shows 12
lines (`kMediaRows`, = `hwv2SdBrowserLines()`).

**SAMPL, 2026-12-06 (2nd round**, the owner: "parfois des crash quand je switch d'un enregistrement à un autre", "un mode rec global via
F2", "F4 qui sert à sélectionner les options", "B1 et B2 [...] NORMAL/LOOP et NORMAL/REVERSE"): **the crash**: the keys run on `audioHdlr`
(priority 22, 5 KB of stack): a key ending a take closed its WAV, finished its .smp and saved the map there, beside `loop()`'s writes to
the same file. The keys now only ask (`s_micReqStart` / `s_micReqStop` / `s_micReqBrowse`), `micTick()` does the card's work (SLICER's key
stop the same: `slRecStopReq`). **Never do card work in a mode's key hook.** F2 = the REC mode (sticky: an empty key records on it; off: an
empty key opens the files, whose first line still records); during a take another empty key chains, a full key ends it and plays. F4 =
the options (`s_micOpt`, `MO_*`: input 1 / 2, channel, gain, noise reduction, JEU TENU / SOLO / A LA SUITE (the queue, "FILE" before),
TOUTES: BOUCLE / SENS (every full key at once), the selected key's file); B turned / joystick Y the line, A turned / joystick X the value,
B pushed +. B1 = 1 FOIS / LOOP, B2 = NORMAL / REVERSE (the selected key's `mode` bits 1 / 0). Runner `micopt`, `micoptcur`; tests 06, 10,
31 (6 takes chained), 34.
**SAMPL, 2026-12-07 (volume / noise**, the owner: "changer le volume en même temps qu'on joue un sample", "le même volume" for the
monitor and the samples, "les paramètres de filtre du bruit n'affectent pas l'enregistrement"): the master volume was applied twice to every
sample key (main.cpp passed `eff` to `audioSetSampleVolume()`: now `local`; every sample mode's level changed); `micVolFollow()` resends the
sounding keys live when the volume moves; the monitor = `0.7 * audioSampleLevel()` (the keys' own level); takes are no longer normalised
(`boost` 1: the gain sets the level; old takes keep theirs). F1 = the page ENTREE (K1-K4 gain, monitor, noise, feedback), a key = the
page SAMPLE (DEBUT, FIN, VITESSE, PITCH; K2 is the end now). **The gate is adaptive** (the board's noise did not move at any setting: a fixed
threshold of 20..400 sat under a source's noise, RMS ~330 at +12 dB): `g_nf` = the noise's PEAK, minimum statistics (the quietest
half-second window of the last 12 s, `kNfHist`, x1.25 for the minimum's bias; windows almost all zeros skipped: the board pads a short DMA
read with zeros; **nothing learnt while the input records**: a sound played across chained takes became "the noise" and the takes after the
first were cut by the gate's floor, the owner: "le premier sample record est parfois beaucoup plus fort", test `sim_hwv2/37`), the threshold
= max(10, `g_nf` x `audioInputSetGateAuto()`: x1.2..3 with the anti-noise), **a gate, not an expander** since 2026-12-10 (the owner: "le noise limiteur de sample modifie le volume en live": the ratio-4 expander lowered a soft sound ~4 dB and followed its dynamics): open = gain 1 exactly, closes once the follower stays under the close threshold (half the open one, at least the noise's peak) for 120 ms, floor -10..-34 dB (test `sim_hwv2/59_micro_porte_transparente`); a gain raised scales the
estimate up (`audioInputNoiseScale()`, never down). Board: 336 -> 45 / 26 / 15 / 6.7 at 30 / 50 / 70 / 100 %. Limits: a louder noise is
learnt in ~12 s, **a sound held 12 s without a gap (outside a recording) is taken for the noise** (tests holding sines: runner `micnr 0`), a gate cannot remove the
noise under a sound. HWV2 simulator: the input is always fed (+-1 LSB dither when idle; `micwhite AMP`, `micspike AMP HZ`, `micdrop N`),
metric `micnf` (also on the bridge, with `micpeak`). Tests `sim_hwv2/31_micro_bruit` (spikes, padding, loud noise), `36_micro_volume`.
**B1-B3 held** (2026-12-07, main.cpp's `hwv2QuickTick()`): in SAMPL and SLICER the mode buttons act at their release, held 0.5 s they
call the mode's hold (`micBtnHold()` / `slBtnHold()`), the release then does nothing. SAMPL: B3 held = "RETIRER TOUT ?" (`s_micDelAsk`
2), B3 confirms (`micClearAll()`: every key emptied, no file removed), anything else cancels; also F4's last line VIDER LA GRILLE (`MO_CLEAR`, B pushed: the same question,
2026-12-11); test `sim_hwv2/39_sampl_retirer_tout`.
**SAMPL in projects / the takes' numbers (2026-12-10**, the owner: "des audios qui s'enregistrent mais qui ne se lisent pas, le chargement
d'une config de SAMPLE ne remap pas les samples aux boutons"): a project holds SAMPL's keys (`kPj[]`'s "micSlot" / "micPath"; `pjApply()`
empties a key whose file is gone, writes MICKEYS.TXT, the mode's entry loads them; an older project leaves the keys as they are). Every
take counter (MIC, IN, LOOP, SLICE, MIX, GRAIN) starts after the highest number in /REC (`recHighest()`, main.cpp): the first free number
was taken, so after deleted takes the new ones wrote over a take still on a key. Runner `micnext`; test `sim_hwv2/60_sampl_projet_touches`.
**A key whose load failed is asked again** (2026-12-11, the owner: "les premiers samples enregistrés ne se chargent pas" after chained
takes): `micRetryTick()` every 700 ms (8 tries outside a recording), `[MICRO] key N: load failed (err E), asked again` on the serial port;
`audioKeySourced()`, the runner's `loadfail N` (the next N bank loads fail), metrics `micretries`, `micplayable`; test
`sim_hwv2/63_sampl_prises_relance`. Seen on the board: a chained take's .smp and WAV, right on the card, read
back with a wrong first block while the next take records (`smp: ... refused: ...`, then `unreadable (err 2)`); they load at the
first try after the recording stops (`s_micRetryAt = 0` in `micRecStop()`). The reason of the wrong read is not found.
**The load shown** (2026-12-24, the owner: "dans SAMPL, certains reste bloqué en LOADING..., je veux un affichage de chargement en
pourcentage, et un affichage de l'erreur"): `audioKeyLoadStage(key, &pct, &err)` (KLS_NONE / WAIT / QUEUED behind another conversion /
CONVERT with its % (`SmpImporter::percent()`: the source's bytes read, then the normalisation) / LOAD / READY / FAILED); SAMPL's view
says CHARGEMENT 42% with a bar, EN ATTENTE, or ERREUR: FORMAT / FICHIER VIDE / MEMOIRE / CARTE SD / TROP DE FICHIERS in red with the
retries ("NOUVEL ESSAI n/8", "ABANDON: B3 RETIRER"); the grid's cells "3 42%" / "3 ERR". **`KEY_ERR_EMPTY` 4**: a file of 44 bytes or
less (a recording never closed: on the board its size stays 0), not asked again. The owner's stuck keys were two REC takes of 0 bytes
(/PROJETS/P020, P021). Runner `sdjunk NAME [BYTES]`, metrics `micstage` (KLS x 1000 + % / error), `micretry`; test
`sim_hwv2/125_sampl_chargement_pct`.
**A take written wrong is thrown away** (2026-12-25, the owner: "certains enregistrement / chargement ne marche pas, ça fait soit une
erreur de chargement, soit le sample chargé en étant bug (un son strident). Pourtant, par moment, tout fonctionne"; board not
connected, not reproduced): the take's WAV and its live .smp each had the default 4 KB stdio buffer in internal RAM (REC's lost writes of
2026-12-24), so every recorder of the input now opens with `setBufferSize(512)` (SAMPL's WAV and MICKEYS.TXT, `SmpLiveWriter`,
`SmpImporter`'s output, LOOP, SLICER, RECORD INPUT, GRANU's SAUVER, DJ's REC); SAMPL counts its failed writes (`s_micWrErr`) and reads the
take back once closed (`micTakeCheck()`: the size, RIFF / fmt / data, the rate, 16 bits); a take that fails is removed, its .smp never
finished, "CARTE / ECRITURE PERDUE: REESSAYER", the key left as it was (`s_micBadTakes`, serial `[MICRO] ...: N writes failed or wrong
when read back, take removed (internal free N)`). The data blocks are not read back (a write lost in the middle with no error stays
possible). Runner `writefail N` (the next N writes of a file fail), metric `micbad` (bridge too); test `sim_hwv2/131_sampl_ecriture_perdue`.
**The recordings' format: PARAM's REC CANAUX / REC FREQUENCE** (2026-12-25, the owner: "régler l'enregistrement des .wav, en mono ou
stéréo, et en khz dans le menu param"): HWV2's cards 12 / 13 (`g_set.recCh` 0 mono / 1 stereo, `g_set.recRate` an index of `kRecRates[]`
44.1 / 32 / 22.05 / 16 / 11.025 / 8 kHz; `recFmtCh()`, `recFmtRate()` capped at the engine's rate: ECO records at 16 kHz). Every recorder
writes through **`RecWav`** (smp_import.h: `begin(path, inCh, inRate, outCh, outRate, live)`, `write()`, `finish()` = the header, the file
read back and checked, false on any error, `abort()` / `remove()`; 512-byte stdio buffers; an 8th-order Butterworth low-pass at 0.45 x the
new rate then linear interpolation; 2 -> 1 averaged; the live .smp the mono mix at the WAV's rate, `SmpLiveWriter::begin(src, rate)`);
`recWavOpen(w, path, live, mono)` in main.cpp; the writers are PSRAM_TABLEs (`s_micW`, `lpW`, `slRecW`, `s_irW`, `s_djRecW`,
`s_pjRecW`, `s_pjStemW[]`). The record ring holds frames of `g_recCh` channels (`audioRecStart(ch)`, false while a take of the other format
runs; it grows to 32768 samples at the first stereo take); the input in stereo when its channel is both (each side its gain and 60 Hz
high-pass, the gate shared; else the mono copied), the output's limiter one envelope for both. REC's tracks stay mono; the modes count
in engine frames (LOOP's period, REC's loop). Not changed: GRANU's SAUVER, DUO's buffers. Runner `recfmt CH HZ`, `micinr FREQ AMP` (the
right channel's sine), `wavread PATH` (metrics `wavch`, `wavrate`, `wavframes`, `wavbits`, `wavok`, `wavhzl` / `wavhzr`, `wavrmsl` /
`wavrmsr`), metrics `recch`, `recrate`; tests `sim_hwv2/132_rec_format_wav`, `133_rec_format_pistes`.
**RECORD INPUT in every sample browser** (same day, "dans BREAK, STONE, GRANU..."): `src/modes/inrec.inc`. `sdListDir()` puts
`kSdRecLine` ("* ENREGISTRER L'ENTREE", a "folder": the loops over files skip it) right after ".." in STONE, GRANU, BREAK, SAMPS
(`irBrowserMode()`, HWV2); DJ's browser has it above its first entry (`djBrMove()`, `s_djRecLine`, into the deck pushed). The click chain
starts it (`irStart()`: MICRO's input settings, `/REC/INnnn.wav` + live .smp, 60 s), a key / a push / leaving the mode stops it
(`irStopReq()`, done in `irTick()` from `loop()`), a red box over the screen (`irDraw()`); then the list shows `/REC/` on the take and
`irClickPulse()` fires one click: the mode's own pick code loads it. Runner `inrec`, `inreclen`, `inrecn`, `inrecloaded`; test
`sim_hwv2/35_record_input`. GRANU's entry reset `gran2[]` with a memset over its String paths (leaked them on the board, crashed the
simulator's): now `Gran2State{}` each.

**The F1-F4 bar** (2026-12-09, the owner: "pour tous les modes, quand F1-4 ont des fonctionnalités, je veux afficher une barre qui résume
leurs fonctions, comme dans FM1"): the strip draws `ctrlLabelsFor()`'s button labels (physical order) on y 144..151 ("1 PLAY 2 REC..."),
unless the mode drew its own F row this frame (`drawBtnRow()` / `fKeysDraw()` set `g_fRowDrawn`), the menu or an overlay is open, or all
four are "-". A mode whose F keys do something new: give it its labels in `ctrlLabelsFor()` / its `labels` hook.
**The battery in the menus** (2026-12-08, the owner: "une icone indiquant le niveau de la batterie sur l'ecran dans les menu, mais pas
touché aux modes"): `hwv2BattIcon()` at the strip's right (x 82..126, y 134) while `menuOpen` (every navigation; INDUSTRIEL's strip too),
MODE_BATTERY's scale (6.0..8.4 V). The runner's `batt V` (`g_testBattV`, 0 = the reading).

## The game menu's colour design (2026-11-30)

The owner: "un réel design graphique", not only colours. `include/grv_color.h`'s **background canvas**: a 4-bit colour per pixel
(10 KB of PSRAM at first use, `colBgBegin()` each frame, off again with `colClear()`) under the 1-bit u8g2 layer: a pixel drawn is its
tile's foreground, a pixel left off is the canvas's colour. Primitives `colBgRect / Disc / RRect / Dither / VGrad / Sprite`. The game
menu (`gmDrawMapHw()`, `gmDrawLandHw()` in `src/menu_game.inc`): a sea in a gradient with drifting waves and clouds, islands (shadow,
beach, grass, a badge with the land's logo), sand bridges, a coloured walking character (`gmHeroHw()`), villages of houses in their
mode's colour with roofs, lit doors and smoke, streets on the 8×8 tiles; the iris masks the canvas too. The palette's 16th colour is
SAND (was BROWN, unused). Next: the same canvas for the modes' screens.

## One synth engine, one render point

- **The engine** (`engine/` — `SevenistSynth_RitualMachine`'s `framework/engine/`):
  graph-based (`GraphDesc`/`Engine::load()`). `src/audio_engine.cpp` is the facade GrvEP's
  modes call (`audio_engine.h`); it runs several `Engine` instances ("roles": the main
  graph, T303, the "mod" wavetable voice, one shared Pads instance for drums and every SD
  sample) plus a few hand-written voices of its own (OMNI's strum). Canonical minimal usage:
  `SevenistSynth_RitualMachine/apps/template/src/synth.cpp`.
- **One render function**: `audioEngineRenderBlock()` (every engine, the strum voices, the
  master FX chain in activation order, FX Punch, the limiter). Two callers only: the audio
  output (through `audioOutRender()`, which also feeds the USB audio card when it is built: off by
  default, `GRVEP_USB_AUDIO_CARD`, its capture breaks next to USB MIDI and froze FL Studio) and the headless
  test runner. Change the sound there, once, and every target follows.
- **The audio output is the engine's HAL** (`engine/hal/hal_audio_out.h`,
  `audio_out_start(render, sample_rate)`), started at the end of `audioInit()`:
  - `src/audio_out_esp32.cpp` on the board — ported from the friend's
    `framework/boards/hwv1/audio_out_esp32.cpp`: I2S on its own task on core 1, 64-frame
    writes paced by the DMA. Its once-a-second statistics go to `audioOutReport()`, which
    prints `[AUDIO] ... late ... dropouts` on the serial port for the first seconds after
    boot and whenever a block was late or the DMA ran dry (formatted on the audio task, **printed by `loop()`**,
    `audioReportFlush()`: a `Serial.printf` there blocked the audio task ~15 ms and itself caused a dropout every second
    it had something to say, 2026-11-22) — the first thing to read when
    the board's sound misbehaves. (Measured 2026-11-01: render ~0.23 ms per 1.45 ms block.)
  - `simulator/audio_out_miniaudio.c` for the desktop simulator, Android and Web
    (miniaudio, vendored in `simulator/third_party/miniaudio/`). It also keeps the
    `output_ring` the spectrogram/EQ windows read.
- `loop()` is no longer paced by the audio (AMY's `amy_update()` used to block on each
  block): on the board it yields one tick (`vTaskDelay(1)`) per pass. Since 2026-11-17 it runs on
  **core 0** (`-DARDUINO_RUNNING_CORE=0` in `platformio.ini`, priority 3 set in `setup()`, above the
  card loader's 2): the audio task has core 1 to itself. **The card's reads run on their own task** (2026-11-23,
  `SdFileStorage::startReader()`, "sdRead"): not pinned, priority 3 (loop()'s), it runs on core 1 whenever the audio task
  waits and shares core 0 with the UI a tick at a time; the loader only queues reads (`submit()`) and collects them
  (`poll()`). A 4 KB read is ~7.6 ms of polled SPI on the board's card (`sdbench`, below; 2 ms a lone sector), ~50-80 a
  second while ALEA streams: run by the loader above loop() they stalled the UI ~50 ms in every mode ("ça fait lag les
  autres modes"), pinned to core 1 they had only what the audio left (underruns). It uses no FPU (an Xtensa task using it
  is pinned to that core). The simulator reads inline (`kPumpReads`). The streamed files have a 512-byte stdio buffer
  (`setBufferSize(512)`: 10.6 -> 7.6 ms a read, ~3.5 KB of internal RAM back per file; 74 KB free after boot), and
  the storage keeps 8 files open (`kOpenMax`, `SD_MAX_FILES` 14: with 4, ALEA's 8 pads reopened a file, walking
  `/grvsmp/cache`'s hundreds of entries, at almost every read; each open file costs ~3.5 KB of internal RAM). The power
  latch check no longer `delay(50)`s (on USB power `PWR_SENSE` reads low: `loop()` froze 50 ms twice a second).
- `src/amy_ids.h` keeps AMY's wave/filter ids (`SINE`, `PULSE`, `FILTER_LPF24`...) because
  many tables in `main.cpp` still name sounds that way; the facade translates them.
- **The engine is vendored, with a few GrvEP-fusion changes marked as such in the source**:
  `engine/modules/sampler_modules.*` (live tune/direction on a sounding pad, `PadBlob.reverse`
  and `decay`, the reversed window `end < start` used by GRANU/BREAK's reversed slices),
  `SampleBank::kMaxSamples` 32→64, `Engine::commands_pending()` (an engine rendered only while it sounds
  must also be rendered while commands wait, or a 32-entry ring fills and drops the next note-on: I303
  went mute after a pot move), and every module file's `type_of<T>()` (a temporary probe
  instead of one static instance per module type: ~20 KB of internal RAM); since 2026-11-23 a stream keeps its ring's
  blocks across notes of the same load (`Stream::start()`'s `epoch`, `SampleSlot::epoch`; `ENGINE_RING_KEEP` 0 to compare),
  Pads preferring a free voice whose ring holds the sound (`Sampler::keeps()`): ALEA's pads restarted at each step read
  the same blocks again (test `61_flux_relance`: 1517 reads in 10 s -> ~710), and a block is read only within 200 ms of
  its playhead (`ENGINE_READ_HORIZON_MS`). Keep new changes there minimal and marked, so the
  friend's upstream changes can still be merged.

## MODE_FELUCA ("FM1") — the FM-1 custom firmwares' instruments

`felucca/` vendors the Felucca-Engines unchanged (MIT; `felucca/README.md`); `src/felucca_host.c` is GrvEP's host for
them (one C translation unit: voices, Felucca-like ADSR, mono / glide, accent) plus `src/baud_va.inc`, GrvEP's VA
engine for Baud Girl's FM-1+VA presets (`src/baud_presets.h`, decoded from her published pack with
`tools/baudgirl_va_decode.py`; her firmware is closed), merged in one 128-instrument bank of 8 categories
(`src/fm1_bank.inc`, with GrvEP's own sounds on those engines). Each instrument's level make-up is
`src/fm1_gain.inc`, **generated by `tools/fm1_levels.py`** (rerun it after changing a sound); the whole bank then
sits at `kFm1Level` (-12 dB, the owner: "FM1 est 12 dB trop fort") in `audio_engine.cpp`. After the bank, a KITS
category in `main.cpp` (`kFm1GenKits`: three kits generated from the cooked drum pads, each key a pad at its own pitch
/ decay; then one kit per SD folder, on the 32 sample keys borrowed with `audioKeysBorrow()`/`audioKeysReturn()`;
on a kit, B4 browses the card's folders to pick one as the bank, `fm1BrowseOpen()` / `fm1BrowsePick()`). The SD kits
are found once, when first needed (`fm1ScanKits()`), never at FM1's entry; directory listings use
`getNextFileName()`, never `openNextFile()` (which opens every file: entering FM1 took 39 s on the board's card). The
host itself is made at boot (`feHostInit()`), not on the audio thread at the first entry (it caused a dropout).
ACID (2026-12-03 / 04, the owner: "le filtre reste ouvert", then "j'aimais bien la version précédente"): Felucca's preset unchanged, copied in
`GX_ANALOG` (`GX_ANALOG_ACID`) so the host knows it: its filter keeps the envelope's peak while the note is held, falling with the release
(`g_fhold` in `felucca_host.c`); the level still decays as Felucca's. Test `sim_hwv2/26_fm1_acid_filtre`. 4 patterns of 16 steps (`fm1Pats`, factory content in A minor), B1 play, B2 record (stopped: step entry,
`fm1StepRecord()`), B4 held + JX pattern, B4 held + JY down clear after a confirmation popup (`fm1ClearAsk`, common
to the sequencers: DRUMS / 303S the same), the joystick alone bends / opens the filter (`audioFeJoy()`), the click
leaves the mode (to the menu; in the popup it validates). A synth's pattern notes are stored without the octave: B4's octave transposes them at playback. Mono is kept only
for the sliding sounds (acid, REESE, SYNC BASS, leads: "GLIDE" on screen, `fe_inst_mono()`), which glide (~35 ms
constant-time) from the note held or still ringing, one slide per pair of notes (A B C: A slides into B, C is a new
note; `g_slid`, test `43_fm1_slide_paire`; since 2026-12-15 a key released back onto a held one ends the pair: A held, B tapped again and again glides each time, the owner: "si je fais 1 maintenue et 2 2 2 tapoté, on maintienne la note 1 avec des glide sur la note 2", test `88_fm1_glide_tenue`); the other basses are polyphonic (`FEP_()` overrides a factory
preset's mono flag in `fm1_bank.inc`). OMNI's chords play FM1 instruments too (`omniFeInst`, `fePlayMode()`), loaded "held" (`audioFeLoad(i, true)`:
full sustain, polyphonic — the omnichord's continuous chord), and its strum plate plays the same instrument
(`omniStrumHit()`, P4 its notes' length, at most 5 held beside the chord's 3 in FM1's 8 voices). The host renders
from boot (FM1's pattern plays on the shared clock); the UI posts through a queue (`audioFe*`), and the knobs are
mirrored UI-side from the instrument's own values (`fe_inst_knob()`: a first turn never jumps). The owner's rule
(2026-11-13): a new instrument or feature ports the FM-1 firmwares' own code and presets when their licence allows,
rather than approximating them. Tests `30_fm1`, `32_fm1_kits`, `34_fm1_bank`.
**A step's notes keep their played order** (2026-12-25, the owner: "si jamais je joue plusieurs notes sur un même tempo, tu dois
retenir quel note est joué en premier, pour les instruments glide comme acid 303"): a step's slots are played in slot order, and a
note written took the first free slot (or kept its old one when replayed), so a gliding sound slid the wrong way. `seqStepPut()`
(main.cpp, before `FmTrack`) puts the new note after the others (the step compacted, a replayed note moved last, a full step loses
its last), `seqStepRemapKeys()` / `seqStepRemapMask()` follow the held keys' slots; FM1 / DX7 and rack_seq.inc (RACK, SERUM).
Runner metric `fm1order` (the first step's notes, n0 x 1e6 + n1 x 1e3 + n2; the runner prints a metric with 9 digits now); test
`sim_hwv2/130_ordre_notes_pas`.
**Long patterns (2026-11-25**, the owner: "une drum sur 16 pas et une FM1 sur 64 ou 128", inspired by Ableton's
duplicate and the Elektron / Electribe pages): FM1's slots hold `FM1_STEPS` 128, each pattern's length is `fm1Len[]`
(16..128), DRUMS (TRIBE) holds `TR_STEPS` 64 a part (its `last[]`; `TR_BAR` 16 is the bar). In both, B2 held + JY up =
x2 (the new half a copy, or what a /2 hid), down = /2 (`fm1LenChange()`, `trLenChange()`, undoable in DRUMS), JX right
= the next page of 16 shown (SUIVI = the playing one; `fm1View` / `trView`, `fm1ShownPage()` / `trShownPage()`; FM1's JX
left the previous one). Each pattern loops on its own length from where it started: `g_seqBars` (the shared clock's
bars) x 16 + `drum2Step` - `fm1Org` for FM1 (`fm1PosNow()`, `fm1Step` is that now), `trBars - trOrgBar` for DRUMS; a
change while playing waits for the bar's end (`fm1Queued` / `fm1QueueApply()`, `trQueued`) and starts at step 1;
GEST LIVE advances FM1 only at its pattern's end. Test `70_motifs_longs` (the runner's `fm1len`, `fm1pos`, `fm1page`,
`fm1view`, `fm1notes`, `fm1rec`, `tribelen`, `tribepage`, `tribeview`, `tribepos`). FM1's joystick alone with no note key held navigates (`fm1JoyNav()`, the owner: "quand aucune touche n'est pressée [...]
naviguer"): JX the page, JY up / down the next / previous pattern; a key held, it is the sound (bend, filter), and a stick
still pushed when the key goes up keeps that until it comes back to the centre. A pattern change shows SUIVI again.
Since 2026-11-26 that JX moves an **edit cursor** a step (`fm1CursorMove()`, `fm1RecCursor`, repeated while held; the page
shown is the cursor's), the owner: "que JX navigue dans le pattern et JY change de pattern [...] comme un piano roll"; REC
while stopped writes at the cursor, a note the step already holds is taken off (`fm1StepRecord()`). Runner `fm1cursor`.
**FM2 (2026-11-27**, the owner: "plusieurs FM1 dans master [...] différents instruments"): the same mode on a second
track. The Felucca host has two parts (`NPART` 2, `fe_part()`; the per-part globals are macros on `g_pt`, VA's `va_pp[]`),
every `audioFe*()` takes a `part`, each part its own bus (`MIX_FM2`). UI side the per-track state is `FmTrack fmT[2]`
(PSRAM, `fmTracksInit()`); the `fm1*` names are macros on `fmT[fmEd]` (`fmEd`: the track shown, set by the menu's
FM1 / FM2, `fmOpen()`), the shared tick plays both through `fmStepPlay(t)` / `fmQueueApply(t)` / `fmPos(t)` (never through
`fmEd`: the key task reads it). FM2's patterns are `fm2Pats`, the bank's sequencer `SEQ_FM2` (4: `g_patFilled` /
`gestActPat` are `SEQ_NSEQ` 5, GEST's grid keeps its 4 rows). Each track has its own octave (`fmOct()`). Kits: FM1 only.
Test `71_fm2`.

## FM2 = DX7 (2026-12-11)

The owner: "j'adore le preset de RACK FM DX7. Je veux remplacer FM2 par le mode DX7, qui serait très similaire à FM1, mais avec les
instruments de DX7". FM2 keeps MODE_FELUCA's second track (`fmEd` 1: its patterns `fm2Pats`, SEQ_FM2, the bus MIX_FM2, MASTER's row,
projects), shown as "DX7" (menu label, MASTER's track, the header "DX7 ROM1"; a theme's ONGLET may still say FM2: `menuItemByLabel()`
aliases it; runner `mode DX7` or `mode FM2`). **Its sound is audio_engine.cpp's "DX7" section**: every `audioFe*()` call on part 1
(`kFeDxPart`) goes to a small role engine of its own (`g_dxRole` on the arena, 27 KB: NOTE -> T_DX7 -> VOICE OUT, 6 voices, rendered
while a key is held / its release / commands wait, `kDxLevel` 0.6: an E.PIANO note ~ FM1's ACID; reloaded by `audioSetSampleRate()` and its
patch sent again); Felucca's part 1 gets nothing. The bank: the 128 DX7 factory patches (`dx7_factory`, 4 ROMs of 32: B turned the patch,
B pushed the next ROM, `fm1NextCategory()`), default E.PIANO 1 (11). K1-K4 (`audioDxKnob*`, UI's `fmKnobLabel()` / `fmKnobRange()`):
ALGO 1..32, FDBK 0..99, BRIL (-30..+30 on the modulators' levels, the carriers kept: `dx7_carrier_mask()`, GrvEP-fusion in
dx7_voice.cpp), REL (the release times x 10..400 %); each change converts the patch again and posts it (`dxSendPatch()`). The joystick X
bends +-1 semitone since 2026-12-18 (`DX7_TUNE`, a GrvEP-fusion param of the module). Test `sim_hwv2/71_dx7_mode` (banks, BRIL, bend, release, ECO);
`tests/sim/71_fm2` still plays the track's patterns (level ~ FM1's).

## One button scheme for every mode (2026-11-18)

B1 play (held 600 ms: the menu, in every mode), B2 rec / the mode's 2nd action, B3 FX (punch on press), B4 pattern /
octave / special; the joystick alone changes the sound (bend / filter in FM1, I303, 303S: `audioFeJoy()`,
`audioT303Joy()`; the shared swing / velocity only in the rhythm modes), a held button + the joystick navigates
(`joyUnderHold()`: B4 + JX / JY down = patterns / clear in FM1, DRUMS, 303S; GEN, I303's wave...; RACK's cursor is the joystick alone since 2026-11-24, B4 held still works).
Each mode's handlers keep their own button numbers: `btnMap()` maps the physical buttons onto them and
`ctrlLabelsFor()` permutes the labels; `handleButton()` defers B1 / B2 / B4 to their release (dropped when the
joystick was used during the hold, or when the press opened the mode from the menu). The table and what is next (the
shared browser, SAMPLER, its recording, the granular engine): `structure/SAMPLER_PLAN.md`. Test `45_boutons_homogenes`.

## Modes removed, merged (2026-11-13)

**Deleted on 2026-12-10** (the owner: "supprime le code inutilisé [...] les modes : OMNI I303 LIFE SWRN EXP2 EXP3"): those modes
(OMNI2 too), the PKMN / MOD2 / FELU / PRESETS overlays and the unused code the compiler found; what is left: `structure/CLEANUP.md` 0b.
The mentions of OMNI / I303 / LIFE / SWARM below are history.
The SYNTH tab is FM1, FM2, RACK, SERUM (2026-12-22) (`kMenuCatSynth`, the owner: "je veux dans synth FM1, FM2 et RACK"; since 2026-12-11 FM1 / FM2 are
no longer in SEQNC: "dans synth uniquement").

SYNTH, PRSET, PKMN (their sounds: FM1; the Pokémon sprites stay in `src/sprites/`), SERUM (MODE_MODULAR), MOD2, FELU,
AMBNT (all buildable in RACK) and X0X (DRUMS2/DRUMS3) are gone from the menu, the `AppMode` / `MenuItem` enums and
their dispatch. **What they leave unreachable stays in the tree during development** (the owner: keep a maximum of
material until the software is closed) and is listed in `structure/CLEANUP.md` for the final clean-up — a future
removal or merge adds its own entries there instead of deleting. The ambient engine / presets stay (NOOB2). **GROOVE and EUCLI were deleted on 2026-12-18** (the owner: "supprime vraiment EUCLI et
GROOVE"; EUCLI's rhythms are DRUMS's POLY K3 REMPLISSAGE; recents key "recent4"). Before that: EUCLI's lanes wrote GROOVE's drum tracks, GROOVE's clock played them, its entry hook resetting the transport and writing the
lanes when entered from another mode. Test `33_groove_eucli`.

**The sequencers' patterns** (DRUMS, 303S, SYNS, SAMPS, GEST): one bank, GEST's 8 slots (`g_*Pats`); B4 PAT/CLR in
DRUMS / 303S / SYNS = next of the first 4 / held: clear (`seqPatNext()` / `seqPatClear()`), an edit kept when another
is picked (`seqPatSelect()`); slot 1 starts **empty** everywhere (so a mode's own pattern plays alone), 2-5 with the
factory patterns of `initGestPresets()`, pattern N of each in A minor going together. They share the clock: playing
one plays the others' active patterns. **FM1 replaced SYNS** as the 3rd track: `fm1Pats[GEST_PATS]` is GEST's row
3 (`fm1Cur` = `gestActPat[2]`), it plays on the shared clock (`fm1StepPlay()` in the shared tick; `fm1Playing` =
`drum2Playing`), in the background like the others; FM1's host is open from boot and holds FM1's instrument except
while OMNI holds its own. Test `31_patterns`.
The shape tests (02, 03, 04, 06, 11, 19) play in LPLY, whose keys still play the main engine's SynthShapes.
SAMPS's B4 is still its SEQ/PAD view (its patterns are reached from GEST). Since 2026-11-19 SAMPS is DRUMS with 8
sample pads (`SS2_SLOTS` 8, keys 0-7): `ss2Seq[pad][step]` (0 off, 1 + `SS2_NRM/REV/RND/P50`), row 1 arms a pad's
alteration (`ss2PadAlt`), P4-P7 its pitch / length (a decay) / volume / RND range, played by `audioPlayKeyEx()`
(the key's blob carries tune, decay, gain); B2 = REC in the steps view; row 1's key plays the alteration it arms
(`ss2PlayPad()`); a reversed key starts at the end of its sound, not of its file (`smpSoundEnd()`, from the block peaks,
kept in memory as the source's mark). P1 in a mode with a track shows it in the volume banner (`mixGainApply()`;
`mixGainStep()`'s popup is P4-P7's). Test `50_samps_pads`.
DRUMS (2026-11-22): a step key held + P4-P6 = that step's pitch offset (`drum2SeqPitchOff`), decay (`drum2SeqDec`,
new in GEST's `GestDrumPat::dec`: 0 = the pad's) and level (`drum2SeqVel`); held + a row-1 key cycles its alteration
(`drum2Held` / `drum2HeldEdit`: a lit step pressed and released untouched goes off, as TRIG's); a step with any setting of
its own (pitch, decay, level other than 100, alteration) is lit white (2026-11-23). Test `60_pas_reglages` (`keyled ... white`).
DRUMS (2026-11-20): row 1's key shows the alteration it arms in a big centered popup (`bigPopupShow()`, drawn by
`drawMsg()`) and plays it (`drum2PlayMod()`, shared with the sequencer's tick); B4 held + JY up toggles CHAIN
(`drum2Chain`: at each bar's start the next filled pattern of GEST's 8, `seqPatSelect()`). Test `51_drums_alter_chaine`
(the runner's `drumpat`).

## MODE_NOISE — a coloured noise to test the screen (2026-12-03, `src/modes/noise.inc`, AUTRE tab)

The owner: "un noise coloré réglable en taille, en couleur, en forme, en vitesse d'évolution afin de tester les capacités de l'écran". Full
screen since the same day (the 128 x 160, no status strip: `hwv2FullScreen()`; the cell map 128 x 160), the keys' and knobs' LEDs in the
screen's colours (`noLeds()`: each key its 32 x 40 part averaged, each knob a part near its place, `g_hwv2KnobRgb` / `g_hwv2KnobRgbMask`
read by `hwv2LedsBoard()`). The canvas painted on the colour canvas pixel by pixel: K1 the grain (1..16 px), K2 one of 8 palettes, K3 one of 8 shapes (5 random-cell
ones on a 16 KB PSRAM cell map, `smpBigAlloc()` at the first entry; PLASMA / NUAGE / ANNEAUX as values through the palette, 4 x 4 Bayer
dithered), K4 the speed; rows 1-2 the shapes, 3-4 the palettes; B1 the info lines (frames a second and the share of tiles the panel got:
`g_hwv2Frames` / `g_hwv2Tiles`, counted in `hwv2DisplaySend()`), B2 a new draw, B3 frozen. Runner `noise*` (`noisehash` the canvas);
test `sim_hwv2/20_noise`. FX > LFO (OVERLAY_FX_MOD): P7 / K4 = the parameter modulated (2026-12-03; `potLive()` gives its place for the
catch), runner `fxlfo NAME`, `fxlfoparam`, test `sim_hwv2/21_fx_lfo_k4`. `potLive()` shows the FX's values for any FX on only in TRIBE,
TRIG, ALEA, SAMPS, DRUM2 (their pots are the FX's then); SIREN, METAL, MACHINE only with the FX grid open (METAL's pop-up showed an LFO'd
LPF's values over its own, 2026-12-03).

## MODE_RACK — the friend's module rack

`ritual/` holds his rack model and its graph compiler, copied unchanged (`ritual/README.md`):
`rack_t` (16 slots on rows 1, 2 and M) is pure data that `main.cpp` edits with `core/rack.h`;
`audio_engine.cpp`'s "RACK" section compiles it (`rack_graph_build`) into one of the four parts' `Engine`s,
created at boot on the shared arena (`g_arena`, see "RAM is tight"). A changed
structure reloads the graph, a moved value is only posted (`audioRackApply()`). Not offered in the
mode: the sampler module (no sample bank on that engine) and the motion sequencer (no editor yet).
**Synth types** (2026-11-24, proposition 08): the PRESET family's first two items set `rack.cfg.type` to FM (his DX7 voice,
128 factory patches, `ritual/core/dx7*`) or STRINGS (`T_STRINGS`, his `synth_params_t` `str` + amp envelope, through
`audioRackParams()`); a factory rack sets MODULAR back. Rows 1-2 are then one cell (`rackSynthSel()`, the branches kept as
data), whose P4-P7 pages are `kRackFmPages` / `kRackStrPages`; row M's FX play after it. Voices measured on the board
(2026-11-24, a chord of as many notes, render load, idle ~0.22): FM 4 0.61, 6 0.77, 8 0.94 (late blocks); Strings 8 0.43,
16 0.54, 24 0.66, 32 0.80. Caps: FM 6 (`kRackFmMaxVoices`), Strings 24 (`kRackStrMaxVoices`, 8 at start; his 8 / 32). **Plaits models do not fit at 4 voices**
(an OSC on one: 1.06-1.73, dropouts; Braids 0.7): open, proposition 08. Runner: `rackvoices`, `rackwave`. Each type's level make-up: `kRackTypeGain` (+10 dB). **2026-12-11** (the owner: "les preset FM et STR soit considérés comme un osc, qu'on puisse les supprimer comme n'importe quel module"): FM / STRINGS are also the SOURCE family's items after OSC (`rackMenuItems()` +2, `rackInsertPicked()`); their cell is deleted like a module (`rackSynthDelete()`: rows 1-2 emptied, the modules the cell kept go too, MODULAR again, row M kept); a module picked on the cell replaces it the same way. Runner metrics `rackkind` (SYNTH_*), `rackbr`, `rackrowm`; test `sim_hwv2/69_rack_fm_module`. Test `63_rack_fm_strings` (the runner's `racktype`).
Then (same day, the owner: "que les FM DX7, STR ou FM1 dans RACK se comporte comme un osc, qu'on puisse en mettre 2 sur les lignes 1 et 2"; "B3, un appui simple change de page du module, un appui long propose de supprimer"): **DX (FM DX7) and ST (Strings) are SOURCE modules** (`MOD_DX7` / `MOD_STRSRC` appended in rack.h; `dx_mp`: Ptch 1..128, Algo, Fb, Lvl; `ss_mp`: the STRINGS page's values), the rack stays MODULAR; PRESET's FM / STRINGS = a modular rack with that module alone on row 1 (`rackPresetSource()`). rack_graph.cpp (GrvEP-fusion): a `T_DX7` node per DX (its patch `dx_patch[]` by set_blob at the load, `RackGraph::kMaxDx` 2; **`dx_count` reset at each build**: a rack loaded after a two-DX one kept the second patch and a single DX stayed mute), a `T_STRINGS` node then a `T_GAIN_V` (+10.2 dB) on its aux id; the old types' make-up is in the modules (DX gain x3.4, Strings' gain node: within 4 dB of an OSC); a branch whose sources are all DX / ST has no AMP ENV (`own_env`: their own envelopes, the tail from their release). Voices: `rackCapVoices()` (1 DX: `qRackFmMax()`, 2 DX: half, at least 2). **B3 = the module's next page; deleting = B1 (the menu) then B2 "SUPPR"** on the selected module / the FM / STRINGS cell: "B2: SUPPRIMER X ?" over the menu, B2 again deletes and closes it, B1 / B3 / B or JX turned cancel (`rackDelAsk`; the owner, same day: "B1 ouvre le menu de module, et B2 propose supprimer module actuellement sélectionné"; B3 held asked it for a few hours). Runner `racksrc DX|ST`, metric `racknv` (the rack's voices); test `sim_hwv2/70_rack_dx_st_sources`. **An OSC's Alias and Sync** (2026-12-25, the owner: "le paramètre Q ai un nom plus explicite, et rajouter un paramètre hard sync affin de
forcer l'alignement de phase aux autres OSC"): Q is shown "Alias" (Blep / Mip / Naive, rack.c); **Sync** (`MP_OC_SYNC`, appended, Off / On,
shown on a classic wave with an OSC before it in its row): rack_graph.cpp cables the row's first OSC's output into its `In 1`; the engine
Osc (GrvEP-fusion in synth_modules.cpp) has a 2nd input "sync": its phase starts again each time that signal goes from negative to >= 0
(`run_sync()`, every wave / quality, the reset not band-limited; unplugged = `ctx.silence`, not looked at: bit for bit as before). A row
with a synced OSC runs its first OSC at full level and applies its Lvl after (`row_sync`): at Lvl 0 it still leads. Not on the engines /
models (OSCX, MI). Test `sim_hwv2/128_rack_osc_sync`. **An ENV with no target = the row's ADSR** (2026-12-25, the owner: "je n'arrive pas à faire de système ADSR facilement [...] si on place
un module enveloppe, avant ou après les modules en Target none, ça module le volume global des modules comme une enveloppe adsr"):
rack_graph.cpp (GrvEP-fusion): the first MOD_ENV of a row 1 / 2 with no target (`amp_slot`) is that row's amp envelope in place of the
AMP ENV page (its node on the ENV's own id, gated by the note; Para's shared amp takes its values; DX / ST alone: on top of their own
envelopes), the voice's tail its release + 400 ms; anywhere in the row. Its DEST shows VOLUME (`rackEnvIsAmp()`), its links "-> VOLUME DE
LA LIGNE". Its Dpth is not used. Test `sim_hwv2/129_rack_env_volume`.
**F4 = the octave again in RACK** (same day, the owner: "dans RACK, je ne peut pas régler l'octave via F4"; "dans FM1, via F4, on ne vois
pas sur quelle octave on est réglé"): RACK's F4 opens a mode module's interface on such a module, else steps the octave (its label OCT /
MODE); `octStepShow()` (FM1, SERUM, RACK) shows a banner OCTAVE +N, and the sequencer roll's info row (`seqRollDraw()`: FM1, DX7, SERUM)
shows OCT+N; F4 tapped twice (ARPEGE) gives the first tap's octave back and hides its banner (`hwv2BannerHide()`). Test
`sim_hwv2/57_rack_sequenceur` (F4's octave in RACK). **FM1 in RACK** (same day, the owner: "en preset de RACK, je veux FM1 en plus de FM et STR"; picked: a shared source): `MOD_FM1SRC` ("FM", shown FM1; `f1_mp`: Inst 1..128, K1-K4 = the instrument's own four knobs, labelled and valued as in FM1, `rackMpLabel()` / `rackMpFormat()`; Lvl), SOURCE's 4th item and PRESET's 3rd ("FM1 LES SONS DE FM1", the factory racks one further). Shared-only: one instrument for the rack, played by Felucca's part 1 (free since FM2 = DX7; the facade's part id 2, `kFeRackPart`), whose output goes, at `kFeRackLevel` 3.6 (= FM1 mode's level), into GrvEP's `ExtIn` module (`src/grv_ext_in.h`, id 121, registered in RACK's engine: `g_grvExtIn` written by `feFinish()`) where the cell sits in the shared chain (after it: row M's FX; a source before it is summed through a `T_GAIN`). `rackF1Sync()` (audio_engine.cpp, at each `audioRackApply()`) loads the instrument / sends the knobs; RACK's notes also go to that part. Runner `racksrc FM`; test `sim_hwv2/72_rack_fm1_source`. Cost: none while it is not used (the host renders a part only with voices).
A reload that does not fit next to the sounding graph swaps in an empty rack first (`rackLoad()`, test
`arenahold`).
**The friend's engine and rack merged up to his `c972b2e` (2026-12-09)**: `engine/` and `ritual/` three-way merged
(`ritual/README.md` says how to do the next one: `SynthBox_rackmerge_wip/m3.py`). What it changed here: a modulator has
several targets (its first + mod cables); our modulator-aims-at-modulator is a layer on that (`ritual/README.md`); new
modules GN (Gain), HD (Hadamard FDN reverb), GL (Glitch) in RACK's menu (not his EF follower: audio cables); the reverb's
quality / stereo page. Pitfalls met, all fixed: **`Engine::shutdown()` now frees the command ring, only `init()` takes it
again** (`rateRestart()` for ECO's reload: RACK / 303 were mute at 32 kHz); the ring (32 x 264 bytes) comes from the engine's
heap (the Pads heap 768 -> 784 KB, or the runtime marks no longer fitted: a STONE / GRANU start far in a file waited); the plan
compiler's working tables (~45 KB) come from the heap at each load (the drum cook's temporary engine 48 -> 72 KB: NoMem); his
Pads fast path skipped our `PadBlob.decay` / `boost` (guarded); new `constexpr`s of `kSampleRate` (a variable here) made
run-time. **His IRAM placements (`SC_HOT`) grew by 53 KB**: the board booted with ~0 internal RAM (no audio task, a reboot loop)
while the static "RAM:" figure did not move (IRAM is not in it: compare `xtensa-esp32s3-elf-size -A firmware.elf`'s `.iram0.text`,
132 KB before, 136 KB after). `SC_HOT_X` (engine/dsp/config.h) puts those sites back in flash, SC_INLINE is a plain inline;
`-DGRVEP_FUSION_IRAM_ALL` restores his. The boot's `[PSRAM]` lines give the internal free too. Board (2026-12-09): internal free
36.5 KB at "I2S running", idle render 234 us. Runner / bridge `rackadd ROW CODE`; test `sim_hwv2/52_rack_fusion`. **RACK's ergonomics (2026-12-09**, the owner: "améliorer l'ergonomie de RACK, notamment avec B1-3, limiter le pop up de paramètres",
"je n'aime pas le mapping d'un LFO via l'encodeur B", "2 osc [...] je préfère une multiplication"): `rackDrawScreen()`: the rows' cells in
their family's colour (`rackFamCol()`: SOURCE green, FILTRE violet, MODUL orange, EFFET cyan; "x" = an OSC multiplying, "~" a modulator),
the module's name and page, **K1-K4's four values with gauges, no pop-up** (the cell turned lit, "~" on a modulated value), its picture
(an LFO at its depth with a dot at its phase and its rate) and its links (`rackDrawLinks()`: a modulator's targets with depths, else
what reaches it). The pages are `rackParamList()` (an OSC: Wav PW Lvl Crs first, what does nothing with its setting left out). HWV2:
**B1 PRESET** (the menu, its PRESET tab first then the modules' families, `rackFamAt()` / `rackFamPos()`; JX the tab, encoder B the
line; B1 / B pushed CHARGER / AJOUTER, B3 cancels), **B2 LIER** on an OSC (`rackLinkStart()`: the
joystick to the target, K1-K4 its modulatable parameters, `rackLinkTargets()`: a first turn links (`rack_mod_connect()`: several
targets), the next ones set that link's depth; B3 DELIER the last one; B2 FIN), **B2 MODULER** on another module (a new LFO linked the
same way, removed if nothing is linked), **B3 SUPPR** (twice). **2026-12-10** (the owner: "je ne veux pas du menu B2 lier pour LFO, je
veux que ça puisse se faire via le K4"; "comme pour FM1, F1 et F2 servent à play et rec [...] F2 + joystick, le F3 pour FX, F4 pour
octave"): a modulator's (LFO, ENV, EG...) **K4 = its target** (`RACK_P_TGT`, a pseudo value in `rackParamList()` at K4 of page 1:
AUCUNE + every reachable parameter, `rackTgtList()` / `rackTgtStep()` -> `rack_set_target()`; no B2 there); **RACK's sequencer**
(`src/modes/rack_seq.inc`: FM1's model, 4 patterns of 16..128 steps, 4 notes a step stored without the octave, on the shared clock
from `rkStepPlay()`; F1 PLAY, F2 REC (stopped: step entry at the cursor), F2 held + JY x2 / /2, F4 the next octave; **encoder B turned
= the pattern** (queued at the bar's end), **pushed = "SUPPRIMER PAT"** (since 2026-12-11, the owner: "supprimer le pattern via un clic avec confirmation sur l'encodeur B": `hwv2PatSi()` 12, pushed again: `rkPatClear()`, the pattern emptied at 16 steps), **turned while pushed = the page** (`rackPageStep()`; runner `encpushturn B N`); the menu open, B pushed picks (`rackPushB()`); the header "RACK P1 05/32 REC", `rkHeader()`. In
projects: `kPj[]`'s "rkSeq" + `rkCur` (test `sim_hwv2/58_rack_motifs_projet`). Runner `racktgt`, `racksel`, `rackpage`, `rk*`; test `sim_hwv2/57_rack_sequenceur`.
**2026-12-11** (the owner: "Glitch à l'air super, mais il ne marche pas correctement"; "un modul d'erosion, un peu comme celui de ableton"): the RACK engine never got the tempo (its `Transport` stayed at 120 BPM: Glitch's Div lengths ignored the BPM); `audioFxClock()` now sends `set_transport()` to RACK's engine when the rounded BPM changes (`g_rackTrBpm`, reset at each rack load / rate restart). **ER (Erosion)**, EFFET family, always shared: `T_EROSION` (87) in `fx2_modules.*` (GrvEP-fusion, after Ableton's idea, none of its code): a ~1.1 ms delay whose time is modulated by a sine / band-passed noise / two noises L-R apart (Mode), Freq 30 Hz..18 kHz, Wdth the noise band (Q 12..0.4), Amt (squared, 0.9 ms deviation at most; the modulatable value), Mix (the dry delayed alike: no comb); `MOD_EROSION` appended in rack.h, `er_mp` in rack.c. Runner / bridge `rackval CODE IDX V` (the last module of that type's MP_ value); test `sim_hwv2/66_rack_erosion`.
Then (the owner: "le glitch doit être réglé avec act sur 0 ou 1 manuellement [...] très peu pratique", "un module Rand, qui comme le lfo, modifie un paramètre [...] de manière aléatoire"): **GL's Act = Off / On / Auto** (an enum now, `gl_acts`; Auto: at each beat of RACK's clock a draw, with the chance **Prob** (page 2, `MP_GL_PROB`) the glitch plays that beat; engine `GLT_AUTO` / `GLT_PROB`, `Glitch::auto_tick()`); RACK's transport is posted under `g_rackCtl` and set back to beat 0 at each bar of the shared clock (`audioFxStepSync()` step 0: stopped and started in one block). **RD (Random)**, MODUL family (`MOD_RAND`, `rd_mp`: Rate, Smth, Dpth; K4 DEST like an LFO): the engine LFO's S&H with a new `LFO_SMOOTH` (GrvEP-fusion: a one-pole toward the held value, smooth x a quarter of a step), bipolar like an LFO (on GL's Act, on past 0.5: ~25 % of the time at 100 %). Runner / bridge `racklink FROM TO P`; test `sim_hwv2/67_rack_rand_glitch_auto`. **2026-12-12** (the owner: "que le module REPEAT ait à la place de Act le paramètre de Prob, renommé en density", "Dec [...] renomme le en qqch de plus explicite"): GL has no Act any more, always Auto: **Dens** (`MP_GL_DENS`, index 1, Act's place; 0 never, 1 every beat, default 0.5; an older rack's Act On / Auto = every beat) and **Fade** (`MP_GL_FADE`, was Dec: each repeat quieter by it); a modulation aimed at it (RD, LFO) adds to Dens at each beat's draw (`auto_tick(..., mod)`, GrvEP-fusion).
Then (the owner: "un effet qui vient perturber le son actuel, avec un paramètre de densité, un paramètre de type et un paramètre de destroy [...] comme erosion mais avec des dégradations plus numériques"): **GX = "Glitch"** (`MOD_DGLITCH`, EFFET family, always shared; the friend's GL now shows as "Repeat", its code / saved racks unchanged): `T_DGLITCH` (88, `DGlitch` in `fx2_modules.cpp`, GrvEP-fusion): accidents at random moments on the sound going through, Dens how often (gaps ~2.5 s .. 5 ms), Dest how hard (the modulatable value), Type STUT (a 90..3 ms loop of what just played) / SKIP (the read jumping back into the last ~180 ms, again and again: a stuck CD) / BITS (12..2 bits, held 1..~40 samples) / DROP (2..20 ms packets cut) / ERR (bits 5..14 flipped, samples held) / ALL (one drawn per accident), Mix; a 8192-sample stereo history from the RACK engine's heap (32 KB). Measured: Dens 0.6 alters ~half the time. Test `sim_hwv2/68_rack_glitch_numerique`.
**2026-12-12** (the owner: "le mode rack [...] doit rester sans limitation, mais j'aimerais quand même pouvoir visualiser ça : on va faire un système d'argent [...] 100$ [...] chaque module coute un prix qui représente la charge CPU"; "une ligne sans OSC ou instrument produise quand même du son"): **prices** (main.cpp, before `rackDrawMenu()`): `rackSlotCost()` (a module at its place: per voice x the rack's voices, or once when `rack_slot_is_shared()`; an OSC by its wave), `rackTypeCost()` (the add menu, by the row), `rackTotalCost()` (+ each excited row), `rackDollars()`: $100 = 0.85 of the block minus the firmware's own load (`kRkIdle`); shown in the header (`$N 4V OCT-1`, green <= 80, yellow <= 100, red past), on the selected module's line, at each item of the add menu. Nothing is refused. ECO (32 kHz) has its own column: cheaper. **The variants** (2026-12-12, the owner: "vérifie que les variantes des modules ne coûtent pas trop cher, si c'est le cas, optimise les"): `kRkVar[]` = each measured variant's cost against its default (filter / saturation types, reverb quality / stereo, chorus / spectral / Repeat / Glitch / Erosion modes, delay ping-pong; `gen_script.py`'s and `parse.py`'s `VARIANTS`), added by `rackSlotCost()`. **Plaits' AUX is no longer rendered** (`engine/modules/mi_osc.cpp` passes no aux; each melodic engine skips it when null, GrvEP-fusion in `engine/mi/plaits/dsp/engine*/`): measured per voice PhDist -61 %, VA -58 %, Grain -50 %, PNoise -44 %, Chip -39 %, VAVcf -34 %, Terrn -33 %; the output is identical bit for bit (PNoise: another draw of the same noise). **The costs are measured on the board**: `src/rack_prices.inc`, generated by `tools/rack_cost/parse.py BOARD.log BOARD_ECO.log` from `tools/hw_test.py tools/rack_cost/mesure.txt` / `mesure_eco.txt` (made by `gen_script.py`: each module in row 1 after a saw and in row M, 4 keys held, the bridge's `load`; every OSC wave); **rerun after a DSP change**. The runner's `load` = the render's PC cost (noisy, only for checking the scripts), verb `rackclear`, metrics `rackprice`, `rackselprice` (board: `rackprice`). **A row without a source plays** (`rack_graph.cpp`, GrvEP-fusion): a branch with an audio module and no source gets an **exciter** (`src/grv_exciter.h`, GrvEP's module id 122 registered in RACK's engine, node `RN_EXCITE` / `RN_EXCITE2`: at the gate a click (12000) + a noise burst of 12 ms, under it a steady noise 20000), and its filters follow the key (the note into the cutoff, 72 / 96). For that, **the vendored SVF now applies a steady modulation** (`synth_modules.cpp`, GrvEP-fusion: its `!moving` path ignored `mc[0]`; the friend's upstream has the same bug, tell him): a filter envelope with sustain or a held modulation now acts on the cutoff. A row of modulators only stays silent. Test `sim_hwv2/73_rack_ligne_sans_source`.
`rackPotLive()` gives the catch (LIER: none). The first board keeps its B1-B4 / P2 target. **An OSC's Op** (`MP_OC_COMB`, a
GrvEP-fusion parameter in `rack.c` / `rack_graph.cpp`): Mul = the sources before it in its row times it (`T_MULT_V`), Add the old sum;
an OSC added after a source starts on Mul, the factory racks keep Add. Test `sim_hwv2/53_rack_ergonomie`.
The lower half of the screen draws the selected module with his `ui_graphs.c` (shims in
`ritual/README.md`). A branch's heavy FX gets `PARA_ENV_VOICE` (`rackNormalizeParaEnv()`): with his
default shared envelope after it, a delay's echo stopped at key release. A modulator can aim at another
(LFO Rate / Depth, ENV / EG Depth): a marked GrvEP-fusion change in `rack_graph.cpp` (`ritual/README.md`).
The RACK engine is rendered while a key is held, 4 s after (`kRackTailMs`) and then as long as its output is
not silent (`kRackQuiet` / `kRackQuietMs`; no 60 s cap since 2026-12-15, the owner: "au bout d'un moment, le mode rack s'interrompt": a Delay at Fb >= 1 loops on purpose): a fixed 4 s cut a long delay's echoes dead and froze them
in the line until the next note (test `40_rack_delay_queue`). Test `16_rack` (level, chord, insert/delete, OLED goldens).

## Sample playback from SD (keys, preview, MODE_DJ) — the engine's own streaming sampler

**The cooked drums are in the flash** (2026-12-10, the owner: "utilise pcmcache pour la batterie précalculée"): the 10 drum sounds
(kick, tom, snare, clap, hats, the 4 FX drums; 208 KB) were cooked at each boot to the card's `/grvsmp/*.smp` and read whole into
the Pads heap. `cookAndLoadDrumSamples()` still cooks them at each boot (the engine's code makes their sound), compares each with the
`pcmcache` partition's copy (`GrvEP_16MB.csv`, 9.9 MB, unused since AMY; a set per boot rate: 44.1 kHz at 0, ECO's 32 kHz at 1 MB; a
4 KB directory `DrumFlashDir` "GRVDRM01" with each file's offset / size / FNV-1a), writes the flash only where it differs (after a
firmware that changes a drum), maps the set (`esp_partition_mmap`, no RAM) and hands each file to `SampleBank::load_mapped()`
(GrvEP-fusion: a resident sample on the caller's memory, never freed). No partition / a write failed: that drum is a PSRAM copy
(the simulator always: no partition). The Pads heap went 784 -> 576 KB (the samples keep the same room) and `kArenaKeep` 96 -> 304 KB:
the 208 KB are free PSRAM. Boot line `[DRUMS] N kept in the flash, M written, K in PSRAM; X KB mapped`. The drums need no card now.

The sample keys (MODE_SAMPLE/SS2), the browser preview and MODE_DJ's deck all play through
the vendored engine's SampleBank + Pads (same engine instance as the drums), see the
"SD streaming" section at the end of `src/audio_engine.cpp`:
- A WAV/MP3 is converted **once, on the board** into the engine's `.smp` format
  (`src/smp_import.*`), cached in `/grvsmp/cache/<hash>.smp` and reused while the source
  keeps its size. Upstream's ESP32 app has no such import (it expects `.smp` cooked on a PC);
  ours mirrors its simulator's convert-on-first-use. `.smp` is mono 16-bit: ~5.3 MB per minute. A WAV above 50 kHz
  is halved once or twice on the way (`SmpImporter::halve()`, a half-band low-pass; since 2026-11-21: stored at 96 kHz,
  a key's head took 20 KB and a voice read the card 2.2x faster than real time); a cache above 50 kHz is converted again.
- The converter also appends one peak byte per 4 KB block after the audio (flagged "PK" in the
  header's GRV1 tag; older caches simply lack it): STONE and GRANU zoom their waveform on the
  edited window from it (`audioStoneViewWave()`/`audioGranular2ViewWave()`). Their window is
  edited in time like MODE_DJ's deck (`sampleWinEdit()` in `main.cpp`: steps sized from the
  window, joystick X travels, 10 ms minimum). Known limit: only the file's start (and the
  header's slice marks) are preloaded, so a window far into a long file starts one card read
  late (~20-40 ms) — removing it needs runtime heads in the vendored `SampleBank`.
- **A song past ~190 s failed to convert (2026-12-03**, the owner: "les samples sont visibles mais je n'arrive à en lire aucun", a card of
  whole MP3s): the converter's per-block peaks grew x2 and the 8 KB growth was refused (the PSRAM is short), reported as KEY_ERR_IO.
  `SmpImporter::flushBlock()` now keeps them coarser instead (`peakStride_`: a peak for 2, 4... blocks; no PK tag, so no zoomed view for that
  file) and logs `smp: ... coarser (no zoom)`; a real write failure logs `smp: ... write failed at block N`. Measured on HWV2: a conversion runs
  at ~1x real time (a 4:47 MP3 in ~5 min; 2.4x on HWV1): a whole song is playable only minutes after its first load. The board bridge's
  `fsize PATH`, metrics `stonestate` (0 none 1 loading 2 ready 3 failed, x1000 + err) and `stonedec` (seconds converted).
- **Windows and loops (2026-11-18)**: a window loop (STONE LOOP, GRANU / BREAK LOP, both directions) wraps through a
  10 ms crossfade (`smpLoopXfade()`; the Sampler's `calc_xfade()`, a marked GrvEP-fusion change that also covers reversed
  loops and a window moved live), its edges' blocks prefetched (`desired_blocks`); before, a click at every turn. The
  frames where users start playing (STONE's window start, GRANU / BREAK's slice edges) stay in memory as **runtime marks**
  (`smpSetMarks()` -> loader `syncMarks()` -> `SampleBank::set_marks()`, applied 150 ms after the last change, a set in
  use replaced only once no stream plays the sample): a start far into a file no longer waits for a card read. The zoomed
  waveform reads the real frames of a view shorter than 128 blocks (`fineViewStep()` on the loader task) instead of the
  block peaks, off screen (the owner: no visible refinement): half a view of margin on each side, columns on a grid
  of the file (`binW`), the uncovered edges read first, the picture swapped whole (two buffers); the screen always
  draws the last folded view where it covers (`fineRemap()`), so a nudge or a zoom in changes no pixel. `[SMP] n underruns` on the serial port each second there was a sampler miss.
  Test `44_sample_boucle` (the runner's `jump` metric: the largest |second difference|, a click).
- **A window moved under a held note (STONE, 2026-11-18)**: the playhead that leaves it jumps through a 10 ms crossfade
  from the old position, which plays on alone while the new one's data is read and keeps its blocks wanted
  (`StreamSnap::aux`); a window landing the playhead inside the loop's crossfade jumps too (before: a 64-sample fade from
  a frozen value, a click, then a gap). Marks asked while the sample plays are added after the published ones
  (`mark_extra`) and the set read again at rest. The zoomed view is read once it has stayed 150 ms, one block a pass while
  a pad sounds (`kFineSettleMs`): a window turned under a note asked 60-130 card reads at each step. All marked
  GrvEP-fusion in `sampler_modules.cpp` / `sample_bank.cpp` / `stream.h`. The runner's `sdlatency` makes the simulated
  card as slow as the board's, `underruns` counts the sampler's misses. Test `47_stone_portion_live`.
- **Several samples at once (SAMPS, 2026-11-19)**: the Pads heap holds the 90 ms start heads of ~10 streamed samples (the 8
  voices' rings and the drums take most of it). A start without its head now waits for its first block at the start
  (`swait_`, 100 ms at most) instead of running on silent (its attack was lost); a streamed sample's end head (reverse
  starts) is taken only while 64 KB more than the reserve are free (`kTailSpare`). Both marked GrvEP-fusion. Known limit:
  the Pads engine has 8 voices for the drums and every sample: a 9th sound steals the oldest. Test `48_samps_simultanes`.
  Since 2026-12-08 such a start also waits for the block after its first (`next_ready()`, GrvEP-fusion): 8 starts at once queued the
  second blocks behind the others' first, the playhead reached frame ~2046 first (1-4 underruns, the test failed most runs).
- **One loader task** (`smpLoaderTask`) does all of the sampler's SD work: conversions and
  `SampleBank::pump()`. Keep `SampleBank::load()/unload()` on that task too (upstream calls them
  from its card task, never concurrently with `pump()`).
- **A failed load is tried again by the loader itself** (2026-12-27, the owner: "par moment, je n'arrive plus du tout à charger le moindre
  sample"; board not connected, cause not seen): `scanSources()` puts a source FAILED with KEY_ERR_IO / ALLOC back to WAIT 1.5 s later,
  4 times (`kSmpRetries`), after closing the streams' open files (`g_smpRetryClose` -> `g_sdStorage.closeAll()`: the card's descriptors,
  `SD_MAX_FILES` 14, are shared by the 8 streams, a conversion and the recorders: a REC loop opens up to 10); only SAMPL asked again before.
  `kMaxSources` = the keys + 12 (was + 4: the 32 keys filled, DRUMS's 8 sample drums, SLICER / GRANU / DJ / STONE / the preview filled the
  table, every later load got no source; logged `smp: no free source`). Runner / bridge metric `smpretries`; test
  `sim_hwv2/143_chargement_relance`. To ask the owner: the message SAMPL shows when it happens (EN ATTENTE, ERREUR: CARTE SD / MEMOIRE /
  TROP DE FICHIERS).
- **Many files at once** (a folder on the 32 keys, an FM1 SD kit), fixed 2026-11-13 after the board loaded 6 of 32:
  one conversion at a time (claiming a second one used to abort the first and leave it stuck: `needConv`), up to 4
  cached files claimed a pass, the storage keeping 4 files open (`kOpenMax`) and the firmware 10 (`SD_MAX_FILES`; with
  5, files were refused "unreadable"), a key's head 90 ms (`kKeyHeadMs`), and two marked GrvEP-fusion changes in
  `SampleBank`: heads keep 48 KB of the Pads heap free (`kHeadReserve`), and past that a sample streams from its start
  (one card read late) instead of failing. Board: 32 keys of a 156-file folder ready in ~5.6 s, cached; ~0.5 s a file
  more the first time (conversion). The simulator's Pads heap is the board's (576 KB since 2026-12-10). Test `35_samples_dossier`.
- **One failed card read locked a file until a restart** (2027-01-02, the owner: "si je reset le synthé, le sample peut être chargé"):
  `SampleBank`'s J_HEAD left `pending` above 0 on a failure, so `can_unload()` refused for good: neither read again nor freed (GrvEP-fusion
  fix; the friend's upstream has it too, tell him). Also: no 4 KB of internal RAM for the read buffer = read a sector at a time (every read
  failed). Runner `readfail N [SKIP]`; test `sim_hwv2/157_lecture_carte_ratee`.
- Small `GrvEP-fusion` additions in `engine/modules/sampler_modules.*` (live tune/direction on a
  sounding pad, `PadBlob.reverse`), `SampleBank::kMaxSamples` 32→64, and in `sample_bank.cpp` the head reserve and
  the streaming fallback (above) — marked in the source.
- Measured on the board (2026-10-28): converting is ~2.4x real time for an MP3 (a 2:22 track
  takes ~60 s: 2/3 Helix decoding on core 0 next to the audio render, 1/3 SD writes), once per
  file; a cached file loads in ~1 s. SD writes fail at random a few times per long conversion and
  FatFs then fails every later call on that FILE — `flushBlock()` reopens the file to retry.
- Every `fopen` needs a small internal-RAM lock and aborts when there is none: with AMY the
  internal heap after boot was down to ~10 KB (2.6 KB before three function-static 6 KB
  `GraphDesc`s moved to one PSRAM scratch, `scratchGraph()`); ~78 KB since AMY's removal. The
  Helix MP3 decoder's ~8.6 KB of small allocations are pushed to PSRAM
  (`heap_caps_malloc_extmem_enable()` around `MP3InitDecoder()`). The PSRAM is small: the pads
  heap gets 576 KB since 2026-12-10 (784 before: the cooked drums left it for the flash) (see "RAM is tight" below for the reserve).
- **The engine's command queue is single-producer and only `ENGINE_CMD_RING=32` deep; a full
  queue drops commands silently.** This facade is called from both `loop()` and main.cpp's
  `audioHandlerTask`, so every post to the Pads engine goes through `padsSetBlob()`/
  `padsSetParam()` (a mutex) — and never burst dozens of commands at once (e.g. only stop the
  pads that `pads_playing()` says are sounding).

## The FX grid (4x4, 2026-11-16)

`fxList[]` (main.cpp) holds 16 FX, in the grid's column-major order, and `audio_engine.cpp`'s `kFxIdxToStage[]`
follows it: FILT DRIVE REVERB CHORUS | FLANGER DELAY EQ PHASER | CRUSH TAPE TREMOLO RINGMOD | COMPRESS SLICER DUCK RESO.
RES / RESECHO became DELAY's types (CLEAN / TAPE / RESO; PING PONG since 2026-12-09: the engine's mono delay reads its one line
at T for the left and 2T for the right, fed back at fb^2, a GrvEP-fusion change in `fx_modules.cpp`; a time past 500 ms halved; test
`sim_hwv2/54_delay_pingpong`, the runner's `dlytyp`), REP DRIVE's FOLD, BITCRS a real crusher (CRUSH). DRIVE
normalises its input by its peak and matches its output's RMS to the input's (it added +15 dB). TAPE, TREMOLO, SLICER,
DUCK and CRUSH are hand-written in "Master FX chain, part 3"; the synced ones read a bar position the audio thread
advances (`audioFxClock(bpm)`) and re-aligns on the shared clock's steps (`audioFxStepSync()`). An enum parameter's
popup shows its name (`fxEnumName()`). RACK's octave is JY while its FX menu is open. Test `38_fx_grille`. The FM-1
firmwares' FX (Sloop, Felucca) are GPL-3.0: design references only.
**FX Punch** (B3 held, the 4x4 punch grid `kPunchFx[]`; LP / HP SWEEP open over half a bar since 2026-12-01: "2 fois plus rapide"): several cells held at once combine (2026-11-24, the owner:
"combiner plusieurs FX punch en même temps"). The looper kinds are one request (`fxPunchLooperUpdate()` ->
`audioPunchSet(loopSec, rate, tapeSec)`, applied by the audio task at a block's start): the newest LOOP / STUTTER held is the
loop (another length pressed under it keeps its start: a roll), REVERSE x-1, HALFSPD x0.5, TAPESTOP slows it to a stop;
without a loop they read the live history. Two kinds on one fxList[] slot (LP / HP SWEEP, PHONE on FILT): the newest
plays, the other comes back at its release (`fxPunchNewestOnSlot()`). The crusher (BITCRUSH / ALIAS) runs after the looper since 2026-11-26 (`applyPunchCrush()`
after `applyPunchLoop()`: a held loop replayed the uncrushed history). Same for a filter punch (LP / HP SWEEP, PHONE) over a loop since 2026-11-30: FILT then runs after the looper
(`audioPunchFilt()`, `filtChunk()`, `g_filtPostBlk`). The master volume at OFF gates the output itself, FX tails included
(`audioSetOutputOpen()`, `applyOutputGate()` after the limiter; test `sim_hwv2/07_volume_off`).
HWV2's level: the codec's outputs at their +4.5 dB max (`HWV2_OUT1_DB` 4) and +10 dB digital before the limiter (`HWV2_DIGITAL_DB`,
`g_outBoost`; the limiter also holds any peak above 0.98 at once); the simulator starts at 0 dB (its runner's `outboost DB`,
test `sim_hwv2/08_volume_boost`), so the level tests keep their figures. Test `65_punch_combine` (`punchmode`, `punchrate`,
`punchloopms`, `filttype`, the sim's `fine`).

## The FX library: F3's 16 cells picked among every FX (2026-12-19)

The owner: "supprimer le FX wobble, au profit d'un FX Rand [...] une généricité des FX, que ce soit via le menu F3 ou les modules de rack,
que tous les FX soient simplement des modules paramétrables, et qu'on puisse avoir une liste plus longue que 16 FX [...] un mode où on peut
choisir les 16 modules qu'on met dans le menu FX de F3" (picked: RAND an offset per hit, the punch's WOBBLE cell = RAND, both ways at once).
- **`fxList[]` is a library** (`FX_COUNT` 23): the 16 old FX, **RAND** (16, `FX_RAND`), then RACK's FX modules (`FX_LIB0` 17: SPECTRAL,
  ENSEMBLE, HADAMARD, REPEAT = GL, EROSION, GLITCH = GX; `kLibFx[]`: the module and the 4 MP_ values K1-K4 edit, kept as 0..1 of their
  range, `g_libSlot[]`, `fxLibInit()`, `fxLibFormat()`). F3's grid shows `g_set.fxGrid[16]` (`fxAt(cell)`: its library index; factory
  = the old grid with RAND in RESO's cell; RESO stays in the library). A library FX on the master: audio_engine.cpp's `ST_LIB0..7` stages,
  `audioLibFxSet(k, rackType, v, nv, on)`: the module made at its ON on the shared arena (REPEAT ~176 KB, GLITCH 33, HADAMARD 21,
  SPECTRAL 16, the others ~1: "FX REFUSE / MEMOIRE PLEINE" when it does not fit) and **freed at its OFF** (board 2026-12-19: kept, a
  REPEAT left RACK no room to load its graph; `g_libFxBusy` around `applyMasterFx()`: the OFF waits for the block's end; metric `arenafree`,
  the arena's largest block in KB; at an ECO switch an FX that is on keeps its module made at the old rate), its params from rack_graph.cpp's `rack_fx_node()`
  (GrvEP-fusion export), a `Transport` from the master's clock (`g_fxStepPh`). `kFxOrderMax` 32; projects keep the first 16 under their
  old names and the rest in "pjFxAct2" / "pjFxPar2" / "fxOrder2".
- **RAND**: Prob / Ampl. At each hit of DRUMS (`dxHit()`), MPC (its cymbals) and each note of FM1 / DX7 (`fxRandFm()` in `fmNoteOn()`;
  a chord within 40 ms = one draw), with the chance Prob each of the sound's K1-K4 moves by up to +-Ampl for that note only (drums: pitch
  +-12 st, length x2^+-1.5, level +-50 %; FM1 / DX7: the knobs sent for the note, `audioFeKnobsPlay()`, `g_dxPlay[]`), the set value
  kept. The punch's RAND cell (WOBBLE's) holds it on. Off in HP / PARAM. Metric `randhits`.
- **MODE_FXLIB ("FX", AUTRE tab, `src/modes/fxlib.inc`)**: the 16 cells (a key picks one, encoder A / JX too), encoder B / JY the FX it
  holds (an FX already in another cell swaps with it, `flSet()`), B1 USINE (twice), B2 ESSAYER (F3's grid), B3 ECOUTER the cell's FX on
  / off. Metrics `flcell`, `flfx`, `fxcount`, `flask`, `fxgridN`.
- **RACK has the master's own FX**: TP (Tape), SL (Slicer), DK (Duck), CR (Crush), EFFET family, always shared, no modulation target
  yet: GrvEP's modules `src/grv_master_fx.h` (ids 124..127, registered in RACK's engine; the master chain's DSP copied; SLICER / DUCK on
  RACK's transport, free-running at its tempo when stopped), `MOD_TAPE..MOD_CRUSH` appended in rack.h (rack.c's `tp_mp` / `sl_mp` /
  `dk_mp` / `cr_mp`), rack_graph.cpp's `fx_type()` / `fx_params()` (GrvEP-fusion); prices from `kFxCostUs` (not measured in RACK: rerun
  `tools/rack_cost/`, which lists them). Test `sim_hwv2/97_rack_fx_master`.
- Tests `sim_hwv2/96_fx_bibliotheque` (the grid, the mode, RAND in DRUMS / FM1 / DX7 / the punch, each library FX on the master).

## F3's cells = RACK's modules (2026-12-23)

The owner: "je ne retrouve pas la saturation dans les FX, et le drive dans les rack, harmonise tous les modules, tous les modules de rack
doivent pouvoir se retrouver en FX et inversement [...] la même manière d'être réglés [...] un système de page dans le menu F3 via B1-3",
"mettre 2 fois le même FX dans la grille [...] avec des paramètres potentiellement différents" (picked: everything modules, B3 = reset,
RAND in RACK too). Replaces the section above's split between the old FX and the library.
- **A cell is an instance of a RACK module** (main.cpp's block after `fxSys[]`): `g_fxCell[16]` (PSRAM_TABLE: `lib`, `page`, a
  `rack_slot_t s` holding its values in the rack's units), the library `kFxLib[]` (26: indices 0..22 the old library's, so
  `g_set.fxGrid` keeps its meaning, + SAT, GAIN, CAB; FILT = MOD_FILTER, DRIVE = MOD_DRIVE, RAND = MOD_RANDHIT, RESO = MOD_COMB...).
  `fxList[16]` (PSRAM_TABLE) mirrors each cell's page shown: names from `rack_mparam_label()`, `params[k]` = 0..1 of the value's range
  (an enum's index / (n - 1)), min 0 max 1, so the pots, popups and the modes' FX hooks are unchanged (`fxCellLoadPage()` /
  `fxCellStore()`, `fxLibFormat()` the rack's text, `fxCellName()` FILT as its type). The same module in two cells = two instances.
- **The sound**: `audioLibFxSet(cell, rackType, v, nv, on)` makes the cell's module on the shared arena (`rack_fx_node_mono()`, GrvEP-fusion
  in rack_graph.cpp: FILTER / SAT / COMB as an L / R pair; else `rack_fx_node()` stereo; CAB its IR by set_blob), freed at its OFF, made
  again when its type or the rate changes (`LibFx::sr`). Stages `ST_LIB0..+15`; the chain's entries: 0..16 a built-in FX, 32 + c a cell
  (`fxOrderStage()`).
- **The built-in FX stay** as `fxSys[17]` (the old 16 + RAND; `applyFxSys()`, `fxSysToggle()`) for the punch, R1-R3's macros, EXP, MPC's
  FILTRE, the BPM resync; never in F3's grid.
- **DRIVE in RACK**: `MOD_DRIVE` ("DV", EFFET family, shared), GrvEP's module `src/grv_drive.h` (`T_GRV_DRIVE` 118: the master's
  **Redone on 2026-12-24** (the owner: "je ne veux pas de paramètre de Lvl, je veux que le volume soit à peu près constant [...] le son
  original quand le Drv est à 0.0 [...] les différents types de saturation manquent de caractère et de profondeur, inspire-toi d'autres
  projets"): no Lvl (`MP_DV_TYPE / DRIVE / TONE`, rack.c's `dv_mp`), six types after the published analyses of classic circuits (GrvEP's
  own code): OVRD Tube Screamer, DIST RAT (gain x2..x800, GBW, rails, slew, hard diodes), FUZZ Big Muff (two stages, mid scoop), FOLD,
  TUBE (two triode stages, the grid's bias shift), TAPE (pre / de-emphasis, head bump). The voicing runs at **x2** (Kaiser halfbands, 15
  taps; the dry delayed alike), the input over its slow peak (1.5 s), the output matched to the input's weighted loudness on the mid (L +
  R); **Drv 0 copies the input**, the first tenth of the knob crossfades. The old version's gain floor (0.02) left a quiet input up to
  +8 dB louder: 1e-4 now. **Board cost: ~320 us a 64-frame block on the master (0.22; the old 0.08)**, `kFxCostUs[1]` 320, its price
  2200 / 1600: under an FM1 chord at load 0.55, F3's budget (0.85) may refuse it. What did not help (measured): the loop in IRAM (+5.3 KB),
  the reciprocal's bit trick; what did: by chunks of 16 on the stack, both channels in one loop, a polynomial soft clip (no division).
  Test `sim_hwv2/111_drive_caractere` (six types, Drv 0, volume 30 %).
  `driveShape()` OVRD / DIST / FUZZ / FOLD, peak normalisation, the weighted loudness match, the tone low-pass), registered in RACK's and
  the FX's registries. **RAND in RACK**: `MOD_RANDHIT` ("RH", MODUL family, no audio): `fxRandSource()` = the punch's RAND, else the first
  RAND cell on, else the current rack's RH. Prices: `rack_prices.inc` (estimated, rerun `tools/rack_cost/`).
- **F3's B1-B3** (HWV2, `hwv2ModeBtn()` first, on `fxSelected`): B1 the next page (`fxCellPages()`: 4 values a page, a filter's envelope
  left out), B2 the cell's LFO (`overlayFxEnterAutomation()`; there B2 RETOUR), B3 its factory values (`fxCellReset()`). The LFO slots
  aim at a module value (`destB` = rack.c's index; `fxModFirstParam()` / `fxModStepParam()`: continuous values only).
- MODE_FXLIB: no swap any more (`flSet()`: the cell off, its new module at its factory values).
- Projects: "fxCells" (`g_fxCell`), `pjFxOn`, `pjFxOrd` / `pjFxOrdN`, "gModSlots3"; an older project's FX entries are skipped.
- Lost with the old FX: DELAY's TAPE / RESO types, REVERB's Live / Xover.
- **RACK's Delay on the tempo** (same day, the owner: "la synchro au BPM au module Delay, mais toujours avec la possibilité de régler
  manuellement le temps"): its **Sync** (`MP_DL_SYNC`, appended: Off / 1/32 .. 1/2, `rack_delay_sync_units()` in 96ths of a beat; engine
  `DLY_SYNC`, GrvEP-fusion in `fx_modules.*`: the time from the transport's tempo at each block, the line's 1 s its limit, a tempo change
  carried by the tape glide, ~2 s for +500 ms), shown right after Time (`rackMpOrder()`: Time Sync Fb Mix / Pong on page 2, in RACK and
  F3); synced, Time holds the time played (`dlSyncPin()`, again at each BPM change in `loop()`), a Time moved by hand turns the Sync off
  from there (`dlSyncEdited()`: RACK's K1-K4, `fxCellStore()`, the runner's `fxparam` / `rackval`). Runner metric `rackvCODEp`; test
  `sim_hwv2/118_delay_sync`.
- Runner: `fx NAME on` puts a module not in the grid into cell 16 (its module only, `g_set.fxGrid` untouched); `fxparam NAME P V` and
  `fxvNAMEp` use rack.c's order and units (FILT 0 Typ 1 Cut 2 Res; DELAY 0 Time 1 Fb 2 Mix 3 Pong; DRIVE 0 Typ 1 Drv 2 Tone 3 Lvl;
  REVERB 0 Mix); `fxorder` names a built-in one `#NAME`; metric `fxpage`. Test `sim_hwv2/117_fx_modules`.

## The modes are RACK modules (2026-12-19)

The owner: "une philosophie modulaire, où les modes sont des modules, on garderait la possibilité d'accéder aux FM1, DX7, DRUMS, MPC....
via leurs interfaces dédiées, mais il serait possible de les placer comme de simple module, et d'accéder à leurs interfaces via le mode
RACK, via le bouton F4" (picked: the module IS the mode, one instance; RACK's keys play the note modes placed; back as from GEST).
- RACK's 5th family **MODES** (yellow, `kRackFamModes[]`): M1 FM1, M7 DX7, MD DRUMS, MP MPC, MR SIREN (`MOD_MFM1..MOD_MSIREN` appended
  in rack.h, `md_mp`: Lvl 0..2; always shared; `rack_is_mode_module()`). Each is GrvEP's engine module `grv::ModeIn`
  (`src/grv_mode_in.h`, id 119, registered in RACK's engine) reading `g_grvModeIn[bus]`: bus 0 FM1 (Felucca part 0), 1 DX7, 2 the
  DRUMS bus (the Pads engine + METAL + MACHINE: DRUMS and MPC share it, the second placed reads nothing; **the Pads' sample keys of
  SAMPS / MICRO go with it**), 3 SIREN. rack_graph.cpp (GrvEP-fusion): the node in `shared()` like FM1SRC / IN; **a row M holding
  only such a source (FM1SRC, IN, a mode) is built now** (it was skipped without an audio module or a cable).
- audio_engine.cpp: `audioRackApply()` sets `g_rackRoute` (a bit per bus placed and not cut, `audioRackRoute()`), the rack renders
  continuously while it is set; after `feFinish()` each routed bus is copied into `g_grvModeIn` x 1 / (RACK's output gain), so a mode
  in an empty rack sounds as in the master (FM1 -1.2 dB, DRUMS within 2 dB), and zeroed in the master's mix (its MASTER track then
  shows nothing: the rack's does).
- **F4 on a mode module opens the mode** (`rackF4()`: GEST's drill, `gestDrillBack` = MODE_RACK, DX7 through `gestDrillFm` 1); B1 held
  or encoder B pushed come back (MPC and SIREN added to both lists). F4 elsewhere: a banner. RACK's octave is BEAT's OCTAVE line now
  (`rackOctave` unused on HWV2).
- RACK's keys / sequencer / chords / MIDI play the note modes placed too (`rkNoteOn()` / `rkNoteOff()`: `fmNoteOn()` on track 0 / 1
  when M1 / M7 are in the rack); DRUMS / MPC / SIREN play by their own sequencers on the shared clock.
- Prices: 300 in rack.c's table, `rack_prices.inc` 40 / 30 (the mode's own sound costs what it cost in the master: not counted again).
- The menu's six tabs are four letters each (`kShort[]` in `rackDrawMenu()`: SRC FILT MOD FX MODE PRST).
- **DRUMS / MPC played and set in RACK** (2026-12-20, the owner: "dans RACK, je veux pouvoir jouer et régler le module DRUMS et MPC";
  `src/modes/rack_modes.inc`, `rackFocusKind()`): the cursor on an MD / MP module (no menu, no LIER), the keys are its pads (the COLS
  layout: DRUMS's 16 drums from the bottom-left, `dxHitAlt()`; MPC's `mpKey()`, charleys included, its cymbals sent at the first key),
  B3's pages = the module's Lvl, then the sound pages of the drum last struck (DRUMS: `dxSel`, `dxSndEdit()`; MPC: the pad's press sound,
  `mpEdEdit()`, a cymbal's METAL pages), on screen as its cells; F4's label MODE on a mode module. Test `sim_hwv2/101_rack_drums_mpc`.
  **SIREN too, and their REC** (2026-12-21, the owner: "dans RACK, le module SIREN ne fonctionne pas, je n'arrive pas à rec des notes joué
  du modul drums"): an MR module focused = SIREN's 16 pads (`srPadPress()`: gate held, its FX sent once) and its 4 pages (`srEdit()`);
  F2 on a focused module = that mode's own REC (`rfRecToggle()`: `dxRec` / `mpRec` / `srRec`, the title "REC"), the hits written on the
  nearest step as in the mode (`dxRecHit()`, `srPadPress()`); the sirens held are released at RACK's exit (`rfExit()`). Test
  `sim_hwv2/102_rack_siren_rec`.
- Runner / bridge `rackcur ROW COL` (the cursor); test `sim_hwv2/98_rack_modes_modules`. Board 2026-12-19: DRUMS on row M 1239 RMS vs 1217
  direct, through a CRUSH, FM1 played by RACK's keys, F4 / back; 0 dropouts, load ~0.6.

## MODE_EXP on HWV2 (2026-12-20)

The owner: "le mode EXP ne produit plus de sons, et je n'aime pas le page 1/2 2/2 via b1". The mute: EXP's P2 picked one of the 35
synth shapes from `pots[1].value`, an unbounded sum on HWV2 (P2 is not a knob there): a shape past the table (HWV2: no P2 shape now,
the index clamped on HWV1). The keys (`kExpHwGroup[]`, grid columns 7..4): ONDE, ARP, GAMME, FX left to right (the bottom key = the
first value; FX toggles); B1 / B2 / B3 = ENVELOPPE / GATE / OCTAVE, each press the next (hwv2ModeBtn()'s EXP case); F1 RESET, F3 FX;
the values under the field (the sidebar did not fit). Its notes reach the engine through `s_noteDirectQueue`, read by the keys' task
every 15 ms of real time: a simulator test of EXP's sound needs `realtime on`. The ONDE keys' wave is sent again at each entry (the engine kept the previous mode's shape; board: EXP at C4 from its entry). K1 is the
cutoff (200 Hz .. 8 kHz) where the knob sits. Metrics `expsel0..7`, `expselfx`; test
`sim_hwv2/100_exp_hwv2`.

## MODE_SIREN — a dub siren (2026-11-27, `src/modes/siren.inc`)

The owner: "un SIREN, qui serait comme un drums, mais avec des FX avec delay et reverb [...] une siren de dub". The sound
is audio_engine.cpp's "SIREN" section: 4 hand-written voices (oscillator, LFO on the pitch, a rise while held, a pitch
drop over the release), then the bus's own feedback delay (half rate, 1 s, its time slewed: tape-like bends; a soft clip
keeps a feedback past 100 % in bounds) and a small Freeverb-like reverb, ~56 KB of PSRAM taken at boot before the arena
(`sirenAlloc()`); bus `MIX_SIREN`; rendered only while a voice sounds or its tail rings (8 s at most, silence ends it); its level 12 dB lower since the same day (the owner: "la siren est trop forte"; their MASTER had its track at -12.5).
Board load: one siren held 0.26 -> 0.50, four 0.59 (0.93 for one before the same day's clean-up of its inner loop: no division,
`fminf` / libm or double a sample).
The UI posts `audioSirenSet(voice, params, gate, trigger)`, `audioSirenJoy()`, `audioSirenFx()`. The mode is DRUMS's layout
(16 pads on rows 0-1 held = gate — row 1 was the mutes until 2026-11-27, the owner: "16 siren" —, rows 2-3 steps, 8 patterns `SrMem` in PSRAM, `srStepTick()` in the shared step
block, `srLoopTick()`), P2 = the page (SON / LFO / ENV / DUB), the joystick alone bends / speeds the LFOs. Test `72_siren`
(`sirenvoices`, `sirenpat`, `sirensteps`, `sirenpage`, `sirenpad`, `sirenrec`).
**HWV2's buttons (2026-12-22**, the owner: "F4 pour PAD 1-8 / 9-16, et B1-3 comme dans FM1 / DX7"): F4 = pads 1-8 / 9-16 (`hwv2Page()` bit 2;
HWV1's B4 keeps `srQueue`), B1 / B2 the previous / next pattern, B3 the clear popup (FM1's `hwv2ModeBtn()` block, `fm1ClearSi` 7), encoder B
turned = the steps' page 1-8 / 9-16. Test `sim_hwv2/106_siren_boutons`.
**64 steps, B1 the steps' page (2026-12-26**, the owner: "régler les step jusqu'à 64, pouvoir passer des 1-8 step > 9-16 ..., via B1,
comme dans DRUMS"): `SR_STEPS` 64 (a project saved before skips SIREN's `srMem`: its size changed), `plen` 8 / 16 / 32 / 64
(`srLenChange()` x2 copies / /2 hides, BEAT's PAS 8..64); the position counts the shared clock's bars (`srPosAt(seqAbsStep())`, `srOrg`
at a queued pattern's start); **B1 = the page of 8 steps** (`srSPg`, `srSPgNext()`, hidden at 8; the keys and LEDs `srSPg * 8 +`), **B2 = the
sound's page** (SON LFO ENV DUB), B3 the clear popup (`srModeBtn()` in siren.inc), **encoder B = the patterns** (`hwv2PatSi()` 7; its old
steps' case went; pushed SUPPRIMER). Screen: the page's 8 steps big, the whole pattern small under it (the page framed). Runner metrics
`sirenspg`, `sirenlen`, `sirenstep`; tests `sim_hwv2/106_siren_boutons`, `23_seq_8pas`, `tests/sim/72_siren` (HWV2: `enc B 1`).
**PROF on half semitones (2026-12-27**, the owner: "le paramètre de PROF en DEMI, je veux arrondir aux 0.5, de manière à avoir des notes
cohérentes entres elles"): `srEdit()`'s case 5 keeps the turn fine in a raw value (per pad) and sets `lfoDepth` to its nearest 0.5; SIFFLE's
factory 0.6 is 0.5. Metric `sirendepth` (x 100); test `sim_hwv2/141_siren_prof_demi`.

## F4 held = the factory sounds (2026-12-26)

The owner: "Dans SIREN, et dans les autres modes où c'est nécessaire, un appuie sur F4 permet de reset les éléments modifiés" (picked:
DRUMS's KIT D'USINE way, the whole mode's sounds; SIREN, SERUM, FM1 / DX7, MPC / MPC2, RACK). main.cpp: `s_rsAsk` (after
`bigPopupShow()`), `rsPoll()` from `loop()` (HWV2; F4 = `g_physHeld[3]` 1 s untouched, no overlay / panel / clear popup: asked, F4's
release then does nothing), `rsWhat()` (each mode's question, nullptr = none: an FM1 kit, RACK's menu / LIER) and `rsDo()` at the end
of main.cpp: SIREN `srResetPads()` (`srFactory(false)`: the 16 sounds, the patterns kept), SERUM `seLoadPreset(sePreset)`, FM1 / DX7
`feApplySound()` (the instrument loaded again: its K1-K4), MPC / MPC2 `mpResetKit()` (mpc.inc, both instances: the pads, the charleys'
2nd set, the cymbals, then `dxResetKit()`: DRUMS's / DRUMS2's kit, which B3's pages edit), RACK `rack_slot_reset()` on every module +
`audioRackApply()`. While asked: F4 = done, any other button (`handleButton()`), B1-B3 (`hwv2ModeBtn()`), a key (the eat block before
the mode's key hook), an encoder's turn or push cancels and does nothing else; 5 s without an answer, or the mode left: dropped. DRUMS /
DRUMS2 keep their own (`dxResetPoll()`). Runner metrics `rsask`, `sirennote`, `mplevel`, `feknobK`; test `sim_hwv2/135_f4_reglages_usine`.

## MODE_LOOP (2026-12-01)

**LOOP** (`src/modes/loop.inc`, SAMPL tab), **a looper of the input since 2026-12-02** (the owner: "brancher une guitare, de jouer des
notes, de looper ce qu'on vient de jouer, d'ajuster la taille et la vitesse"; the first LOOP, a bar in 16 slices, is
`src/modes/loop_slices_old.inc`, not built, structure/CLEANUP.md 3a4): MICRO's input (input 1 / 2, PGA + digital gain, the monitor
through the master FX, no low-pass) or the output (`audioRecSource(1)`), recorded as MICRO's takes (`/REC/LOOPnnn.wav` + its live
.smp: playable at once). F2: the take (free length, 60 s at most), F2 again: it loops on sample key 0 (`audioKeyWin()`: a window
from a point, or the blob alone live: speed / direction / level on the sounding key, its playhead kept). Overdubs = layers on keys
1-3: armed, recorded from the next turn (`lpTurn()`: the turn's wrap seen in `audioKeyPlayFrac(0)`) for exactly one turn
(`lpPeriod()`), then restarted at each turn (no drift), at the loop's speed over the one they were recorded at (`LpLayer::recRatio`).
Encoders A / B the window, K1 speed (varispeed +-12), K2 level, K3 monitor, K4 gain, B1 REV, B2 undo a layer, B3 erase (twice),
rows: mutes / length /2 x2 speed x1 whole / jumps 0-75 % / held cut, input cut, half speed, reversed. COLS layout, MICRO's buttons.
Tests `76_loop` (HWV1: the output resampled), `sim_hwv2/16_loop` (`loopstate`, `looplayers`, `looplen`, `loopspeed`, `loopsounding`...).
The simulator's `micin` feeds silence once used (the monitor replayed its last block: a 128-frame buzz).

## MODE_DRUMS2 = "DRUMS" — the one drum machine (2026-12-08 / 09, `src/modes/drums2.inc`)

The owner (2026-12-08): "un mode DRUMS2, qui viendra fusionner les 2 modes DRUMS et METAL"; then (2026-12-09) "renommer DRUMS2 en DRUMS,
supprimer définitivement METAL et DRUMS, intégrer ALEA, TRIG et MACHINE dans DRUMS", SIREN kept. **METAL, the old DRUMS (MODE_TRIBE), ALEA,
TRIG and MACHINE are deleted** (their code, menu entries, runner metrics and tests; not listed in CLEANUP: the owner asked "définitivement");
`MODE_DRUMS2` is the SEQNC tab's first item, named "DRUMS" (`mode DRUMS` / `mode DRUMS2` in the runner). The old DRUMS that GEST edits
(MODE_DRUM2, "DRUM2") stays. AppMode / MenuItem lost 5 entries each: the recents key is "recent3", and a project restores its mode by NAME
(`pjModeName`; DRUMS2 / METAL / TRIG / ALEA / MACHN -> DRUMS; a project's TRIBE / METAL... data and DRUMS2's old `DxMem` are skipped: sizes changed).
- **16 drums, one model list each** (`DxMem::model[]`, K4 on the SON page, `dxSetModel()`): 0-7 DRUMS's sounds (`playDrum()`, their pitch /
  decay / level in `dPitch` / `dDecay` / `dLevel`), 8-14 METAL's 7 models (SOPHIE's voice, a `MetalPatch` per drum in `mp[]`, on the METAL
  engine's pads 0..15: `audioMetalHit(pad, ...)`), 15-30 MACHINE's 16 models (`MachinePatch` in `mc[]`, the MACHINE engine's pads 0..15:
  `audioMachineHit()`), 31 SAMPLE. The factory kit: 1-8 METAL's first eight, 9-16 DRUMS's eight (`dxFactoryModel()`). A drum keeps its own
  name while it has its factory model, else its model's. **F4 held 1 s = "KIT D'USINE ?"** (2026-12-10, the owner: "ne pas réussir à
  revenir aux drums originales"), F4 again: the 16 sounds back to the factory kit (`dxResetKit()`: models, patches, pitch / length /
  level, samples, armed alterations, mutes; the patterns kept), anything else cancels; not while a step uses FILL. A lit step tapped
  with another alteration armed takes it (it went off; the same one: off). Tests `sim_hwv2/55_drums_alteration_remplace`, `56_drums_kit_usine`.
  **The factory METAL drums are softened** (2026-12-12, the owner: "à part le kick, la plupart des drums sont un peu désagréables, trop
  piquantes, trop aiguës"): `mtFactoryPatch()` gives every pad but the kick a low-pass by kind (toms ~3.4 kHz, snares / rim / clap
  ~4.3, hats ~5.5, cymbals ~7.8), drive -10, colour x0.88, metal x0.9; their crush kept (it holds samples: less of it made the hats
  brighter). Brightness (the runner's `bright`) 0.40..0.61 -> 0.18..0.37, levels kept. A project saved before keeps its patches (F4 held:
  KIT D'USINE).
  `src/modes/drum_voices.inc` keeps METAL's / MACHINE's tables and editors
  (`mtFactoryPatch` / `mtFmtP` / `mtEditP`, `mcFactoryPatch` / `mcFmtP` / `mcEditP`), B3 their pages (METAL 5, MACHINE 2: SON / TIMBRE).
- **SAMPLE (ALEA's idea)**: a file of the card on one of the sampler's keys 32..39 (`DX_SMP_KEY_BASE`, `DX_SMP_KEYS` 8: 8 sample drums at
  most, `dxSmpKey[]`; the 32 user keys untouched, ALEA's head reserves in audio_engine.cpp kept), drawn at random by ALEA's walk (`dxpTick()`:
  a few entries a `loop()` pass, `alAudioSeconds()` under 5 s, folders "grv" / "." skipped, `DxPick`'s history / folders / dead folders through
  `audioModeMem()`); B3 on a SAMPLE drum = a new draw, F4 + B3 = the one before; at most 3 streamed at once (`dxStreamRoom()`). Its path is in
  `DxMem::path[]` (projects reload it, `dxAfterLoad()`).
- **TRIG's conditions**: a step held + K4 (`DXC_*`, `kDxCondName`: 1:2..4:4 on the pattern's loops, %, FILL = F4 held, PRE, 1ST...; bits 3-7 of
  `st`, `dxCondOk()`). **TRIG's groove**: F4 held + K1 GROOVE (`kDxGrooves`, 11) / K2 DRIFT per pattern; each tick schedules the NEXT step at
  its offset (`dxSchedule()`, two slots tagged by `dxTickN`, fired by `dxLoopTick()`). F4's release after K1 / K2 does not switch the bank.
- From DRUMS2: two banks of 8 on the pad keys (F4 the other), B1 the steps' page (hidden at 8), B2 the pads' 2nd function = the alterations
  (NRM 50% RND DBL, armed per drum; a step held + one: that step's; F4 held + one: mute), a step held + K1-K3 its pitch / length / level,
  encoder B the 8 patterns (1 empty, 2-4 from the factory), F2 held + JY 8..64 steps, the grid of rows of 8, `fm1ClearSi` 10.
  **A step held can no longer stick** (2026-12-27, the owner: "je me suis softlock dans le règlage des paramètres des DRUMS, ça m'affichait
  K1 PAS ..."): a step key's release recomputed its step from the page / length of the moment (B1 or F2 + JY during the hold) or was eaten
  by an overlay, so its `dxHeld` bit stayed and K1-K4 edited that step for good. The press keeps its step per key (`dxKeyStep`), and
  `dxHeldSweep()` (each tick) drops a held step whose key (`dxStepKey`, read in `keyState`) has been up for 500 ms. Test
  `sim_hwv2/142_drums_pas_tenu_bloque` (DRUMS and DRUMS2: drums2.inc is compiled twice).
- **The joystick alone = DRUM2's burst** (2026-12-09, the owner: "un trigger qui répète le drums, en fréquence et en pitch"; `dxJoySet()` /
  `dxJoyBurst()`): the picked drum again and again, JX +-12 semitones, JY 1/4 .. 1/32 on the tempo, not recorded; the automation's joystick
  lanes replay it (runner `dxjoyhits`, `dxjoydiv`).
- MASTER's DRUMS track is DRUMS's (`dxPatStep()`, `dxPatFilled()`); METAL / MACHINE's peak reaches its meter (`g_drumSynPeak`).
- The engines stay in audio_engine.cpp: **METAL** = SOPHIE's metallic FM percussion **ported** from Matt Estela's Sophie for Schwung
  (`src/metal_sophie.inc`, MIT, its notice kept; PIPE / BOOM from digisophie, MIT; Overtone itself is AGPL: design only), "GrvEP:" changes
  marked (voices by quality ECO 3 at half rate / NORMAL 4 / HAUTE 6, a pad hit again takes its own voice `metAllocate(pad)`, the Ring delay
  int16 in PSRAM `metalAlloc()`, `METAL_ENGINE_PADS` 32: POLY's drums on 24..31); **MACHINE** = `src/machine_dsp.inc` (after the idea of
  Overtone's MACHINEDRUM, none of its code: analog 0-7, FM 8-11, physical 12-15, `kMacGain[]`, 6 voices). Both on the DRUMS bus.
Runner metrics `dx*` (`simtDrums2()`: `dxmod`, `dxcond1`, `dxcondskip`, `dxgroove`, `dxdrift`, `dxoff`, `dxsmps`, `dxsmpready`,
`dxdrawing`, `dxhist`, `dxdpitch`, `dxheld`...), verbs `drumsmodel M`, `drumsfile PATH`; tests `sim_hwv2/49_drums2`, `51_drums_fusion`.
- **POLY in DRUMS (2026-12-18**, the owner: "fusionner POLY dans DRUMS, ce sera un mode activable via le menu de F2 qui rajoutera simplement
  une fenêtre B3. On garde l'affichage séquenceur de DRUMS actuel. On peut désactiver le mode poly [...] un drums avec poly activé est
  considéré comme un pattern à part entière, par conséquent, le nombre de step n'a plus de réalité concrète"): a pattern's flag, the BEAT
  panel's 5th line POLY in DRUMS (`bmPolyLine()`, `dxPolyToggle()`: on, each drum starts at the pattern's length, so it plays the same).
  `DxPoly` (its own PSRAM block and `kPj[]` line "dxPoly": older projects keep their DRUMS) = per pattern the flag, each drum's LONGUEUR
  1..16 (the owner, same day: "16 steps max") and BASE (`kDxPyRate[]` 1/32 .. 4 bars). B3's pages: RYTHME first (`dxRyPage()`, `dxSndReal()`: K1 LONGUEUR, K2 BASE, K3
  REMPLISSAGE = `dxPyFill()` (EUCLI's job: one hit a detent, the steps set by hand kept), K4 ALTERATION), then the sound's. The keys /
  screen / LEDs are DRUMS's on the picked drum's length (`dxLen()` = `dxLenOf(dxSel)`, the playhead `dxPlayedOf()`), the header "POLY N".
  The clock: `dxPyAdvance()` (the shared clock read in 1/1024 of a 16th, from `dxStepTick()` and between the 16ths from `dxLoopTick()`;
  the A:B conditions count bars); DRUMS's own groove (F4 + K1) does not apply, BEAT's does; `dxFire()` ignores a POLY pattern (a groove's
  step scheduled before a switch). The pattern's length (BEAT's PAS, F2 held + JY) = "PAR DRUM" (`seqCurLen()` -1). Clear / GEST's copy
  carry the flag. Runner / bridge metrics `dxpoly`, `dxpyrate`, `dxpyhits` (the picked drum's), `dxpystep`; test `sim_hwv2/95_drums_poly`.
  **MODE_POLYR is off the menu** (CLEANUP 3a19).

## MODE_ACOU = "DRUMS2" — DRUMS with acoustic drums (2026-12-22, `src/acoustic_dsp.inc`)

The owner: "un mode DRUMS2, comme DRUMS, mais avec des drums beaucoup plus réalistes que DRUMS qui sonne un peu cheap" (picked: physical
synthesis, a mode of its own). **drums2.inc is compiled twice**: once as DRUMS, once inside `namespace dx2 { #define DX_INST2 ... }` as
DRUMS2 (main.cpp, after the first include; GCC's unused warnings off there): its own `DxMem` / `DxPoly`, 8 patterns, keys, pages, POLY,
conditions, grooves, all of DRUMS. The instance macros `DX_MODE`, `DX_ENG` (0 / 16: the engine's pads), `DX_MLO` (0 / `DX_M_ACOU`: the
models K4 offers), `DX_NAME`, `DX_Q` (`::dx2::`). **Two traps of a second instance**: a function called before its definition binds to
the GLOBAL one when only a global forward declaration exists (every forward declaration has its dx2 twin, main.cpp's dx2 block); a call
with a global class argument (String) is ambiguous by ADL (`DX_Q dxpDone(...)`). Every caller of DRUMS's functions that must reach
DRUMS2 too dispatches on the mode (`seqCurLen()`, `seqLenChange()`, `hwv2PatSi()` 15, `fm1ClearSi` 15, `dxModeBtn()`, `dxPotLive()`,
BEAT's POLY line, the step block's `dx2::dxStepTick()`, `loop()`'s `dx2::dxLoopTick()`); projects `kPj[]` "dx2Mem" / "dx2Poly" / dxCur.
**The ACOUSTIC models** (`DX_M_ACOU` 32 .. +12, `DXS_ACOU`; DRUMS's K4 reaches them too): KICK SNARE RIM TOM CL.HAT OP.HAT PED.HAT
RIDE CRASH TAMB SHAKER COWBELL, a patch in `DxMem::mc[pad]` (a `MachinePatch`: DxMem's size unchanged). Pages (`kAcParamName`): TUNE
DECAY NIVEAU MODELE / TON TIMBRE ATTAQUE PIECE (the room). The engine: modal synthesis, 8 voices on 32 pads (DRUMS 0..15, DRUMS2
16..31): a head = up to 6 decaying sines (circular-membrane ratios, a pitch glide at the strike), a mallet / beater exciter (a band-passed
noise burst + a click), the snare's wires following the head's energy, cymbals = 6 squares at inharmonic ratios + noise through two
band-passes and a two-pole low-pass that darkens as they fade, the hats of one kit choking each other, **its RIDE / CRASH cut by a hat only** (2026-12-22, the owner: "pour être réaliste par rapport à une vraie batterie": any hat of the kit grabs them over 80 ms; a new voice takes the oldest that is not a ride / crash, the governor fades them last, `acCymbal()`), a drummer's-view pan, each hit
varied (+-8 cents, +-11 % level; since the same evening, the owner: "chaque percussions soient légèrement différentes": also the decay +-6 %, the brightness +-10 %, the upper modes +-18 % (where the stick lands), the click and the strike's glide +-15 %, a cymbal's phases), and a small room (4-line FDN, int16 in PSRAM at the first pad set, `acRoomEnsure()`). Rendered in
`renderOthers()` into MACHINE's block (no buffer of its own), the DRUMS bus. The factory kit (`acKitPatch()`): KICK SNARE CL.HAT OP.HAT
TOM 1-3 CRASH / RIM SNARE2 PED.HAT RIDE COWBELL KICK2 TAMB SHAKER; patterns 2-5 rock, funk with ghosts, shuffle on the ride, a tom fill.
Sim (per pad): kick 62 Hz (redone the same evening, the owner: "les KICK [...] peu consistants": it was a 55 Hz sine almost alone, 29 dB under DRUMS's kick in 120-500 Hz, nothing on the speaker; now 6 modes with the shell and a beater thump at 2f, a deeper strike glide, the head driven into harmonics `acSoft(x, 0.45)`, its make-up 2.7: 120-500 Hz 6 dB under DRUMS's, RMS ~1 dB over), toms 131 / 104 / 78, snare ~190 Hz with its wires (centroid 6.7 kHz), hats 5.3-6.8 kHz, ride 3.4 kHz, no clip.
Runner and bridge `padleds` (the 16 keys' LEDs, raw, rows from the top). Runner metrics `d2pat`, `d2sel`, `d2steps`, `d2len`, `d2hits`, `d2model`, `acvoices` (bridge: `d2hits`, `d2pat`, `acvoices`); `mode DRUMS2`
= MODE_ACOU, `accap` (the governor's cap; bridge too). Test `sim_hwv2/114_drums2_acoustique`. **CPU** (board, 2026-12-22): rendered per voice
over the block from a local copy, the model a template constant (`acBlockT<M>`), no float division (`acSoft()`: x - b x|x|), the faded
modes dropped once a block (sim cost 5.3 -> 1.1 % of real time; board 0.83 -> 0.72 at 7-8 voices: a voice ~0.07 of the block, as METAL's);
**ACOUSTIC is in the load governor** (`feVoiceGovern()`, `audioAcouSetCap()`, 2 at least, the quietest voice fades over 15 ms): the factory
patterns at load 0.63-0.70, the cap at 5 on the ride shuffle, 0 dropouts. **A hit's voice is made by its sender** (2026-12-22, the owner: "en qualité normal, SERUM + DRUMS ou DRUMS2 saccade"; board: a hit's setup
took up to 550 us on the audio task, a step's few hits 1.4 ms = two blocks: its ~14 KB of code and libm cold in the flash's cache):
`acPrepare()` in `audioAcouHit()` (the keys' task, loop()) into the hit's slot (`g_acHitV`, PSRAM), the audio task only chokes, picks a
voice and copies it (`acTrigger(const AcVoice&)`): 550 -> ~50 us, the same sound bit for bit. Bridge metric `accost` (its render, us a
32-frame block). **Lightened at 44.1 kHz** (same day, the owner: "allège le son de DRUMS2 à 44,1 kHz"; ECO unchanged): the room at half rate
(`rdiv`, its output interpolated), 4 modes a voice at most (`kAcModesHi`: the weakest by level x length go), and any drum struck
again fades its previous voice over 40 ms (a ride in 8ths stacked a voice of seconds per hit); level within 0.1 dB. Board, the ride
shuffle: ACOUSTIC 200-285 -> 175-225 us a 32-frame block, core 0 31-46 -> 30-39 %, steps 10-50 ms late at worst (60-90 before), 0 dropouts. Tried without gain: the room by spans, a polynomial sine,
the voices in IRAM (+8 KB, core 0 45 -> 40 %). The pads' patches in PSRAM (`g_acPads`, taken at the first
`audioAcouSetPad()`); internal RAM: the 8 voices 2.4 KB, the hits' ring, dx2's own state (~4.5 KB in all).

## MODE_SERUM ("SERUM") — a 4-operator wavetable FM synth for techno (2026-12-22, `src/modes/serum.inc`, `src/serum_dsp.inc`)

The owner: "inspire toi des firmware custom de m wave fm1 afin de me faire un mode serum, afin d'avoir un synthé accédant à des sons
modulaires FM techno" (picked: a new FM engine; no code of the FM-1 firmwares). SYNTH tab after RACK. **The engine** (`serum_dsp.inc`,
in audio_engine.cpp after acoustic_dsp.inc): 6 voices (mono + glide as a patch value), 4 operators each reading a wavetable
(`src/serum_tables.h`, generated by `tools/serum_tables.py`: 8 tables of 256 + 1, a position between two morphs them), 8 algorithms as
routes (`kSeRoute[]` / `kSeMix[]`: one render does them all), op 4's feedback, a TPT SVF LP / BP / HP / OFF after a drive, ENV 1 (amp)
and ENV 2, two LFOs shared by the voices (free or on `g_fxClockBpm`), a matrix of 8 fixed routes; control every 16 samples, the
index and level ramped; uint32 phases; `seExp2()` / `seTan()` instead of libm (in the flash: they cost more than the samples);
`seVoiceRender()` is `SC_HOT`. The patch = 44 floats 0..1 (`src/serum_params.h`, 11 pages of 4), the UI writes `g_sePatch`, notes
through a 32-event ring. Rendered in `renderOthers()` on **MIX_303** (`renderSerum()`: on the audio task's core always, never in audio2's job since 2026-12-22: with it,
SERUM and the drums went to core 0 together under load) (MASTER's track is "SERUM" now; `kMixSeq[3]` -1, its pattern is
SERUM's own). Load governor: `audioSerumSetCap()` (2 at least, the quietest fades over 15 ms), in `feVoiceGovern()` first. Board
(2026-12-22): one voice 104 us a block, +48 a voice (`secost`, the bridge only), 6 voices load 0.73, 0 dropouts. **The UI**: 25 presets
(`kSePresets[]`, overrides on `seDefault()`, constexpr so in the flash), B turned the preset / turned while pushed the page, B pushed
SUPPRIMER PAT (`hwv2PatSi()` 16, `fm1ClearSi` 16), B1 / B2 the pattern, B3 the page, K1-K4 the page's values (`sePotLive()`: the
catch, `potEnum()` for the lists), F1 PLAY F2 REC F3 FX F4 the octave; **the joystick navigates** (2026-12-22, the owner: "que le joystick facilite la navigation"): no key held JX = the page, JY = the preset (down the next; `seJoyRep()`: 350 ms then 160 / 90 ms), REC stopped JX = the step cursor; a note key held (`seKeyMask`) it is the sound (JX bend +-2, JY up more FM) until it is back at the centre; GAMME / chords, BEAT, ARPEGE,
noteKeyLeds like RACK. **HWV2's screen** (2026-12-22, the owner: "comme pour FM1 et DX7, supprimer l'affichage de bpm"): the top compacted to y 81, FM1's piano roll under it (`seqRollDraw()` in main.cpp, shared with `fmDrawSeqRoll()`; the strip slim); golden `serum_roll`. **The sequencer is RACK's**: `rack_seq.inc` compiled again in `namespace serseq` (`RK_MODE` / `RK_NOTE_ON` /
`RK_NOTE_OFF` / `RK_NAME` macros; `sq` is Arduino's `sq()`: not a namespace name), forward declarations in main.cpp's serseq block.
Projects `kPj[]` "seSeq", "seCur", "sePatch", sePreset. Runner `serumpreset N`, metrics `sepreset`, `sepage`, `sevoices`, `secap`,
`sepresets`, `separN` (x 1000), `sq*` (as `rk*`); test `sim_hwv2/115_serum`. **The modules** (2026-12-25, the owner: "le mode sérum est complexe à prendre en main, et le système de page n'est pas adapté [...] un
système plus visuel, comme pour le mode rack [...] naviguer via le joystick"): the 44 values grouped in 12 modules on a 4 x 3 grid in the
signal's order (`kSeMods[]`: OSC 1, OP 2, OP 3, OP 4 / FM, FILTRE, AMPLI, JEU / ENV 2, LFO 1, LFO 2, PRESET; RACK's family colours), each
cell drawing its state (`seDrawCell()`: the operator's wave and ratio, the FM amount, the filter's curve, the envelopes, the LFO's shape and
rate, a modulator with no route dotted); the joystick (no key held) moves the cursor (`seCellMove()`, the grid wraps; REC stopped JX stays
the step cursor), K1-K4 = the module's values (`seParamAt()`), B3 its 2nd page (FILTRE, ENV 2, LFO 1), encoder B turned the preset,
turned while pushed the next module; PRESET's K1 the preset, K2 the category. HWV2's screen: the preset line 10..17, the grid 19..66, the
module and K1-K4 68..108, the roll 110..151. HWV1 steps through every module's pages (`sePage` = the flat index). Metrics `secell`,
`sepage` (the module's page); goldens `serum_modules`, `serum_roll`. Static RAM +1.9 KB (the voices, the ring, serseq's state).

## MODE_POLYR ("POLY") — a length and a time base per drum (2026-12-09, `src/modes/polyr.inc`; off the menu since 2026-12-18: DRUMS's POLY)

The owner: "un système de drums multi tempo, que le kick soit sur 8 temps, le clap sur 7, un hihat sur 11 [...] un mode dédié, dérivé de
DRUMS2". SEQNC tab, after DRUMS2. DRUMS2's 16 drums, keys, alterations, steps' settings, banks (F4), 8 patterns (`PyMem`, ~10 KB PSRAM, in
`kPj[]`; `fm1ClearSi` 11); its METAL drums on the METAL engine's pads 24..31 (`METAL_ENGINE_PADS` 32). Each drum of a pattern: LONGUEUR 1..16
(polymeter; 64 at first, the owner: "limiter [...] à 16"), BASE (`kPyRate[]`: a step's note value 1/32 1/16 1/8 1/4 1/2 1 2 4, 1 = a bar; the owner simplified it on 2026-12-09, the triplets and "N steps in M bars" went), REMPLISSAGE and
ALTERATION = B3's first page RYTHME (K1-K4), then the sound's pages. **EUCLI merged here (2026-12-18**, the owner: "on supprime le réglage
K3 décalage au profit d'un paramètre de remplissage qui placera des drums sur la grille, qu'on pourra modifier manuellement ensuite [...] On
supprimera donc le mode EUCLI"): K3 REMPLISSAGE adds / removes one hit a detent (`pyFill()`: an added hit on the free step farthest from
the others, ties on the Euclidean spread of the new count; a removed one the most crowded), the steps set by hand stay; K4 ALTERATION = the
drum's NRM / 50% / RND / DBL on all its steps and the next (EUCLI's lane modifier; metric `pyalt`, was `pyrot`). DECALAGE / COUPS went
(`pyRotate()`, `rot` unused: CLEANUP 3a18); EUCLI deleted; the same day POLY itself went into DRUMS (above), its K3 / K4 with it (SEQNC = DRUMS SAMPS SIREN GEST [MPC] MASTR, MASTER last). The clock: the shared
one read finely (`pyAdvance()`: the position in 1/1024 of a 16th from the step block, `pyStepTick()`, and between steps from
`drum2LastStepMs`, `pyLoopTick()`), a hit each time a drum's step index changes. Screen: the bank's 8 drums as lanes, each its cycle across
the width; K1-K4's values on screen (no pot pop-up). Runner metrics `py*`; test `sim_hwv2/50_poly` (3 / 4 / 5 against each other over 4 bars:
the exact hit counts).

## MEDIA's photos (2026-12-17, `src/modes/photo.inc`, HWV2)

The owner: "je veux que le mode MEDIA permette de lire les .png / .jpg de la carte sd". A .jpg / .jpeg / .png picked in MEDIA's browser
opens full screen (`phOpen()`; HWV1 keeps the old gray .bvid path): encoder B the previous / next picture of the folder, **encoder A the
zoom** x1 .. x16 (`kPhZoom[]`, a detent a step; same day, the owner: "je veux pouvoir zoomer et faire tourner la photo"), **the joystick
moves** a zoomed picture (the screen's way, through the turn; stops at the edges), B1 TOURNER (a quarter turn clockwise, 4 positions),
B2 DIAPO (5 s), B3 INFO (size, place, zoom, turn, decode time), the click or leaving the mode closes it. A view = `ImgView` (zoom in 16ths,
the centre in 1/65536 of the picture, the turn; `imgViewCrop()` the source rectangle shown, `ImgSink` the decoders' rows into it: a crop
smaller than the screen held whole and enlarged); a change shows at once `phPreview()` (made from the picture on screen, coarse), then the
view decoded again (JPEG at the scale its crop needs, both decoders stop below the crop). Board: a 6144 x 3456 JPEG zoomed 1.5-4 s, a
2048 x 2048 PNG ~9 s (13.8 whole).
**The photo layer** (`include/grv_color.h`): an RGB565 128 x 160 picture (`colPhotoShow(buf, gen)`, every frame; `colClear()` drops it)
shown where u8g2 drew nothing and the strip's background is unset (`colPixelRgb()`, used by the display and the simulators' windows; the
tile checksum takes `g_colPhotoGen`). **The decode** (`include/jpegdec.h`'s HWV2 part, `imgFitDecode(ImgIo, out, rot, ImgCtl*, ImgResult*)`):
JPEG by bitbank2's JPEGDEC (lib_deps of `hwv2`; at the largest 1/2^n scale still covering the box; a progressive JPEG is its 1/8 DC
picture), PNG streamed through the ROM's miniz `tinfl` (every type and depth but interlaced, alpha over black), both box-filtered into the
box a few rows at a time (`include/img_fit.h`, `ImgFit`: area-weighted since 2026-12-18, the owner: "anormalement pixélisé" — a ratio between 1 and 2 put 1 pixel in a box and 2 in the next; a zoom past the picture's pixels and the instant preview `phPreview()` bilinear, not nearest); the simulator decodes with stb_image (`simulator/hal/jpegdec.h`, same signature).
On the board it runs on its own task ("photo", 12 KB stack in PSRAM, priority 1, no core affinity), inside an `SdWriteGuard` (MEDIA leaves
~1 KB of DMA RAM: the card's reads failed "not enough mem"), its buffers in PSRAM (the `tinfl_decompressor`, 11 KB, overflowed an 8 KB
stack: a panic); progress and cancel through `ImgCtl`; `[PHOTO] path WxH ok in N ms` on the serial port. Board (34 files of /media): every
JPEG 0.1-0.3 s (progressive) .. 3.8 s (6144 x 3456), PNG 1-3 s, 2048 x 2048 PNG ~12 s (a progress bar under the previous picture). Runner
/ bridge `mediadir PATH`, metrics `photo*` (`photozoom`, `photocx`, `photocy`); test `sim_hwv2/93_media_photos`.

## MODE_MPC ("MPC") — finger drumming, drum and bass (2026-12-16, `src/modes/mpc.inc`)

The owner: "un mode MPC [...] le côté finger drumming de l'objet [...] tapoter afin de générer des rythmes et des FX en mode drum and bass
[...] des touches où à l'appui et au relâchement, un son est produit" (picked: a mode of its own, beside BEAT; DRUMS's kit; a sound per
press and per release, set per key; a row of FX held). SEQNC tab, its last item (HWV2 only in the menu), COLS layout. **The top row = 4 CHARLEYS since 2026-12-18** (the owner: "retire la ligne de FX, je veux du charley, c'est à dire une
cymbal qui s'ouvre et qui se ferme selon l'appui de la touche"): pads 13..16 (`MP_PADS` 16, `mpIsHat()`), the press opens the hat (an
open hat with DUREE x4), the release chokes it over JEU's K2 FERMETURE (5..150 ms, `MpMem::hatMs`, 25; K2 was ROLL) then plays its chick
(the closed hat soft; the 4th charley closes silent); a charley's release is recorded even without a chick. The choke: drums2.inc's
`dxChoke()` -> `audioDrum2Choke()` (the Pads engine's `PadSeqEvent` release 2, GrvEP-fusion in `sampler_modules.cpp`), `audioMetalChoke()`,
`audioMachineChoke()` (a negative velocity in their hit rings), `audioStopKey()` for a SAMPLE drum. Runner `drumsmodel M D` (drum D's
model). **MPC's own cymbals** (same day, the owner: "les cymbals dans MPC font trop cheap": they were DRUMS's OHH, the old cooked sample):
`MpSnd::drum` past DRUMS's 16 = `MP_CY_*` HAT RIDE CRSH PED CHIK, SOPHIE's voices on the METAL engine's pads 16..20 (`mpCyPatch()`: the
factory OP.HH / RIDE / CRASH / PED.HH / CL.HH without crush, the low-pass more open, a short ring; sent at the entry, `mpCySend()`);
the charleys: HAT closed on PED, HAT +3 on CHIK, RIDE and CRSH grabbed; no B3 page for them (not DRUMS's kit). **The damping** (same day, the owner: "a la fermeture de la drum, il y ait un son d'etouffement du son, comme si c'etait une vraie
cymbal"): a charley whose press is HAT / RIDE / CRSH plays, at its release (after the choke), that cymbal grabbed: `mpCyMutePatch()` =
its patch cut short (0.06 / 0.11 / 0.13 s), 16 darker, ringless, on the METAL engine's pads 21..23 (`MP_CY_MUTE_ENG`); its level =
the press's x what still rings (`mpCyDamp()`: sqrt(e^(-4 held / decay)), none under 0.08). Sim: ~400 RMS for 30 ms, brightness 0.39
(the cymbal 0.95), gone in ~100 ms. Metric `mpdamp`. **Each charley its own engine pads** (same day, the owner: "je veux que les cymbals soient indépendantes les unes des autres": two
charleys on HAT shared pad 16, one's release choked the other, one's hit took the other's voice): charley h's press on METAL engine pad
32 + h, its release 36 + h, its damping 40 + h (`METAL_ENGINE_PADS` 44), loaded with the cymbal its sound names when it changes (`mpCyEng()`,
`mpEngKind[]`), a tune offset for the engine's note per pad (`mpEngNote()`); the other pads keep the shared 16..23. Runner / bridge metrics
`cyamp1..4` (charley h's open voice's envelope x 1000, `audioMetalPadAmp()`); board 2026-12-18: charley 13 decays alike with 14 released or not. **The open HAT held rings on** (same day, the owner: "allonge la HAT tant que la touche est tenue"): a charley's press pad on HAT holds (`audioMetalSetPadHold(pad, sus, sec)`, GrvEP's METAL engine: a voice's level stops at `sus`, then fades over `sec`; the pad's choke ends it): `MP_HAT_SUS` 0.35, `MP_HAT_SUS_S` 30 s; `mpCyDamp()` counts that floor. Sim: held 3 s, `cyamp1` 207 -> 87 (it died within 0.9 s before). **The pause and the CPU** (same day, the owner: "crash et bug dans MPC quand je joue en rec, puis pause, puis je rejoue des notes"; the card's
/CRASH: TASK_WDT in "audio2", `metRenderVoice()`): a pause closes the charleys not held (`mpLoopTick()`: a HAT whose press the loop played
rang on ~30 s); MPC is all METAL (DRUMS's kit, the cymbals, long and with RING), 4 voices kept the second core busy whole blocks (board:
load 0.9-1.07, 17-65 dropouts a second, then the watchdog): **METAL is in the load governor** (`feVoiceGovern()`: the engine sounding the
most voices is lowered, METAL by `metalSetCap()` (2 at least; the voices past it fade out over 15 ms), back up by 1 every 400 ms under 55 %).
Board after: 0 dropouts, the cap at 2 under load. **The voice given up** (2026-12-19, the owner: "si je maintiens un élément ouvert en en jouant un autre, ça peut fermer le premier prématurément"): METAL stole the OLDEST voice (the held charley); now `metKeep()`: a held pad's voice last (`MetVoice::held`, from `audioMetalSetPadHold(..., keep)`: every charley's press pad, cleared by its choke; or a HAT's `sus`), then the quietest; the cap fades the least worth keeping, not the voices past an index. Two charleys held + hits under the cap 2: the louder held one stays. Board: a cymbal voice ~0.25 of the block (MPC idle 0.35, a ride 0.6). Bridge / runner metrics `metvoices`, `metcap`, `mpev`, `mprec`, `mphits`, `mppage`,
`mpsnd`, `mpdrum`. Until then: **the top row = 4 FX held**
(applied by `loop()`: the keys only set `mpFxWant`): ROLL (the pads held, else the last struck, on the tempo's grid; JEU's K2 its rate, the
joystick's Y up x2 / down /2; at once while stopped; recorded under REC), FILTRE (the punch's LP SWEEP, its ramp done here: the punch grid
is not open), STUTTER (punch LOOP 1/16), STOP (TAPESTOP). **The 12 pads** (pad 1 bottom-left): each `MpSnd` at the press and one (or none)
at the release (a drum of DRUMS's 16, played by `dxHit()`, its pitch / level / length); the factory kit is drum and bass (hats with a softer
hat up: one finger plays 16ths, snares with a ghost up). **REC** (F2) records presses and releases on the shared clock into loop A..D
(encoder B, queued at the bar's end; pushed: SUPPRIMER, `fm1ClearSi` 13), 1 / 2 / 4 bars (BEAT's panel, F2 twice: MESURES, since 2026-12-18; K3 on JEU too), quantized to JEU's K1 (OFF / 1/16 / 1/32;
a release keeps its gap from its press), 384 events a loop (`MpMem` in PSRAM, a `kPj[]` line); armed while stopped, the first tap starts
the clock on itself (`mpTapStart`: only when REC was armed while stopped; after a pause a tap plays, F1 resumes, the owner: "quand je met sur pause, si je rejoue le moindre drums, ça relance le play si jamais le rec est activé"). Each REC pass / turn is a take, B2 undoes the last. **B3 = the drum's sound** (2026-12-18, the owner: "B3 servent à
accéder aux paramètres du drum en cours, comme dans DRUMS"): page `MP_PG_DRUM` (3) = the picked pad's drum (its release's when B3 came
from RELACHE, `mpDrumEd()`) on DRUMS's own sound pages (drums2.inc's `dxFmtOf()` / `dxSndEdit()` / `dxParNameOf()`: K4 the model on the
first, METAL 5 pages, MACHINE 2), B3 again the next, past the last back to the page it came from; it edits DRUMS's kit itself. **On a cymbal** (a charley's HAT / RIDE / CRSH / PED / CHIK, same day, the owner: "régler beaucoup plus le son, un peu comme le kick"): METAL's 5 pages (SON FM GRAIN FILTRE RING, `mtFmtP()` / `mtEditP()`) on MPC's own patch (`MpCyMem` in `audioModeMem()`, `mpCyEnsure()` from `mpCyFactory()`, `mpCyPatch()`; a change resent by `mpCySend()`, the damped patch and `mpCyDamp()` follow its decay; `kPj[]` "mpCy"; the `mpEd*()` wrappers pick a cymbal or a DRUMS drum). Metrics
`mpsnd`, `mpdrum`. The keys play at once from the keys' task and queue the hit
(`mpQ`), `mpLoopTick()` (every mode) records, plays the loops (the position from `g_seqBars` / `drum2Step` / the time since the step,
`mpPosAt()`; an event recorded ahead of the playhead is skipped once), the roll and the FX. B1 the page: JEU (K1 QUANT, K2 ROLL, K3
LONGUEUR, K4 NIVEAU) / APPUI / RELACHE (the last pad struck's K1 SON, K2 PITCH, K3 NIVEAU, K4 DUREE); JX bends every hit +-12; F4 the
bank (2026-12-19, the owner: "que le F4 vienne changer les drums": `MpMem::bank`, `mpMap()`: the pads play DRUMS's 9-16 instead of
1-8, their settings kept, **and the 4 charleys a second set of sounds** (same day, "que les cymbals soient modifié via F4": `MpHat2`
`mpH2` in `audioModeMem()` / `kPj[]` "mpHat2", `mpSndAt()`: DHAT (a darker hat, held like HAT) / PED, CHINA, SPLASH, BELL, cymbals
`MP_CY_DHAT..MP_CY_BELL` on the METAL engine's pads 48..51, their damped 52..55, `METAL_ENGINE_PADS` 56); the metronome went to BEAT's panel); F2 twice: BEAT. Loop B is a factory two-step (22 hits a bar). Runner metrics `mp*` (`mploop`, `mpev`, `mphits`, `mprunhits`,
`mprelhits`, `mprollhits`, `mpfx`, `mplastt` (ticks, 24 a 16th), `mptake`, `mppage`, `mpbars`, `mpquant`, `mprel`, `mpmetro`); test
`sim_hwv2/91_mpc_finger_drumming`.

## MODE_MPC2 ("MPC2") — MPC on DRUMS2's realistic drums (2026-12-23)

The owner: "je veux un MPC2 se basant sur les drums réalistes de DRUMS2". **mpc.inc is compiled again inside namespace dx2** (main.cpp, after
the global one: `#define MP_INST2`), so its unqualified `dxHit()` / `dxChoke()` / `dxMem` / `dxSndEdit()`... are DRUMS2's: its pads play
DRUMS2's ACOUSTIC kit (B3's sound pages edit DRUMS2's kit), its own loops / kit / state (`dx2::mpMem`, `kPj[]` "mp2Mem" / "mp2Hat2"). The
instance macros `MP_MODE`, `MP_NAME`, `MP_ACOU` (1: no METAL cymbals, `mpIsCy()` false, the sounds stop at `MP_SND_END` = DRUMS2's 16, no
`mpCySend()`), `MP_Q` (`::dx2::` before a call with a MetalPatch argument: ADL found MPC's too). The charleys play DRUMS2's own hats / ride /
crash (the kit's hats choke each other; the release chokes, then the pedal / closed hat), their open hats DUREE x4 (the acoustic OP.HAT
dies in ~300 ms); `mpDrumOf()`: a charley keeps its drum in F4's bank (its second set is F4's: a darker open hat, a splash, a bell-ish ride,
a low crash). SEQNC tab after MPC, `fm1ClearSi` / `hwv2PatSi()` 17, BEAT's MESURES. The runner's `mp*` metrics follow the mode shown
(`simtMpc()` -> `dx2::simtMpc()`). Test `sim_hwv2/116_mpc2`.

**Loops keep their bank** (2026-12-23, the owner: "si j'enregistre des pattern sur la bank 1 ou 2, si je change de bank, ces patterns ne se
transfèrent pas sur l'autre bank"): each recorded event carries the bank it was played in (`MP_EV_BANKB` 0x20 in `MpEv::f`, the pad
`MP_EV_PAD`), `mpHit()` / `mpSndAt()` / `mpMap()` / `mpDrumOf()` / `mpPlaySnd()` take it (-1 = F4's current); a release plays the bank of its
press (`mpKey()`'s `padBank[]`). The roll records the current bank. Metric `mplastdrum` (the last DRUMS / DRUMS2 drum a hit played; runner
and bridge); test `sim_hwv2/121_mpc_bank_boucle` (MPC and MPC2; board 2026-12-23).

## MODE_XFER ("WIFI") — samples to / from a phone or a computer (2026-12-23, `src/modes/transfer.inc`, `src/xfer_card.inc`, `xfer/`)

The owner: "un mode transfert, une page web permettant de recevoir et envoyer des samples". AUTRE tab (HWV2), after RESET. The page: an
access point "GRV-mini-XXXX" (WPA2, an 8-digit password from the MAC, shown on screen with the IP 192.168.4.1), an esp_http_server (its
8 KB stack in PSRAM, priority 2, core 0, `src/hwv2/wifi_xfer.cpp`) serving an embedded French page: the card's folders, download, upload (a
button or a drag and drop, raw POST in 8 KB chunks written to NAME.part then renamed), delete, new folder, free space. `xfPathOk()` refuses
"..", backslashes and control characters.
**The Wi-Fi is a second program in app1** (the owner: "je veux tous dans le même firmware, que le wifi soit actif que dans un mode dédié",
then "fais le firmware de transfert sur app1, un seul .bin à flasher"): linked into the synth, the driver cost ~33 KB of internal RAM
(libnet80211 8.6 KB, the PHY's IRAM 5 KB, libpp, lwip...: the synth had ~17 KB free after boot) and ~600 KB of flash. So the synth has
`lib_ignore = WiFi` (PlatformIO compiles the library as soon as it sees `<WiFi.h>`), and its WIFI mode makes app1 the next boot and
restarts (`xfEnter()`; "FIRMWARE WI-FI ABSENT" without a valid image there). **env:hwv2-xfer** (`xfer/xfer_main.cpp`, `-DGRVEP_WIFI_XFER`,
only the display / inputs / LEDs / NoteMap files + wifi_xfer.cpp; RAM 54 KB, 1.1 MB): puts app0 back as the next boot at once (any reset
returns to the synth), the card (SD_MMC), the Wi-Fi, the page on screen; B1 cuts / restarts the Wi-Fi, B3 / A pushed / PLAY or the serial
port's `xfexit` restart into the synth, `xfscan` prints the networks the board hears and its TX power; the power switch as the synth's.
The card's side (`src/xfer_card.inc`: the transfers, `xfStart()` / `xfStop()`, `xfDrawPage()`) is shared by both programs.
**One file**: env:hwv2 builds env:hwv2-xfer first (`extra_scripts/xfer_build.py`, a `pre:` script: the platform's Arduino script strips
env:hwv2's lib_ignore include paths from the framework's shared `pioarduino-build.py` until its build ends — an interrupted build leaves
it stripped: since 2026-12-24 xfer_build.py puts a leftover backup back itself before building) and adds its image at 0x310000 (`extra_scripts/xfer_image.py`, `post:`)
to the upload and to `firmware.factory.bin` (the release's GRV-mini-firmware.bin). `tools/check_ram_budget.py` reads the log's LAST
"RAM:" line (the synth's). Board (2026-12-23): mode WIFI -> app1 boots, its internal free 200 KB after the Wi-Fi's start, `xfexit` ->
the synth (40.7 KB free at "I2S running", unchanged). **The board's radio is ~40 dB deaf**: it hears the room's strongest network at
-94 dBm where the PC gets ~-50; no computer saw its access point (an antenna / PCB issue to check with the owner, a phone held near it).
The framework rebuilt with `custom_sdkconfig` was tried first and dropped: pioarduino's hybrid build ignores `build_src_filter`, turns the
PSRAM off from the board's JSON, builds no TinyUSB (no USB MIDI / MSC), and its SCons 4.8.1 fought PlatformIO 6.3's 4.11.1.
Simulator: "PAS DE WI-FI ICI"; runner verbs `xfls`, `xfput`, `xfget`, `xfrm`, `xfmk`, `xfok`, `xfdemo`, metrics `xf*`; test
`sim_hwv2/119_wifi_transfert` (the card's side).

## MODE_GENE ("GENE") — a genetic music generator (2026-12-18, `src/modes/gene.inc`)

The owner: "fusionner les modes NOOB et GEN, utiliser au mieux les B1-3, utiliser les instruments de FM1 / DX7 [...] un générateur de
musique génétique automatique. Supprime le mode MOD". **MOD is deleted** (mod.inc, test 79; `MOD_SLOT_COUNT` stays 10), GENE takes its
place (`MODE_GENE` / `MENU_GENE`, GENER tab = GENE, EXP; **NOOB and GEN are off the menu**, their code kept: CLEANUP 3a17). A population
of 8 genomes (`GeGene`: drum masks + a fill, a 4-bar progression, a bass on chord tones, two melody motifs A / B and a form A B A' rest,
chord stabs, an FM1 instrument and a DX7 patch), each scored by `geEval()` (rules + the votes). On the shared clock: every DUREE (K4: 4 /
8 / 16 bars) at a phrase's start `geEvolve()` breeds a child (a tournament, per-lane crossover, MUTATION %) that replaces the worst (never
the current nor the best) and plays next. **GENE as GEST (same day**, the owner: "j'aimerais pouvoir accéder aux instruments en
question. Que GENE soit interfacé avec les patterns et instruments qu'il contrôle afin de pouvoir naviguer entre eux. Ce serait très
similaire au mode GEST"; picked: a 3 x 4 grid of its own, B1 GARDER): the current genome is WRITTEN (`geWrite()`) into DRUMS's pattern
(drums 1 / 3 / 7 = METAL KICK SNARE CL.HH, the steps' levels / the open hat's length x4 as step locks, 64 steps), FM1's (the bass) and
DX7's (3-note chords cut by the next stab + the mono melody, 4 notes a step), **patterns 5..8 only** (`GE_PAT0` + a column; 1..4 never
touched), and FM1 / DX7's instruments are set to the genome's (`fmT[t].inst`). Those tracks' own sequencers play it, in any mode; the
evolution runs only while GENE is shown (`geStepPlay()` now runs before `fmStepPlay()` in the step block, so a phrase's queue
(`geFollowAll()`: the rows following GENE re-queued on its column at each phrase, from step 1) applies on that step). `GeMem::col` = the
write column, `kept` the kept ones; B1 GARDER (a vote up) keeps it and moves GENE to the next free column (all kept: "GRILLE PLEINE"),
B1 on a kept column picked = LIBERER. Keys (since the same afternoon, the owner: "pour les 4 pistes : un mute/unmute, un mutation, un cancel mutation, et un
pattern suivant"; picked: the 16 keys, SUIVANT = the next column): a column a lane (DRUMS BASSE MELODIE ACCORDS), from the top MUTE (`GeMem::mute`:
the lane left out when any column is written), MUTATION (that lane of the column it plays, `geLaneAct()`, mutated until it changes,
written at once), ANNULER (`undo[lane][4]`), SUIVANT (its track on the next column, queued at the bar; MELODIE / ACCORDS move DX7 together;
the write column: the row follows GENE again, `geFollow`); MUTE / MUTATION / ANNULER are asked by the keys (`geReq`) and done by `geTick()`.
Each column keeps the genome written there (`GeMem::colG`, `geAssign()`), so a mute / an undo writes it again. A double tap on SUIVANT opens DRUMS /
FM1 / DX7 on it (`gestDrillBack` = MODE_GENE: B1 held / encoder B's push come back; that push's release no longer opens the mode's clear
popup, `s_hwv2BMenuPush`); encoder B = every row to the next column. An instrument changed in FM1 / DX7 is locked on the SONS page at the
return. The genome keys went (votes: GARDER +1, B2 SUIVANT -1). Metrics `genecol`, `genekept`, `genesel`, `genefollow`, `genemute`, `genemuts`, `geneundo`,
`genedxpat`, `genefmpat`, `genedx7pat`, `genenotes` / `genefmnotes` / `genedrums` (the write column's notes / hits). **The crackle**
(same day, the owner: "le son qui grésille parfois quand pleins de choses sont jouées"; board, DENSITE / COMPLEXITE at 100 %: load ~1.0,
30-60 dropouts a second; `prof`: DX7 engine ~480 us, FM1 ~360 us with 2 voices): FM1's bass is mono while GENE is shown
(`audioFeVoiceMax(0, 1)`: a part's most voices, applied by `feVoiceGovern()`, its release tail no longer a 2nd voice; given back at
the exit) and the chords are shell voicings of 2 notes (3rd + 5th, a seventh 3rd + 7th; the bass has the root): DX7 3 voices at most.
After: 3 runs, load 0.80-0.96, 0 dropouts (the DX7's release changes nothing: held voices cost, ~90 us each). **Board CPU** (before) (2026-12-18): each lane alone
drums (DRUMS's Pads sounds, flash-mapped) 364 us, bass ~100, melody 229, chords 385 of the 1451; together they thrashed (load 1.2, 135
dropouts a second): METAL drums (core 0 under load) and the mono lanes give ~0.7-0.85, 0 dropouts. **The board run of 2026-12-18** (the owner: "GENE est un super moyen de tester le clavier, il y a parfois des petits crash et ralentissement"; the bridge, density / complexity 100 %, keys mashed): (1) **the internal heap was ~11 KB after boot** (the end of `setup()`'s tasks, where fopen / card writes fail): the stacks of "kbd" (HWV2's scan), "led" and "midiclk" are in PSRAM now (`xTaskCreatePinnedToCoreWithCaps(..., MALLOC_CAP_SPIRAM)`, as "photo" / the loader: tasks that never write the flash nor DMA from their stack): 20.7 KB; (2) **the input was processed in every mode** (~75 us a block): `audioInputUse()` (main.cpp's loop: MICRO LOOP DUO HPCAL GRAIN SLICER, a browser's RECORD INPUT), the monitor / a recording of the input / DUO / RACK's IN keep it on: 8 us; (3) **the DX7 under load**: a heavy patch's 4 voices took ~680 us, 20-35 dropouts a second (449 in 72 s): the DX7 joined the load governor (`feVoiceGovern()`: its engine's cap lowered to 2 at least when it sounds the most voices, `Engine::audio_voice_cap()`, GrvEP-fusion; back up to `audioDxVoiceMax()`'s), GENE 4 voices (`GE_DX_VOICES`): 1 dropout in 73 s; (4) **the sequencer's steps run in `loop()`**: a frame drawn (~10 ms of core 0 in every mode, 30-40 under the audio's load: the cores share the cache) made them 20-45 ms late (95 at worst): a frame no longer starts within 30 ms of the shared clock's next step (`g_nextStepAt`), 6-25 ms. Bridge metrics `loopworst` (loop()'s longest gap, ms), `steplate` (a step's worst lateness, ms), `dxvoices`, `dxcap`, verb `sdcat PATH` (a text file of the card, read only), `prof`'s new `eq` stage (the speaker's EQ: ~115 us a block with the owner's 11 bands; a two-stages-a-pass rewrite was slower, 185: the FPU's 16 registers). Still: `loop()`'s gaps 90-150 ms while playing (the display, any mode), the scan task "kbd" ~20 % of core 0 (its ADC reads busy-wait). The card's /CRASH/CRASH001.txt: a PANIC in the "photo" task (MEDIA), an older firmware. Test `sim_hwv2/94_gene` (`govload`: dxcap 4 -> 2 -> 4). Controls (HWV2): B1 GARDER / LIBERER, B2 SUIVANT (a vote down, the next child at the phrase), B3 BOND (a child at 90 % mutation), F1 PLAY, F2 GEL (no evolution), F3 FX,
F4 the page EVOLUTION (K1 MUTATION, K2 DENSITE, K3 COMPLEXITE, K4 DUREE) / SONS (K1 FM1 bass, K2 DX7 lead: AUTO or locked, K3 octave, K4
the drums' level); encoder B pushed "NOUVELLE POPULATION" (`fm1ClearSi` 14); JX bends. Not in projects. Runner / bridge metrics `gene*`; test
`sim_hwv2/94_gene`.

## MODE_DUO and the colour themes (2026-12-01)

**DUO** (`src/modes/duo.inc`, SAMPL tab; the owner: "un mode s'inspirant du teenage engineering ep 136 [...] un mixeur audio de 2 pistes",
two devices plugged in): the EP-136 K.O. Sidekick's idea (design only). `codec_es8388_dual()` puts the left ADC on input 1 and the right
on input 2 (ADCCONTROL2 0x10), each its PGA gain; audio_engine.cpp's "DUO" section (`duoBlock()`, from `audioInputBlock()`): per channel
a 3-band kill EQ (two-pole splits 250 Hz / 2.5 kHz, ramped), a DJ filter (a TPT SVF since 2026-12-02: the Chamberlin one diverged
above ~7 kHz, NaN, the whole mix silent as soon as K3 / K4 left the centre), the volume, then a constant-power crossfader (momentary
cuts override it), mixed before the master FX with the master volume; a level history per channel (`audioDuoHist()`, 8 KB PSRAM at
boot). **DJ's screen and layout since 2026-12-02** (the owner: "la même interface que DJ [...] 2 lignes en entrée"): two decks scrolling
their level in colour, F1-F4, the crossfader, the grid. K1-K2 volumes, K3-K4 filters, encoders A / B the channels' gains (pushed: on /
off), the joystick X the crossfader (moves while held), Y the zoom, rows 1-2 the kills, row 3 the crossfader at A / centre / B and both
filters off, row 4 held as DJ's (cut A, cut B, XF<A, XF>B), F1 on / off, F2 FX, F3 the inputs swapped, F4 the mix to the card (DJ's REC).
Test `sim_hwv2/11_duo` (`duo*`); board run 2026-12-02 (the filter on the input's noise, load 0.43).
**DUO's time shift** (2026-12-02, the owner: "quand on met pause [...] ça enregistre la ligne en amont [...] synchroniser deux instruments
a posteriori"; the kills' keys went: K3 / K4 do the job, the kill EQ stays in the engine unused): a channel PAUSED is silent and its
input recorded (audio_engine.cpp's `DuoShift`: a write ring and a read ring of 8 KB per channel, PSRAM taken at DUO's entry,
`audioDuoShiftBegin()` / `End()`; duo.inc's `duoTsService()` writes and reads back `/REC/DUO_A.BUF` / `_B.BUF`: FILES OF FIXED SIZE used
as rings, `kDuoTsCap` 30 s, ~2.6 MB, written whole in the background from DUO's entry (`duoTsPrepTick()`, 16 KB a pass; a seek past the
end does not grow a file on the board: size 0), a writer "r+" and a reader (512-byte buffer, whole blocks of 1024 samples up to the last
sync), each opened again alone when the card fails it (`duoTsReopen()`). A growing file failed on the board: its reader saw the size of
its opening, and the owner's card answers EIO (errno 5) at the same place each time, ~610 KB into a new file: 2026-12-03: the same byte
(624640) on a second card holding the same files, slowed down or retried after pauses (`duoTsPrepTick()` resumes 10 times): its FAT, not
the card; the owner asked to repair / reformat it); PLAY = DELAYED (that recording from the pause, still recording); the encoder then nudges it (10 ms, 100
fast), row 2 +-1 s (`duoTsJump()`: a seek empties the read ring, 6 ms fade in); DIRECT closes the WAV. Row 1 PAUSE/PLAY A B, DIRECT
A B; the encoders' pushes PAUSE/PLAY. The view (2026-12-02, "visualiser la pause [...] le curseur se décale en laissant apparaître
l'audio en buffer"): the history is the input as it arrives (`DuoCh::hpk`), a cursor where the channel plays (red paused, white
delayed), what it played dimmed, the buffer on a dark band, the view widened past the zoom by the delay; golden `duo_pause`.
State 3 = DIRECT still recording (2026-12-02, "un mode activable ou non [...] se synchro en temps réel, puis refaire A -1s"; engine
mode 3: the input, recorded): DIRECT tapped switches 2 <-> 3 (`duoTsDirect()`, the delay kept in `DuoTs::saved`, its place a grey
dotted mark), held 0.6 s = 0 (recording closed); -1 s from 3 = 1 s behind. The punch's looper kinds held pause both channels and play
them on at the release (`duoTsPunch()`: "si on fait un LOOP 1/8, je veux reprendre la lecture là où on en était").
DUO's B1-B3 (`duoModeBtn()`): PAUSE / PLAY both, DIRECT both, the crossfader to the other side. Runner `duolost`, `duoworst` (ms, the
longest card pass), `duoready` (the ring files written). **PARAM's SORTIES / BOOST JACK** (HWV2, `g_set.pad[0]` / `pad[1]`): HP + JACK,
JACK SEUL (the LM4871 shut down, SPK_SD high), HP SEUL (`codec_es8388_outputs()`: ROUT1 / OUT2 off; the headphones keep their left
channel: the speaker plays LOUT1); BOOST JACK 0..+12 dB = `audioSetJackBoostDb()` over `HWV2_DIGITAL_DB` (all outputs: the codec's are
at their +4.5 dB max and the speaker shares OUT1). Runner `parout`, `parboost`. Runner `duotsa/b`, `duodelaya/b` (ms), `duogaps`; test `sim_hwv2/17_duo_differe`; board run
2026-12-02 (2.5 s delayed, nudged, 0 gaps, load 0.48). **The FX button acts at its press wherever it sits** (`handleButton()`: it was
deferred to its release when it was not physical B3: F2 in DJ / DUO never opened the punch grid while held).
**The waveforms in colour** (2026-12-02, the owner: "ça ressemble à un gros pâté"): main.cpp's `wavePaint()` / `waveMark()` paint DJ's,
DUO's and LOOP's views on the background canvas pixel by pixel (by level: blue / the accent / yellow, white tips, the played part or
what is outside a window dimmed; stretched to the view's loudest, x^1.5); the popups clear the canvas under them (`colBgRect(...,
GC_UNSET)`). `fKeysDraw()` / `keyCell()` (main.cpp): the F row and the grid's cells, shared by DJ, DUO, LOOP. The board bridge has
HWV2's controls since the same day (`hwpad`, `hwfn`, `hwbtn`, `knob` (held until `end`, `hwv2TestKnob()`), `enc`, `encpush`).
**Themes** (HWV2; "un mode graphique industriel, inspiré de behringer, korg, tb 303"; "un template graphique [...] stockés sur la carte sd,
soit sur l'esp32"): a theme = the 16 colours (`g_grvPal`, the screen's palette since; `kGrvPalette` stays the standard one, the LEDs keep
it) and an optional 128 x 160 4-bit background (`g_colThemeBg`) under every screen without a canvas of its own (`colBgGet()`; the display
re-sends everything when `g_grvThemeGen` changes). main.cpp's "THEMES" block: built in STANDARD and INDUSTRIEL (`include/themes/`,
generated), the card's `/THEMES/NAME/theme.txt` (+ `fond.bin` into 10 KB of PSRAM); PARAM's THEME card (below).
`tools/theme_build.py` builds a theme from `docs/themes/NAME/` (theme.txt + fond.png; `--flash` for a built-in header);
`docs/themes/README.md` (French) is the drawing guide, `docs/themes/modele/` the template.
**Themes = skins** (2026-12-01, the owner: "quand je parle de thème, je parle aussi bien des couleurs, des sprites, et du graphisme que de
l'organisation des menus [...] un thème minimaliste, un thème standard et un thème industriel"): PARAM's THEME card (the 4th; no INTERFACE
card) = MINIMALISTE (`g_set.ui` UI_CLASSIC: the menu's pages of cells, as at first), STANDARD (UI_GAME, the world map, src/menu_game.inc),
INDUSTRIEL (UI_INDUS, `src/skin_indus.inc`: its menu on the canvas, an amber LCD, LED keys, key caps on brushed steel; the header as a
label strip `indusColTheme()`, a 7-segment strip `indusStrip()`, riveted plates `indusPlate()`; its built-in INDUSTRIEL colours /
background), then the card's themes (`g_set.theme`: their colours / background on their theme.txt's `BASE=`, `grvThemeBase()`; MINIMALISTE
by default). A theme's background shows only where a tile's background was left to the theme (`colPixel()`), so popups and cells stay
opaque. Runner `ui classic|game|indus`; test `sim_hwv2/12_themes` (`parui`, `partheme`).

## MODE_LIGNES ("LIGNES") — the two inputs at once, each its gain and its own FX (2026-12-27, `src/modes/lignes.inc`)

The owner: "un mode comme sample permettant de lire les entrées audio, mais cette fois-ci les 2 entrées audio en même temps, régler le gain
de chacune des entrées audio, et ainsi que mettre des FX, mais de manière indépendante sur les 2 lignes". SAMPL tab after DUO (HWV2). Line A
= input 1 (the codec's left ADC), B = input 2 (its right): `codec_es8388_dual()` as DUO (the simulator does not model the PGA: a no-op).
**The sound**: audio_engine.cpp's "LIGNES" section, `lnBlock()` called first in `audioInputBlock()` (before its gate: no `audioInputUse()`
needed), on the audio task: per line a 60 Hz high-pass, the digital gain (ramped), 8 FX cells = **`g_libFx[16..31]`** (`kLnCell0`: F3's
`LibFx` table grown to 32; `audioLibFxSet(16 + line x 8 + k, ...)` makes / frees the module on the shared arena as an F3 cell, under its own
busy flag `g_lnFxBusy`), the level and balance (ramped), into `g_lnOut` (2 x 256 int16 in PSRAM, taken at the first `audioLinesSet(true)`),
which the render mixes before the master FX (`g_lnFrames`). **Not a MixBus**: not in MASTER, not a loop's track (in its master). A line is
processed mono until a stereo module's two outputs differ (held 1 s, `LnLine::stHold`: a chorus, a stereo reverb; a FILTER / SAT / COMB
pair runs its right instance only then); in MONO a stereo module's outputs are averaged. API `audioLinesSet()`, `audioLinesLine(c, gain,
vol, pan, mute)`, `audioLinesPeak()`, `audioLinesClip()`, `audioLinesStereo()`.
**The UI**: `LnSaved s_ln` (a PSRAM_TABLE; NVS "grvep"/"lignes" 1 s after a change and at the exit; `kPj[]` "lignes"): per line the gain
0..36 dB (encoders A / B, 1 dB a detent, 3 turned fast; the PGA's 3 dB steps up to +24, the rest digital: `lnApply()`), level 0..200 %,
balance, mute (the encoders' pushes), and 8 cells (`LnCellSave`: a `kFxLib[]` index, RAND left out, its page, on, its values in the rack's
units). The 4 x 4: the left half A's cells, the right half B's, reading order = the chain; a key = its cell on / off and picked (the CPU
checked as F3's: `lnCpuOk()`, `kFxCostUs[]`, x0.55 for the mono kinds on a mono line), done in `lnTick()` (`s_lnReq`: the keys' task never
makes a module); the joystick picks; K1-K4 the cell's page (`lnPotLive()`, F3's enum stepping), B1 the next page, B2 the module list (B /
JY, B2 or B pushed picks, B3 or A pushed cancels), B3 the cell's factory values; F1 ECOUTE, F2 DJ's REC (`/REC/MIXnnn.wav`), F3 F3's FX, F4
the MIX page (K1 / K2 the levels, K3 / K4 the balances; B1 / B2 mute, B3 the levels back); F4 held = "LIGNES D'USINE ?" (`rsWhat()`,
`lnFactoryAll()`). ECO: the cells on are made again (`audioRateResync()`). Factory chain COMPRESS DRIVE / FILT EQ / CHORUS PHASER / DELAY
REVERB, all off, gains +12. Runner / bridge metrics `ln*` (`simtLines()`: `lnon`, `lngaina/b`, `lnpgaa/b`, `lnmutea/b`, `lnsel`, `lnmix`,
`lnlist`, `lnlistat`, `lnfx` (a bit a cell), `lnvola/b`, `lnpana/b`, `lnlib`, `lnpage`, `lnpages`, `lnstereo`, `lncellN`, `lnkN`, `lnvN`);
test `sim_hwv2/140_lignes` (A left / B right, a filter on A alone, B's delay echoes, a chorus making B stereo, MONO, a gain past +24, mute,
the list, F1, F2, F4 held, the arena given back at the exit, ECO). Not yet run on the board. Seen while testing: a 44.1 -> 16 -> 44.1 kHz
round trip leaves the shared arena's largest free block 27 KB smaller in any mode (the master FX made again: fragmentation, not a leak).

## GAMME — the keyboard's scale (2026-12-07, `src/scale_menu.inc`)

The owner: "pour tous les modes où je joue des notes, j'aimerais pouvoir choisir un scaling pour mon clavier, accessible dans un menu en
double cliquant sur FX". FX tapped twice within 350 ms in a note mode (`scaleNoteMode()`: FM1 / FM2 but not a kit, RACK, I303, SYSEQ, 303S,
303S2, STONE, LPLY) opens a panel over the mode (the OVERLAY_FX the first tap opened is closed again): GAMME (NoteMap's 12 scales: the 7 old
ones + PENTA MAJEURE, DORIEN, PHRYGIEN, LYDIEN, MIXOLYDIEN, PAR TONS, `scaleLongName()`) and TONIQUE (C..B, `NoteMap::setRoot()`); B turned /
JY the line, A turned / JX the value, B pushed +1, FX / A pushed close it. Kept in the settings (`g_set.scale` / `.root`, loaded with
`scaleApplySettings()`). The keys keep playing while it is open. HWV2's NOTES layout: rows a fourth apart in chromatic; in a scale
(2026-12-07, the owner: "je ne veux pas de touches allumés ou redondantes, [...] les 16 touches correspondent à une note différente de la
gamme, et ce sur plusieurs octaves"): a row continues the one below (`hwv2NotesStride()` 4 scale degrees), so the 16 keys are 16
consecutive notes of the scale over 2-3 octaves, none repeated, no key lit for the scale (`scaleRootKey()` removed). Runner `scale`,
`scaleroot`, `scaleopen`, `scaleline`, `padnoteRC`; test `sim_hwv2/40_gamme`.
**ACCORD / STRUM** (2026-12-12, the owner: "une option qui transforme les notes en chords [...] dans une gamme harmonieuse définie par
[...] Scale et Root", "un réglage de strum en % de bpm [...] de -100 à 100"): the panel's lines 3-4 (`g_set.chord` / `.strum`, kept in the
settings). ACCORD OFF TRIADE 7EME SUS2 SUS4 ADD9 6TE QUINTE OUVERT (`kChordDeg[]`: the scale's degrees above the key's note, so every chord
is in the GAMME / TONIQUE; the chromatic scale takes the major's degrees from the key); STRUM = |%| of a beat from the first note to the
last, > 0 upwards, < 0 downwards, 0 together (`chordTick()` from `loop()` plays the due notes; a key released before stops the rest).
Only the polyphonic note modes: FM1 / DX7 (not a kit) and RACK (`chordOn()`); 303S, STONE, SLICER keep one note. A note two held chords
share is cut by the last release (`s_chRef`); `s_chMtx` keeps the keys' task and `loop()` from crossing an on and an off. REC writes the
chord's notes on the step (not the strum; `fm1ChordRelease()` / `rkChordRelease()` give them the length). Runner metrics `chord`,
`strum`, `chordsndRC` (key RC's notes sounding), `chordnRC`, `fm1allnotes`; test `sim_hwv2/75_gamme_accords`.
The panel shows what the keys play (same day, "affiche l'accord / la note actuellement joué"): a frame under the lines, the chord
pressed last (named by `chordNameOf()`: C, Dm, G7, Bdim, Fmaj7, Asus4, Cadd9, E5...) and its notes, a note alone with its octave, ">" and
green while held, the last one kept after the release (`smPlayedScan()`; golden `gamme_joue`). **GAMME and BEAT close as soon as their
mode is left** (`s_smMode` / `s_bmMode`, FM1 / DX7 their track too; the owner: "si je sors du mode, sors également des menus F2 ou F3").

## BEAT — the sequencers' length and groove (2026-12-12, `src/beat_menu.inc`)

The owner: "pour tous les modes me permettant d'intéragir avec le séquenceur, je veux qu'un double clic sur F2 ouvre un menu de réglage de
beat, avec le 16 - 32 - 64 step, mais aussi des réglages de swing [...] pareil que celui de scale". HWV2: in a sequencer mode (`bmMode()`:
MF_SEQ, FM1 / DX7, RACK; not MASTER) F2 tapped does its job at once (REC...) and opens a 350 ms window (`s_bmF2At`, handleButton()'s
deferred path); a second SHORT tap (released within 300 ms, no joystick) in it undoes the first's job and opens the panel; a second press
held or with the joystick is F2's own hold (x2 / /2); a key, another button or an encoder detent in between cancels the window (so
"F2, a few pads, F2" is two REC toggles). The panel (GAMME's twin: B turned / JY the line, A turned / JX the value, B pushed the
next one, F2 or A pushed closes it, the keys keep playing; GAMME and BEAT close each other). Lines: PAS (the mode's pattern 16 / 32 / 64,
among 8 / 16 / 32 / 64 what the mode allows (`bmLenOk()`: DRUMS 8..64, FM1 / DX7 / RACK 16..64; SIREN / SAMPS / DRUM2 16), through `seqLenChange()` / `fm1LenChange()`, popups silenced; B pushed the next one, past the last the first), GROOVE (`kBmGrooves[]`: DROIT, SWING 16,
SWING 8, TRIOLET, SHUFFLE, PUSH, LAZY, DILLA, SAMBA: each 16th's offset in 16ths at 100 %), SWING (how much of it, 0..100 %, default 50),
HUMAIN (each 16th drifts +-0.12 x %, drawn again at each bar: `bmNewBar()`). **Every sequencer** (2026-12-18, the owner: "un système unifié de séquenceur,
que tous les séquenceurs puisse se régler via le double clic de F2"): `bmMode()` = MF_SEQ + FM1 / DX7 + RACK + **BEAT** (MODE_BEAT);
the first line is `bmLenKind()`: PAS (steps) or **MESURES** (MPC 1 / 2 / 4; BEAT's own 1..8 until BEAT was deleted, 2026-12-22), none in POLY ("PAR DRUM"),
GEST; the groove reaches the clock that was not the shared one: BEAT's events (`btSwingOf()` + `bmOffset()`). The second tap undoes the first's job through `bmF2Undo()` (a toggle
again; GEST's 3 play modes twice more; BEAT's REC that started the sequence stops it, `bmF2Snap()`). Kept in `g_set.groove / .swing / .human` and in projects.
The shared clock's tick takes each 16th's length from `bmStepFactor(step, joySwing)` (the rhythm modes' joystick swing added on the odd
16ths, as before); DRUMS's own grooves schedule with it (`dxStepTick()`). Runner metrics `bmopen`, `bmline`, `bmgroove`, `bmswing`,
`bmhuman`, `bmlen`, `f2wait`, `bmfactor` (the bar's 1st 16th's length x 1000); test `sim_hwv2/74_beat_f2`.
**METRONOME** (2026-12-19, the owner: "ajoute cette option dès qu'on peut rec, avec un réglage de volume, à 0% = désactivé"; picked:
while the clock plays, REC or not): the panel's last line in every `bmMode()` (`g_set.metro` 0..100 %, OFF at 0; a tight layout past 7
lines), `bmMetroClick()` from the shared step block on each beat: `audioMetroClick()` (2026-12-23, the owner: "même à 100%, on entend pas le métronome": it was DRUMS's closed hat at 0.4, short, under the DRUMS track's gain): a 1.2 kHz beep (the 1: 1.8 kHz) decaying over ~30 ms, mixed after the punch, before the speaker EQ, x the master volume (`applyMetro()`), BEAT's own events
(`btMetroClick()`). Metrics `bmmetro`, `bmclicks`.
**OCTAVE** (2026-12-19, the owner: "on intégrera la fonctionnalité d'octave dans F2 > Beat menu"): in the note modes (`noteLedMode()`:
FM1 / DX7 not a kit, RACK) the line before METRONOME (`BL_OCT`, `bmOctStep()`: `noteMap`'s octave -2..+1, A turned / JX, B pushed the
next); RACK's F4 is the modules' interface now (below). Test `sim_hwv2/99_beat_octave`.
**TAP BPM** (2026-12-25, the owner: "un menu ''tap bpm'', permettant de détecter et caler l'instrument par rapport à un rythme tappé"):
the line before METRONOME in every `bmMode()` (`BL_TAP`; the note modes' OCTAVE before it). On it a key (eaten in `handleNoteKeyAudio()`) or
encoder B at its PRESS is a tap (`bmTapIn()` -> `bmTapDo()` in `bmTick()`); A / JX the BPM by 1. The tempo from the 3rd tap = the mean of the
last 8 taps' intervals (a pause over 2 s or an interval off by 40 % starts a series; folded into 40..300); the clock playing (not under MIDI
clock), each tap from the 3rd puts the shared clock's nearest beat on it: early, `drum2LastStepMs` moved back; late, `g_clkHoldMs` delays
the next 16th once (`drum2LastStepMs` must never be in the future: `seqStepDue()`'s unsigned math read it as a huge lateness). The beat
only, not the bar's 1. Metrics `bmtaps`, `bmtapshift`, `bmtapline`; test `sim_hwv2/127_tap_bpm`.
**ARPEGE — the arpeggiator** (2026-12-21, `src/arp_menu.inc`; the owner: "je veux rajouter une arpègiateur, régler par un menu accèder
via un double clic de F4, similaire au menu de beat et menu de scale de F2 - F3"): F4 tapped twice in FM1 / DX7 (not a kit) or RACK (not
on a DRUMS / MPC / SIREN module: `arpModeOk()`) opens GAMME's twin (the 1st tap's octave given back, `s_arF4At` / `s_arF4Oct` in
`handleButton()`); lines MODE (OFF HAUT BAS HAUT-BAS ALEA ORDRE ACCORD), VITESSE (1/4 1/8 1/8T 1/16 1/16T 1/32), OCTAVES 1..4, GATE
10..100 %, LATCH (`g_set.arpMode / arpRate / arpOct / arpGate / arpLatch`, kept). Mode not OFF: the keys fill a held set (`arpKey()`
on the keys' task, a mutex; with GAMME's ACCORD the key's chord) instead of sounding; `arpTick()` (loop()) plays it on the shared clock's
grid while it plays, free from the first key while stopped (the first note at once), each note off after the gate; REC while playing
writes the arpeggio's notes on the nearest step (`arRec()`, the length from the gate), stopped the keys go to the cursor (step entry).
**F1's pause stops it** (2027-01-01, the owner: "quand je met sur pause, le pattern continue"): a key let go under the FX / punch grid lost
its release (`handleNoteKeyAudio()` returned): the arpeggiator held it for good, a plain note hung. `s_noteDown`: a release whose press reached a
note mode (FM1 / DX7, RACK, SERUM, ONDE) always gets through; at the pause the latched notes whose keys are up go too, and a target that
PISTES leaves out. Test `sim_hwv2/152_pause_arpege`. **It goes on outside its mode** (2026-12-22, the owner: "je veux que l'arpège reste actif même quand je sors du mode"): its target
(`s_arTgtMode` / `s_arTgtEd`, the first arp mode shown, then the one a key was played in: `s_arTakeReq`, the old one's notes off) keeps
arpeggiating its latched notes and its pattern (`arSeqTake()` by the target, shown or not; the menu too); leaving it drops the keys
held without LATCH; ARPEGE OFF stops it. Test `sim_hwv2/110_arpege_arriere_plan`. One panel at a time with GAMME / BEAT. Runner / bridge metrics
`arpopen`, `arpmode`, `arpnotes`, `arphits`, `arpline`, `arplast`, `arpsnd`, `arprate`, `arpoct`, `arpgate`, `arplatch`; test
`sim_hwv2/104_arpegiateur`.
**The arpeggiator and the sequencer** (2026-12-22, the owner: "les notes enregistré soit celle de base, modifié par l'arpègiateur ensuite"):
REC writes the keys' own notes (`arpKey()` -> `fm1RecordPress()` / `rkRecordPress()`, live or step entry), the arp transforms the pattern at
playback: `fmStepPlay()` / `rkStepPlay()` hand each note to `arSeqTake()` (held until its length, `s_arSeq`), `arpTick()` arpeggiates the keys
held + those notes (metric `arpseq`). **Held notes in step entry** (same day, "REC on, je maintient les notes, et je me déplace dans la
séquence à l'aide du joystick"): REC stopped, keys held, JX right = the notes this press wrote one step longer, the cursor after them, left
shorter (`fm1StepJoy()` / `fm1StepExtend()`, `fm1StepMask`; RACK `rkStepJoy()`; `stepJoyRepeat()`: 350 ms then 110 / 60 ms); no key held:
JX moves the cursor. Metrics `fm1maxlen`, `rkmaxlen`. **FM1 / DX7's sequencer screen** (HWV2, same day, "plus de place au séquenceur [...] on
peut tout supprimer au profit d'un nouvel affichage du séquenceur plus complet"): under the instrument (y 0..79 unchanged), `fmDrawSeqRoll()`:
an info row (pattern, step, REC / ARP, the cursor's notes), a piano roll of the 16 steps shown (the pattern's range, at least an octave; notes
as bars over their length, the sounding ones yellow, the cursor's step framed), an overview of the whole pattern; the status strip slim
(`g_stripSlim`: no BPM line, no F row, B1-B3 kept). Test `sim_hwv2/105_sequenceur_tenues_ecran` (golden `seq_roll`).
**The note keys' lighting** (2026-12-16, the owner: "supprimer le mode 303S [...] garder le mécanisme de touche qui s'illumine, réglable
dans le menu double clic de F2 [...] nuance de vert, nuance de bleu, nuance de rouge, arc en ciel [...] entre 0 et 100% pour les notes
actives et les notes qui vont être jouées"): 303S's keys for FM1 / DX7 (not a kit) and RACK (`noteLedMode()`, `noteKeyLeds()` in
beat_menu.inc, before the LED switch): a key held white, the note its pattern sounds now at NOTES JOUEES %, every note the pattern holds
at NOTES A VENIR % (a colour per note name in ARC-EN-CIEL), the rest dim. In those modes BEAT has 7 lines (`bmN()`): + TOUCHES (VERT BLEU
ROUGE ARC-EN-CIEL), NOTES JOUEES, NOTES A VENIR (`g_set.ledCol / ledAct / ledNext`, factory BLEU 100 / 45). The strips show code (r, g, b) as (g, b, r): `noteLedColour()` writes (b, r, g) (2026-12-17: BLEU lit green, ROUGE blue, VERT red). Runner `ledcol`, `ledact`,
`lednext`, `ledactn` / `lednextn` (the keys lit; -1 elsewhere); test `sim_hwv2/90_touches_notes`.

## MODE_HPCAL ("HP") — the speaker's calibration (2026-12-14, `src/modes/hpcal.inc`, AUTRE tab, HWV2)

The owner: "dans le mode DRUMS, certains éléments sonnent mal, agressent l'oreille [...] le haut parleur ne restitue pas de manière égale
[...] un mode de réglage, où on pourra jouer des sons, et à l'aide d'un micro branché sur l'entrée du synthé, vérifier le hp, et régler si
nécessaire un eq global pour le hp". A microphone on the input (input 1 / 2: B2, its gain: K4; no monitor, no gate). F1 MESURER: a sine
stepped over 29 points (100 Hz .. 12.8 kHz, 1/4 octave) REPLACING the output (`audioCalTone()`, x the master volume, the EQ bypassed),
each measured at the input by correlation (`audioCalMeasureStart()` / `Get()`: 150 ms settle, 250 ms; the floor at 1 kHz first, a point
under floor + 10 dB is not trusted); the curve relative to its 300 Hz - 4 kHz median, then `hcFit()`: the EQ (`SPK_EQ_BANDS` 14 peaking
biquads, Q 1.41, 125 Hz .. 11.3 kHz half an octave apart) fitted to the target (B3: PLATE, or DOUCE = -2 dB an octave above 1 kHz), cuts
to -12 dB, boosts to +3, none under 200 Hz nor where the curve fell 10 dB (the speaker's roll-off). F4 VERIF: the same sweep through the EQ. F2 a pink
noise, B1 the selected band's sine, the keys DRUMS's 16 drums (`dxHit()`): to listen with F3 = EQ ON / OFF (held 1 s: all at 0 dB).
K1 the band, K2 its gain (by hand), K3 the test level. The EQ: audio_engine.cpp's "SPEAKER EQ AND CALIBRATION" section, `applyCalTone()`
then `applySpeakerEq()` after the punch, before the limiter, on every output (one DAC) except PARAM's JACK SEUL (`audioSpkEqSpeaker()`);
kept in the flash ("grvep"/"spkeq", `hcLoad()` at boot). Runner `spkloop DB HZ` (the output heard back through a 250 Hz high-pass and a
resonance), metrics `hcmeas`, `hceqmin`, `hceqminhz`, `hceqon`, `hcvermax`, `hcmeasmax`, `hcstate`, `hcver`; test `sim_hwv2/79_hp_calibrage`.
**The microphone's level is set alone** (2026-12-15, the owner: "le test est fait avec des sons bizarres, l'entrée est trop boostée"): F1
first plays 1 kHz and moves the PGA (3 dB steps, 3 tries) until the tone sits near -20 dBFS at the input (`kHcAimDb`, `hcPga()`, state 4,
`audioCalMeasurePeakDb()`); a point that clips is measured again 9 dB lower; the levels are stored minus the PGA's dB. The tone fades out
and in at each new frequency (`g_calHzCur`). The simulator's PGA: `g_simPgaDb` (micro.inc's stub of `codec_es8388_input()`) scales
`spkloop DB HZ [GAIN_DB]`'s feed. Metric `hcgain`; test `sim_hwv2/83_hp_gain_auto`.
**The report** (2026-12-15, the owner: "que tu puisses en lire le rapport afin de comprendre quels sont les défauts de mon haut-parleur"):
each point also gives its 2nd / 3rd harmonics and the rest (all the input but the tone: noise, harmonics, rattle), correlated in the same
pass (`audioCalMeasureHarm()`); a sweep's end keeps the report in the flash ("grvep"/"spkrep": the last MESURE and the last VERIF, written
only when the owner runs a sweep) and prints it as `[HPREP]` lines; **the bridge's `hcreport` prints it again, read only** (nothing
played or written: the way to read the owner's speaker without running the sweep). Per point: the level vs the 300 Hz - 4 kHz median,
H2 / H3 / the rest in dB under the tone; the header the test level, the volume, the PGA, the floors, the EQ.
**The protection** (2026-12-15, from the owner's report: under ~600 Hz H2 / H3 within 0..10 dB of the tone even at -18 dBFS, the cone at
its end; a narrow +9..+14 dB resonance at ~6.4 kHz the half-octave bands miss; +14 dB at 1.6 kHz; the measure itself weak: PGA at +24,
ref -46.5 dBFS, points scattered +-6..10 dB between sweeps): fixed stages after the 14 bands, on / off with the EQ (F3; MESURE bypasses
them, VERIF hears them): a 4th-order Butterworth high-pass at 480 Hz (`g_spkHpHz`), peaking cuts -8 dB Q 4 at 6.4 kHz and -6 dB Q 2 at
1.6 kHz (audio_engine.cpp, `spkProtMake()`, `audioSpkProtResponseDb()`, included in `audioSpkEqResponseDb()`). The fit counts them and
never undoes them (the bands give `min(c - P, max(c, 0))`), no boost under 1.25 x the high-pass; an EQ saved before (`HcSaved` ver 1)
is fitted again at boot from the report's MESURE (ver 2). The headphones share the DAC: they lose the bass too, except with JACK SEUL.
**PARAM's EQ SPK / EQ JACK pages** (2026-12-16, the owner: "j'ai l'impression que le paramètre n'est pas actif [...] 2 menu : EQ SPK et EQ
JACK qui ouvriront de quoi correctement et constament régler ces sorties là"; replaced the three HP cards of 2026-12-15): each output its own
EQ (`AudioOutEq`, `audioOutEqSet(which)`: a 4th-order high-pass, a low shelf, two peaks, a high shelf), **always on** (MODE_HPCAL's F3 now
switches only its fitted bands; MESURE bypasses everything, `audioSpkCalBypass()`). **One DAC feeds both** (the speaker plays LOUT1, the
headphones' left too): the speaker's EQ plays while the speaker is on (the headphones hear it then), the jack's only with SORTIES = JACK
SEUL (`audioOutEqLive()`; the page says which plays). `src/modes/param_eq.inc` (after hpcal.inc): cards 10 / 11 open with JX right, B1 or
encoder B pushed; the curve (the output's whole EQ), the lines (SPK: ACTIF, COUPE-BAS OFF / 60..800, MEDIUM / its Hz (1.6 k), AIGUS / its Hz
(6.4 k), BRILLANCE 10 k, CALIBRATION = F3; JACK: ACTIF, COUPE-BAS OFF / 20..200, GRAVES 120, MEDIUM / its Hz, AIGUS 6 k), B1 back, B2 A/B
(heard without any EQ, not kept), B3 the page's factory values, F4 the line's; the keys play DRUMS's drums. `g_set.spk*` / `jk*`; a change of
the speaker's refits MODE_HPCAL's bands 0.8 s after (`hcProtRefit()`). Runner metrics `parhp`, `parhi`, `parmid`, `pareq`, `pareqline`,
`pareqab`, `pareqlive`, `parspkon`, `parjkon`, `parjklo`, `parjkmid`, `parjkhi`, `parjkhp`, `parspkmidhz`, `parcal`.
Bridge `nvsstat` (the NVS's entries, spkrep's size); test `sim_hwv2/89_hp_protection` (kick -21 dB, 1 kHz -1.3 dB, the cards).
**No K popup over the mode's own values** (2026-12-22, the owner: "éviter la redondance de pop up de réglage de K1-4, si les infos
sont déja affiché à l'écran"): `potPopupOnScreen()` (main.cpp, before `drawPotPopup()`): FM1 / DX7 (not the bank browser / an SD kit),
RACK, DRUMS, SIREN, MPC, GENE, POLY, SAMPL, LOOP, GRANU, SLICER, BEAT draw no popup while no overlay / menu is open; a mode added that
draws K1-K4 goes in its list. Runner `potpopup`; test `sim_hwv2/109_pas_de_popup_k` (also: no B1 page 1/2 under a grid overlay, FX /
punch..., the page forced to 1 there and given back at its close, `hwv2QuickTick()`).
**A classic curve (2026-12-22**, the owner: "ça forme des creux quand je réduit certaines bande de fréquence, je veux un lissage global
basique, une courbe classique"): the bells are wide (`kOutEqQ` 0.7; the speaker's were Q 2 / Q 4: a cut dug a notch) and the speaker's AIGUS is
a high shelf from its Hz (`AudioOutEq::hiQ` 0 = a shelf), as the jack's: lows / a medium bell / highs. Factory MEDIUM -3, AIGUS -4 (were -6 /
-8 narrow): a settings saved before keeps its values (B3: the page's factory). MODE_HPCAL's fit counts them (VERIF ~3.4 dB worst, was 3.0).

## GEST, GEST2, MIDI on HWV2, RACK's Delay (2026-12-14)

**GEST** (the owner: "supprime le mode GEST2, met le mode gest sur une grille 4*4 uniquement, et remplace SAMP par DX7"): the rows are
`kGestSi[]` = DRUMS (since 2026-12-17 the real DRUMS, MODE_DRUMS2, and its own 8 patterns: the owner, "dans GEST > DRUM, je n'accède pas réellement au menu DRUMS"; drums2.inc's `dxGestPick()` / `dxGestClear()` / `dxGestCopy()` / `dxGestLiveNext()`, main.cpp's `gestFilled()` / `gestActive()`; DRUM2's bank is no longer reached from GEST; runner `dxfilled`), SAMPS (since 2026-12-16, in 303S's place: "supprimer le mode 303S, remplacé par SAMPS dans GEST"; 303S is off the menu,
MASTER's 303 track no longer opens it: structure/CLEANUP.md 2.9), FM1, DX7 (`SEQ_FM2`; a double tap opens it: `fmOpen(gestDrillFm)`); `gestSelRow` / `gestCopySeq` hold
the sequencer, not the row; HWV2 shows 4 patterns a row (`gestCols()`; no B1 half page), LIVE cycles those 4. In a mode opened from GEST (a double tap), B1 held 0.5 s goes back to GEST as encoder B's push does (2026-12-16; B1 then acts at
its release, `hwv2QuickTick()`'s `s_bhG`). GEST2 (MODE_DR2) is off
the menu (structure/CLEANUP.md 2.6). Runner metrics `gestdx7pat`, `gestfm1pat`, `gestsel`, `gestcol`, `fmed`; test `sim_hwv2/77_gest_4x4_dx7`.
**GEST SONG** (2026-12-17, proposition 09; the owner picked GEST for it and dropped a common sequencer model): F2 cycles LOOP / LIVE /
SONG (`GestPlayMode`). `src/modes/gest_song.inc`: a song is at most 32 scenes (`GestSongStep`: a pattern per row, 1..16 bars). Encoder B
moves the cursor (stopped: the scene applied at once). A key sets the scene's pattern for its row. B1 AJOUT, B2 SUPPR, B3 MESURES. While
playing, `gestSongBar()` (the shared tick at step 0) moves on at the scene's last bar; `gestSongLoopTick()` applies the cursor's scene at
the start. In projects (`kPj[]` "gestSong"). Runner metrics `songn`, `songcur`, `songpos`, `songbars`, `gestmode`; test
`sim_hwv2/92_gest_song`.
**MIDI on HWV2** (the owner: "le mode midi n'a pas le même mapping des touches", "pas de système 1/2 2/2", "B1-3", "R1-3 [...] pour le
midi", "double clic sur F3 [...] le scaling"): the NOTES layout and the GAMME (`midiModeKeyNote()` through NoteMap, midiOctave 4 = C3 at the
bottom-left), F keys through the normal path (F2 the CC page, F3 FX / twice GAMME), B1 / B2 the octave, B3 sustain latched
(`midiModeBtn()`; in the CC page: B1 the line, B2 / B3 the value), R1-R3 send `midiPotCC[0..2]` (`midiRKnob()`, no catch, not the macros),
K1-K4 `midiPotCC[3..6]`. Metrics `midisel`, `midioct`; test `sim_hwv2/78_midi_hwv2`.
**RACK's Delay keeps the dry** (the owner: "si je mets mix à 100%, je n'entends plus le signal original"): `DLY_DRY_KEEP` (GrvEP-fusion in
`fx_modules.*`), set by rack_graph.cpp: Mix = the echoes' level, the input always whole (the master FX DELAY keeps its crossfade). **Fb up to 1.5** (2026-12-15, the owner: "laisse moi régler le FB du delay à 1.05", then "à 1.5"): the module's feedback an int32 (`fb_`, 49151 max), past 1 the line's input soft-clipped (`fbw()`: x - 4/27 x^3): the echoes grow to a bounded level (sim: peak steady from 10 s to 40 s, no clip), the master DELAY still capped at 31000. Test
`sim_hwv2/76_rack_delay_sec`. **DL = the engine's Delay2 since 2026-12-15** (the owner: "optimise notre delay, fait un module Delay2 optimisé afin que je puisse
comparer les 2 modules", then "je ne vois pas la différence [...] remplacer delay par sa version optimisé"; after esp_audio_effects was
measured and not taken: its Freeverb stereo 354 us vs our plate 193, its delay 33 us but mono, 180 KB of PSRAM, fb <= 0.95, closed binaries,
no simulator): engine `Delay2` (`T_DELAY2` 89, GrvEP-fusion in `fx_modules.cpp`, derived from `Delay`), **the same output bit for bit**;
while the time stands still (no glide, no Time cable) and is longer than a block, the block's reads are one contiguous span of the line
(`DelayLine::read_span()` / `write_span()`, GrvEP-fusion) into internal RAM, Hermite computed there only on a fractional time (RACK's Time
moves by 10 ms: whole samples, a plain copy), else Delay's own loop. Board (4 notes, a saw, the delay on row M): +550 -> +280 per 10000 of
the block (80 -> 41 us), a fractional time 75 -> 55 us, ping-pong 113 -> 66 us. `MOD_DELAY2` ("D0", "Delay ref") = the ORIGINAL engine
Delay, off the menu, kept for test `sim_hwv2/82_rack_delay_optimise` (DL then D0: the same measures). The master FX grid's DELAY still uses
the original.
**RACK's Reverb (2026-12-15**, the owner: "pareil que pour delay, je veux pouvoir régler Reverb > dec à 1.2, et faire en sorte d'optimiser
le module"): Dec up to 1.2 (`decay_` an int32 to 39321; past 1 the tank's two feedback points soft-clipped at +-0.25 of full scale, `dm()`
/ `fbw()`, GrvEP-fusion: a bounded drone; under 1 bit for bit as before); test `sim_hwv2/84_rack_reverb_dec`. **The cost was the flash**:
`Reverb::tank()` (`inline`, ~4 KB) was left out of line by GCC, in the flash; now `SC_HOT` (IRAM): board, RACK, 4 voices, the reverb
+0.201 -> +0.121 of the block (Lo +0.145 -> +0.067, stereo +0.25 -> +0.15), the same output bit for bit, internal free at "I2S running"
47.0 KB. Measured with `-DENGINE_PROFILE` (the `SEC_MARK()` counters `g_sec_prof[]`): the lines' reads by spans (as Delay2) and the
all-passes in internal RAM changed nothing. Other engine `process()`es are still in the flash on purpose (`SC_HOT_X`, the IRAM's
budget). Then (the owner: "optimise aussi Hadamard, Glitch et Erosion"): **Hadamard's and Erosion's `process()` in IRAM** too (board, the
module on row M after a saw, 4 keys: HD +0.171 -> +0.06, ER +0.081 -> +0.034; **back in the flash on 2026-12-24**: the heap, see REC's loop tracks); Glitch (GL) and DGlitch (GX) gained 0.027 / 0.024 but
with all four the internal heap fell to 8.8 KB in RACK / SAMPL (the zone where card writes failed): they stay in the flash (`SC_HOT_X`,
engine/dsp/config.h's note). Internal free at "I2S running" 47.0 -> 42.2 KB, 12.6 KB in RACK / SAMPL. **Every KB of IRAM is a KB of
heap less: read `heap` in SAMPL after such a change.** The master FX REVERB is the same module
(`kFxCostUs[2]` 190 -> 115 us, scaled). `rack_prices.inc`'s RV scaled x0.6 by hand (rerun `tools/rack_cost/` to measure it).
**RACK's IN (Input)** (2026-12-15, the owner: "un module Input, qui est l'entrée audio du synthé"): `MOD_INPUT` ("IN"), SOURCE family, always
shared (like FM1): Lvl 0..2, In 1 / 2, Gain 0..24 dB (the codec's PGA). GrvEP's module `grv::InputIn` (`src/grv_input_in.h`, id 123,
registered in RACK's engine) reads a 512-sample ring that `audioInputBlock()` fills while a rack holds an IN (`g_rackInput`; the rack is
then rendered continuously); micro.inc's `rackInputPoll()` (from `loop()`, in RACK) sets the codec's input and PGA, no gate, no monitor,
digital gain 1. Board: IN alone 0.45 of the block, no clip. Runner `micin`; test `sim_hwv2/85_rack_input`.
**The automation in RACK keeps its module** (2026-12-15, the owner: "quand je fais une automation d'un paramètre pour un module, ça affecte
les potards au global et pas le paramètre du module en question"): `AutoCtx` (src/auto_rec.inc) had no RACK selection, so a lane replayed
on whatever module was selected. It now holds the module's id (`rkId_`: found again at each replay, so inserting / deleting others does
not move it; deleted: nothing edited), its page, LIER, and the cursor (the FM / STRINGS cell); a replay does not light the screen's K cell.
Test `sim_hwv2/86_rack_automation_module` (it fails without the fix).
**The same for every mode** (2027-01-01, the owner: "si j'automatise un K1-4 d'une page spécifique de paramètres, je veux que ce soit le paramètre
spécifique qui soit automatisé [...] (constaté dans ONDE)"): `autoSelAt()` (auto_rec.inc) lists the variables that pick K1-K4's parameter in each
mode (ONDE, SERUM, DRUMS2, MPC / MPC2, SLICER, GENE, SAMPL, GRANU, LIGNES) and the lane keeps an FX cell's page too. **A mode whose K1-K4 change
meaning needs its line there** (and in `autoSelSame()` when some do not count). Test `sim_hwv2/151_automation_page`.
**More modulation targets** (2026-12-15, the owner: "les modules de RACK ne peuvent pas moduler certains paramètres, comme LFO > Glitch
density"): FL Res, TR Dpth, EQ Mid, RG Freq, CP Thr were listed as targets and did nothing (no engine cable there); now realised, and added:
TR Rate, EQ Low / High, PH / FG Rate Dpth Fb, DL Time Fb, RV Dec Size Damp, HD Dec Damp, ER Freq Wdth, GX Dens (rack.c's `info[]` lists, 4
at most a module; `rack_depth_unit()`: a rate / frequency in octaves, the rest in %; rack_graph.cpp's `depth_target()`). The engine reads
them once a block: `BlockMods` (engine/core/module.h, GrvEP-fusion): a module's `set_param()` keeps the base, `apply_param()` is its old
setter, `bm_.run()` at the top of `process()` adds the cable's last sample (full scale = the parameter's whole range) and calls the setter
only when the value moves; no cable, bit for bit as before. DL Time uses the engine's own per-sample modulation (`DLY_TIME_MOD` = its time,
200 ms at most). RV Damp's cable is inverted (the knob darkens). `run()` is `noinline` (it and the setters stay in the flash): inlined into the IRAM `process()`es they took ~9 KB of IRAM, the board's heap fell to 9 KB in RACK / SAMPL (43.2 KB at "I2S running" and 13.7 KB there with it). Test `sim_hwv2/87_rack_modulation_cibles` (each target without / with a
slow square LFO).

## The master volume applied once, at the mix (2026-12-26)

The owner: "Le synthé grésille parfois quand je tourne le potard de volume en même temps que je joue qqch". Each engine took the volume
in its own level (the engines' VoiceOut `VO_LEVEL`, Felucca / DX7 / RACK / SIREN / METAL per block, the pad blobs, the sample keys), so a
turn stepped every level at its block's start (a zipper; sim: the largest second difference 188 for 10 held) and re-sent the drums' and
sample keys' blobs (bursts into the Pads' 32-deep queue). Now `g_masterVolume` stays at `kVolRef` 0.7 (main.cpp's kVolUnity) for every
engine; the real volume is `g_volReal` (`audioSetVolume()`), applied once, ramped a sample at a time (~5 ms, `g_volGainCur`), in
`audioEngineRenderBlock()`'s mix loop (before the clamp and the master FX: the same place in the chain, the same sound at a steady
volume). After the mix the real one is read: the metronome, HP's tone, `recGain()` (the recordings as at 100 %); the loop's tracks
(`stemBuild()`) are taken before the mix's gain (`g_outBoost` alone). `audioMasterVolume()` = `g_volReal`; the T303's own level is
relative (`t303Volume()`); main.cpp re-sends the sample keys only when the mode's local level moves; SAMPL's `micVolFollow()` follows
the samples' level only. **A new engine or voice: take `g_masterVolume` (= the reference) as before, never `g_volReal`.** Test
`sim_hwv2/136_volume_sans_gresillement` (jump 188 -> 7 across 1.0 / 0.5 / 1.5 / 0.3 jumps; a kick at 0.5 = half).

## MONO: PARAM's CANAUX AUDIO (2026-12-27)

The owner: "Je veux pouvoir régler dans paramètres mono ou stéréo pour alléger un peu le cpu". PARAM's 15th card (HWV2; `g_set.mono`,
factory STEREO; `audioSetMonoOut()` at once, and from `grvSettingsApplyOutputs()` at boot). audio_engine.cpp (the MONO comment above
`filtChunk()`): `g_monoBlk`, read once a block; the mix loop folds `(L + R) >> 1` (MICRO's monitor and DUO included) onto both sides;
then one channel: `applyMasterFx()` keeps `l` alone (each hand-written FX its left side; FOLD, COMB and F3's mono pairs FILTER / SAT /
COMB their left instance; a stereo module (`runStereo`) gets `l` on both inputs and its two outputs averaged: a chorus, a phaser, a
ping-pong folded, the phaser ~2 dB lower), `eqRunMono()` (IRAM), the limiter's mono branch. GrvEP's DRIVE (`grv_drive.h`, `run<true>`)
and TAPE (`grv_master_fx.h`) compute one side whenever both inputs are the same buffer (a RACK row feeding one input too: bit for bit as
before). Our own right-side states are kept equal to the left ones, so a switch back to STEREO is seamless there; an engine module's right
instance (a mono pair) restarts from where it stopped (a small click on the right is possible at the switch). The punch, the metronome,
HP's tone and the output gate stay as they were (both sides equal in MONO). F3's admission counts FILTER / DRIVE / TAPE / COMB / SAT at
0.55 in MONO (`fxMonoScale()`). HWV2's speaker plays the left channel only: in MONO it also gets what was on the right. **The saving**: PC
(the runner's `prof`), the master with FILT DRIVE TAPE SAT RESO CRUSH 28 -> 18 us a block (-36 %); the board not measured yet: expect
about half of the speaker's EQ (~100 us a block, always on) and of those FX (DRIVE ~320 -> ~170 us), nothing on the voices. Runner verb
`monoout 0|1`, metrics `rmsr` (the right channel), `side` (L - R's RMS), `parmono`; the bridge's `monoout` (not saved, back at `end`);
test `sim_hwv2/139_mono`.
**The runner's `prof`** (same day): the stage profiler (`audioProfTake()`, the bridge's `prof`) has a clock in the simulators too
(`prNow()`: nanoseconds x 0.24, as the board's 240 MHz cycles): `prof [TAG]` prints the render's stages since the last one, in this PC's
microseconds: to compare two settings, never to read as the board's figures. **Not in the web build** (`!__EMSCRIPTEN__`): its render
runs in an audio worklet, where steady_clock's clock (`performance.now()`) does not exist: the worklet died at its first block and the
web simulator was silent (caught before the release by a headless Chromium check: `Module._grvAudioBlocks()`, ~690 a second). **Any
clock or browser call added to the render must stay out of the web build.**

## The tracks' cache (2026-12-27; the optimisation work's plan and figures: `structure/OPTIMISATION.md`)

The owner: "dès qu'on veux quitter le mode et garder le son, mettre en cache le mode gourmand si jamais on veux accéder à un autre
modes". **`src/freeze.inc`** (audio side, included by audio_engine.cpp before the render): 6 units (`FRZ_U_*`: FM1, DX7, RACK, SERUM, SIREN, the
drums' bus = DRUMS + DRUMS2 + MPC + MPC2); a unit's blocks are recorded over one loop, after its bus gain and before the master FX, in ADPCM
(8 bits a sample while it leaves as much memory for the others, else 4) in 8 KB pages of the free PSRAM (88 KB kept) then of the arena (150 KB kept),
the seam blended over 11 ms; played, the loop is written INTO the unit's own blocks (the engine faded out), so the mix, MASTER's gain / meters
and REC's tracks need nothing new. **`src/freeze_ui.inc`** (`frzTick()` each loop() pass, `frzStep()` in the step block): `frzInfo()` gives a unit's
loop (steps, whole bars, 128 at most) and a **signature** of all that makes its sound: a change anywhere drops the loop, no edit has to be reported.
**A mode's new sound state must go into its signature** (else a stale loop is heard in the background). Stable for a bar -> recorded (in the mode
too, no key played); in the background, AUTO and the load over 62 % for 60 ms (`audioLoadFast()`) -> heard, one unit every 120 ms, its sequencer asks
for no note (`frzMuted(u)`, in each sequencer's step), the notes held cut 30 ms later (`frzSilence()`). Its mode entered: the engine warms up unheard,
the notes under way started again (`fmChase()`, `rkChase()`), until the bar's end or a key (the drums at once). The loop's place is checked at each
bar against the grid (3 ms: moved, faded). Not cached: the arpeggiator's target, a mode placed in RACK, an IN module, FM1's kits, a loop over 128
steps, an external MIDI clock. The random parts (50 %, HUMAIN, free LFOs) repeat while cached. Memory asked elsewhere (`audioFrzGiveBack()`:
audioModeMem(), RACK's graph, an FX cell, GRANU) takes the loops back. PARAM's **CACHE PISTES** AUTO / NON / TOUJOURS (`g_set.cache` 0 / 1 / 2). MASTER
frames a cached track's pattern; DIAG's CACHE line. Runner / bridge `cachemode N`, metrics `frzfm1..frzdrums`, `frzon`, `frzkb`, `frzswaps`, `frzmode`, bridge
`loadfast`; test `sim_hwv2/145_cache_pistes`. **Board (2026-12-31)**, FM1 + DRUMS patterns in the background, MASTER: before, render ~1350 us of 1451,
27..83 dropouts a second; now 0 dropouts, ~770 us once cached. Three tracks + RACK entered 3 s after PLAY still overload until the loops are taken.
**Placement (same day)**: the mix, the limiter, the cache's code and tables, the Pads / Sampler `process()` (~200 -> 130 us a block) in IRAM; the global-scope
Osc back in the flash. **A static SC_HOT function called once is inlined into its flash caller: `noinline` on it** (SERUM's voice loop was in the flash for
that; ONDE's went from 440 to 250 us). loop()'s stack 14336, audio2's 4096 (board: 8.6 / 2.2 KB never used). Internal free after boot 20 -> 23 KB, 16.6 at least
over a tour of 24 modes.
Same day: the mix loop adds only the sounding sources (`mixAdd()` / `mixOut()`), `Engine::gc()` returns at once with nothing to free (`gc_want_`,
GrvEP-fusion), the speaker's EQ computes one side when both are equal; TinyUSB's network / DFU / audio-card drivers out of the link
(`src/usb_trim.c`; `CONFIG_TINYUSB_AUDIO_ENABLED` off). **The firmware under QEMU** (`env:hwv2-emu` in `emu/emu.ini`, `tools/emu.py`, `emu/README.md`): the real code, tasks and heaps
without a board; not a clock.
**Clearing a pattern keeps BEAT's settings** (same day, the owner: "quand je supprime un pattern, je veux garder les paramètres que j'ai set-up
dans le menu F2 > beat"): its length, POLY, groove stay, in every sequencer and GEST (`dxPatEmpty()`; GENE's `dxGestClear()` still resets all); test
`sim_hwv2/144_effacer_garde_beat`.

## MODE_ONDE and MODE_JAM (2026-12-31)

**ONDE** (SYNTH tab; `src/modes/onde.inc`, `src/onde_dsp.inc`, `src/onde_params.h`). The owner: "le repliage de wave shape proposé par le mode 303S, j'aimerais
un mode me permettant de manipuler les formes de ce que je joue sur les touches tout en les visualisant [...] copier le moog grandmother". GrvEP's own code after
that instrument's signal path: 2 oscillators (triangle > saw > square > pulse, osc 1's phase bent), sync, linear FM, ring, noise, **a folder** (gain + offset into a
folding curve = one of SERUM's 8 wavetables), a zero-delay 24 dB ladder, a 6 dB high-pass, one ADSR, one modulation oscillator (S&H too), a spring
reverb (PSRAM). Mono / 4 voices, twice the rate only where harmonics are made; ~130 us a voice on the board. Bus MIX_SYNTH (MASTER's track "ONDE"), governor,
cache unit FRZ_U_ONDE. 36 values in 9 modules (K1-K4); the joystick's X the module, its Y the preset (16); a key held: JX bends, JY up folds more; B3 MUTER (random moves; **held**, 2027-01-02, the owner: a compass: the joystick up NORMALISE
(`odNormalize()`: a third of the way to a classic sound), right 30, down 60, left 100, a push = `odMutateBy()`, each value that far towards a random one; `odBtnHold()`, metric `odcompass`, test `153_onde_boussole`),
F4 held ORIGINE. **Since 2027-01-01** (the owner: "utiliser l'encodeur pour le choix de pattern, affin de libéré B1 et B2, pour accéder à des presets et
changer de page"): encoder B the pattern (pushed SUPPRIMER PAT, turned while pushed the module), B1 the presets' list (`odList`: B turned / the joystick,
heard at once; B1 or B pushed OK, B3 or A pushed gives the former sound back), B2 the next module; F1-F4 drawn on y 144 over the slim strip
(`g_stripF`, `hwv2FRow()`; SERUM has none yet). Metrics `odlist`, `odpat`. Screen: the wave computed with the voice's own values now
(`odWaveAt()`, cyan) and a real cycle out of the filter (`audioOndeScope()`, yellow). Its sequencer = rack_seq.inc a third time (namespace `ondeseq`). Runner
`ondepreset N`, `ondeset P V`, metrics `od*`, `frzonde`; test `sim_hwv2/146_onde`.
**JAM** (SEQNC tab; `src/modes/jam.inc`). The owner: GarageBand's drummer, "Loud / Soft and Simple / Complex [...] en utilisant les touches du clavier avec
par conséquent 16 patterns". The 4 x 4: left to right simple .. complex, bottom to top soft .. loud (the touch too: rim, open hats, ride, crash). 8 styles
(encoder B, `kJmStyle[]`: a line of 16 characters a part, the column each hit comes in at), K1 BREAKS K2 CHARLEY K3 SWING K4 VARIATION. **The buttons** (same
day, the owner: "B1, B2, B3 [...] manipuler, sauvegarder et supprimer les patterns. Et les fonctions F1, F2, F3, F4 pour play, variation, fx, et drums
modification"): B1 the next of the kit's 8 patterns, B2 SAUVER (`jmSaveTo`'s picker: B1 / B / joystick / the two top rows of keys, B2 or B pushed OK, B3
cancels), B3 SUPPR (the common popup, `fm1ClearSi` 10 / 15), F2 a variation (twice: BEAT, `jmVaryUndo()`), F4 DRUMS2 / DRUMS on the pattern (GEST's drill,
`gestDrillBack` = MODE_JAM); encoder B pushed the other kit. **JAM only rewrites an empty pattern or its own draft**: `JmRec` keeps a checksum of what it
wrote and its settings (they come back with the pattern); saved, made by hand or edited in DRUMS, a pattern is left alone and the next groove goes to
another one (`jmDraftSlot()`). Metrics `jam*` (`jamstate` 0 empty 1 draft 2 saved 3 by hand, `jamsave`, `jamfilled`); test `sim_hwv2/147_jam`.

## MODE_TRACKS ("PISTES") — 4 modes = the 4 tracks of a project (2026-12-31, `src/modes/tracks.inc`)

The owner: "un système de menu carrousel où j'aurai accès à uniquement 4 modes différents [...] visualiser en amont le mode via un screen du mode [...]
différents assemblages de 4 modes que j'entends uniquement entre eux [...] plusieurs templates de projets musicaux". SEQNC tab's last item (HWV2). 8 projects
of 4 modes (`PsMem ps`, NVS "grvep"/"tracks" and `kPj[]`), each remembering its tracks' patterns and its BPM. While on (`g_psOn`: from the entry to F4
SORTIR): `psGated(mode, ed)` is asked by every sequencer beside `frzMuted()` (**a new background sequencer needs that line**, and its `*Frz()` / `frzGated()`):
only the project's modes, the mode shown, JAM's kit and a rack's mode modules ask for notes; the menu's gestures of any other mode come back to the carousel
(`psMenuCatch()`), from the carousel they open the menu. Encoder B / JX the track, B pushed / F2 in, keys: row 1 in, row 2 mute, rows 3-4 the project,
K1-K4 the levels (MASTER's), JY the pattern, B1 next project (at the bar), B2 CHANGER, B3 MUTE. The screens: 4 x 8 KB of PSRAM (4 bits a pixel), captured by
the display task (`psCapture()`, every 1.2 s in a track's mode), before that `src/mode_shots.inc` (**`python3 tools/mode_shots.py` after a mode's screen
changes**; a mode added to `kPsKind[]` too, append only), drawn at 3/4 in MEDIA's photo buffer (`psCompose()`). **A world of its own** (same day, the owner:
"je veux que PISTE soit isolé [...] si je rentre dans un mode, je n'entende pas le mode piste, et si je ressors, je ressors dans le menu principal"): a mode
picked in the menu or F4 leaves PISTES (`psLeave()`: the transport stops, outside's BPM and pattern numbers come back); outside, once PISTES was used, only the
modes opened from the menu are heard (`psMain`, `psMenuPicked()`). The patterns' notes and the sounds themselves are shared. **A mode entered again keeps its
settings** (test `149_reglages_au_retour`): FM1 / DX7 loaded their instrument at each entry, K1-K4 back to its own (`audioFeLoadedIs()`); a K turn left over
from the mode before is dropped in `switchMode()`. A button that opens a mode must do it from the
tick (`psAsk`): `handleButton()` sends the release to the mode then current. Metrics `pst*`; test `sim_hwv2/148_pistes`.

## The shared clock catches up (2026-12-23)

The owner: "avec FM1 > ACID 303 + MPC2, on entend des saccades. j'aimerais un mécanisme de rattrapage, même si le cpu bug ou quoi, rester
dans le rythme malgré les instabilités de calculs". The steps run in `loop()` (`seqStepDue()`): a pass late by more than a step used to put
the grid at "now", so every later step, and MPC's loops (their position from `drum2LastStepMs`), moved by the lateness. Now the grid is kept:
the missed steps play at the next passes (one a pass), the rhythm goes on where it was; only a stall past 250 ms starts the grid again from
the resume. Board, FM1 pattern + MPC2's loop B (2026-12-23): 0 dropouts, steps 5-12 ms late at worst, load 0.72, core 0's audio2 job up to
100 %+ at moments. The runner's `stall MS` holds `loop()` back for the next MS of the waits (the audio and the clock go on); test
`sim_hwv2/122_horloge_rattrapage`. Not done: notes given a time stamp and placed in the audio block they belong to (each engine's queue
would need one), which would remove the remaining jitter of a late `loop()`.

## Crash log, watchdog, dropped commands (2026-12-17, proposition 13)

`src/crash_log.inc`: `crashLogBoot()` (end of `setup()`). After a PANIC / INT_WDT / TASK_WDT / WDT / BROWNOUT reset it reads the
framework's core dump summary (ELF in the `coredump` partition), prints `[CRASH]` lines, writes `/CRASH/CRASHnnn.txt` (SdWriteGuard),
erases the dump and shows "CRASH PRECEDENT". DIAG shows `CRASH:` and `DROP:`. The bridge's `crashtest` aborts on purpose; that crash
(an RTC_NOINIT marker) is printed but never written to the card. The audio task is on the task watchdog (`esp_task_wdt_add()`, reset
each block, 5 s, panics). `audioCmdDrops()` counts failed posts (`padsSetBlob()` / `padsSetParam()`, a full FM queue); bridge metric
`cmddrops`. Not yet tried on the board.
**The speaker EQ's cost** (same day): the bridge's `prof` showed the render's `tail` at ~207 us a block, mostly `applySpeakerEq()`.
Its `eqRun()` now runs stereo-interleaved in 128-frame chunks, in IRAM on the board (`noinline IRAM_ATTR`), same arithmetic
(tests 79 / 83 / 89 unchanged). `rack_prices.inc`'s modules were remeasured on the board the same day, before that fix (so `kRkIdle` keeps its 2026-12-12 value, put back by hand): rerun
`tools/rack_cost/` (or at least the EMPTY idle, `kRkIdle`) once it is flashed.

## MIDI: USB and HWV2's jacks (2026-12-04)

The owner: "FM1 entrée : joué les notes du synthé ; MIDI entrée : coloré les touches concerné ; FM1 et MIDI sortie : envoyé les
notes/potards/joystick joué", on USB and the jacks. `midiService()` reads USB in every mode now (MODE_MIDI's own LaunchPad reader went:
CLEANUP 3a5) and the jack (`midiDinRead()`); MODE_MIDI's route MIR_NONE only fills `midiInVel` and its LEDs light the key that sends each
note (`midiModeKeyNote()`); FM1's received notes go through `fmNoteOn()` (kits). On HWV2 the received notes light keys only in the NOTES layout (2026-12-22: a held note lit SIREN's pads; metric `midiheld`, bridge too). FM1 sends its keys (`midiNoteOn` on `midiChannel`), K1-K4
as `midiPotCC[3..6]` (`midiFeKnobOut()`) and the joystick's sound branch (`midiFeJoyOut()`: X bend, Y CC 1). `src/midi_usb.cpp`: every send
goes to USB and the jack (`dinWrite()`); **the jack**: a UART at 31250, RX GPIO 38 **inverted** (found with the bridge's `midiprobe` /
`midisniff`), TX unknown (`HWV2_MIDI_TX` -1: nothing sent); the line gives ~3 0x00 after each byte (breaks), dropped after a status /
real-time byte (`midiDinRead()`; to check with notes played); its clock / transport ignored. Bridge metrics `dinmsgs`, `dindrop`; the
runner's `midiout`, `midilast` (sim_midi.cpp records the sends); test `80_midi_fm1`.

## MODE_USB's speed (2026-12-24)

The owner: "accélère le mode USB" (the card as a USB drive). HWV2: a TinyUSB callback (4 KB, 8 sectors) is one
multi-block SDMMC command (`grvSdReadSectors()` / `grvSdWriteSectors()` in `src/hwv2/sd_diag.cpp`, CMD18 / CMD25; the old one-sector path
stays for a partial sector or a failure, `s_usbFastFail` printed at the exit) and no `vTaskDelay(1)` (the task waits for the USB between two
reads). Board: a 4 KB read 0.74 ms, then ~5.2 ms for the full-speed USB (12 Mbit/s) to carry it: ~690 KB/s from the card; the ceiling
(~800) is the USB with TinyUSB's one 4 KB buffer (precompiled, no overlap). A desktop that indexes the drive (thumbnails) halves what a copy
gets. Writes not measured (the owner's card).

## MODE_SAMPLE's automap (2026-12-04)

The owner: "le clavier [...] sur 16 touches, et si le chargement lors de l'automap d'un sample bug, on passe au suivant". `smpAutomap()`
(main.cpp, before `handleButtonLogical()`): the folder's first 64 audio files in name order, on HWV2's 16 keys (`kSmpKeys` / `kSmpCols`,
the old grid's columns 7..4; no TOUCH 1/2 page: `hwv2ColsUsesHalf()` false), 32 on HWV1; `smpAutoRefill()` (every `loop()` pass) gives
a key whose load failed to the folder's next file. Runner `keysempty` (the keyboard's keys without a sample), `sdjunk NAME` (a garbage
file); test `81_sampl_remplace`. The faster SD of HWV2 vs the old mechanisms: proposition 21.

## HWV2's card reads (2026-12-04, proposition 21)

The SDMMC host does no DMA into the PSRAM: a read there goes a sector at a time (~0.55 ms each). `SdFileStorage` (audio_engine.cpp) reads
the streams by POSIX `read()` into a 4 KB internal DMA buffer, then copies (`fdOf()`, `SD_FD_READS`, `g_sdFdReads`; bridge `sdfd 0|1`):
8.7 -> 3.0 ms a stream read on the board. Bridge diagnostics (`src/hwv2/sd_diag.cpp`): `sdbench2`, `sdwbench` (writes /grvsmp/wtest.bin,
removed), `sdfat`, `sdfatscan`, `sdstable FATOFF N`, `sdstatus`, `sdremount KHZ [1]`, metrics `smprdus`, `smprdmax`. **The owner's card
returns flipped bits without a CRC error in part of its FAT (2026-12-04)**: its FAT gets corrupted, writes fail (FR_INT_ERR / EIO).

## REC and MODE_LOAD — projects on the card (2026-12-04, `src/project.inc`)
**The open project (2027-01-02**, the owner: "quand j'enregistre une config, ça me crée un dossier spécifique à cette config, ou si
j'enregistre des samples, ces samples vont dans ce dossier [...] supprimer l'enregistrement de screenshot via B3 [...] quand on enregistre une
config, on enregistre aussi un screenshot"; this replaces what is said below of a folder per panel, B3 = ECRAN, audio.wav / master.wav /
piste_*.wav / boucle.txt): `g_prjNum` (main.cpp, beside `g_takeGen`; `prjSet()`), opened by B2's first save, the panel's first take or a load,
closed by **B3 NOUVEAU**; nothing at boot. **Every recorder takes its file from `recNewPath(prefix, ...)`**: the open project's folder, else
`/REC`; never build a "/REC/..." path for a new take (read it back with the RecWav's `path()`). The panel's takes: PRISEnnn.wav, a loop
renamed BOUCLEnnn.wav + BOUCLEnnn_DRUMS.wav... + BOUCLEnnn.txt (its steps; the old names still read). B2 = projet.grv (the one before kept:
projet.bak) + infos.txt + ecran.bmp (`s_pjShotAsk`: `pjDraw()` leaves the panel out of one frame). **The recordings a config uses from
elsewhere (/REC, another project) are copied in**: `pjRefs()` lists every path the modes hold (**a mode that keeps a file in projects goes
there**), projet.grv is written with the paths to come, `pjCopyTick()` copies 8 KB a loop() pass (WAV then its .smp cache, none while
something records), a failed one = the config written again; `pjFindMoved()` at a load finds in /REC what a cut copy left. Library files stay
in place. `recIsOutTake()`: an output take (replay boost) vs a mode's take in a project. Browsers open on the project once per change
(`prjBrowseSeed()`). LOOP is in projects (`LpSaved`); DJ is not. LOAD's SUPPR removes the sounds too. Metrics `pjcopy`, `pjsounds`,
`pjoutside`; tests `sim_hwv2/154_projet_dossier`, `155_projet_loop_copie_ratee`.
**One loop** (2026-12-23, the owner: "si je double clic sur B1 [...] un enregistrement d'une seule boucle sur les 8, 16, 32 ou 64 step [...]
attendre le début de la prochaine 0/x pour enregistrer jusqu'à x/x"; the panel opens with B1 + B3, not B1 + B2): B1 tapped twice within
400 ms in the panel drops the free take the first tap started and arms a loop (`s_pjLoop` 1): L = the shown mode's pattern (`pjLoopLen()`:
FM1 / DX7 `fmLen()`, MPC's bars x 16, else `seqCurLen()`, 16 without one); the shared clock's step block calls `pjLoopStep()` after its
notes: at the pattern's step 1 (`pjLoopPos()`; or the transport starting, `pjTick()`) the ring is emptied and exactly L x 15 / BPM seconds
are written (`s_pjLoopN` samples), then the take closes itself (`pjRecFinish()`, "BOUCLE ENREGISTREE"). B1 meanwhile: stopped (waiting:
the file removed). Tag "REC 0/16" waiting, "REC 5/16" recording. Metrics `pjloop`, `pjlooplen`, `pjrecn`, `pjloopn`; test
`sim_hwv2/123_rec_une_boucle`.
**The loop loops (2027-01-02**, the owner: "ne correspond pas exactement, ce qui fait que si on le loop, on entend le changement"): (1) the
shared clock keeps each 16th's fraction of a millisecond (`s_clkFrac`; cut off, 16 steps at 130 BPM lasted 1840 ms instead of 1846); (2) no
fade at a loop's edges: its last 10 ms cross into the 10 ms heard before its first frame (`pjSeam()`, `s_pjSeam`; the ring keeps its last
~44 ms while it waits, the tracks start one step ahead), and it starts on the grid, not where loop() ran the step (`pjLoopMark()`); (3) a
BOUCLEnnn file looped whole has no crossfade (`smpIsLoopTake()`; the Post fade made each turn 10 ms short), its start from silence faded
in by `PadBlob::soft`. **Armed while stopped, the first turn is heard and the second recorded** (the first lacks what rings over from the turn before).
Runner metrics `wavseam`, `wavstep`, `wavedge`; test `sim_hwv2/156_boucle_rec_sans_couture`.
**The loop's tracks** (2026-12-24, the owner: "si jamais il y a plusieurs pistes, je veux qu'il y ai un .wav master, et un .wav par pistes
jouées"): at the loop's start (`pjStemsOpen()`), the MASTER buses heard in the last loop + 1.5 s (`audioRecStemActive()`: each bus's last
sound, kept by `mixPeakKeep()` always; nothing heard = the transport starts with the loop: all 8) are added to the record ring
(`audioRecStemsStart(mask)`: [frame][track] in PSRAM, 96 KB at most, written by the render's frame loop at the master's own index, so a
track and the master are aligned to the sample; `stemBuild()` sums each bus's sources before the master FX, after a mode routed into RACK is
taken out; the Pads' block goes to SAMPLES only when only sample keys sound, else DRUMS). Each into `piste_NAME.wav` (SYNTH DRUMS SAMPLES
SERUM FM1 DX7 RACK SIREN); at the end the silent ones are removed, and with 2 tracks or more left the master is renamed `master.wav` (LOAD
sees it), else `audio.wav` alone as before. Sim: master = DRUMS + FM1, correlation 1.0 at lag 0 (no FX on). Metrics `pjstems`,
`pjstemskept`; test `sim_hwv2/124_rec_boucle_pistes`. The tracks get the output's own gain (`g_outBoost`: HWV2's +10 dB, the master's
before its limiter), and their peaks are reset at 0/L (a track heard only before it is not kept). Board (the owner's FM1 + DRUMS + DX7, P019):
master + DRUMS + DX7 + FM1, valid WAVs.
**The takes of 0 bytes** (2026-12-24, found from the owner's stuck SAMPL keys: /PROJETS/P020, P021 = audio.wav of 0 bytes; reproduced
on the board, P022): the loop's 9 files (the master + 8 tracks) each had the default 4 KB stdio buffer in internal RAM, the card's bounce
buffers then failed (`sdmmc_read_sectors: not enough mem`) and the writes were lost without an error. Now every REC file has a 512-byte
buffer (`setBufferSize(512)`) and `pjStemsPrepare()` opens only the buses heard lately (all 8 when none: the transport starts with the
loop); `pjStemsStart()` keeps the mask to the files opened. Board: P023 whole (105884 bytes, its header right), no error, heap min 11.9 KB.
**Any new card writer: `setBufferSize(512)` on its File.**
**A take's level and its click** (2026-12-24, the owner: "l'audio enregistré via B1 X2 possède un petit claquement au début, et est
beaucoup plus faible que l'audio original quand on le lit dans SAMPLES"): the output is recorded (`recOutput()`, also DJ's F4 and LOOP's
output) after the master FX and the punch, BEFORE the metronome, the calibration tone and the speaker's EQ (a take replayed went through
the 480 Hz high-pass twice), at the output's gain as at volume 100 % (`recGain()`: x 0.7 / the volume; the tracks the same), through a
limiter of its own; a 2 ms fade at a take's start and a loop's end (`pjFade()`: P019 started at 3890). In SAMPL a file of /PROJETS/ is
not normalised (`audioLoadKey()`: a quiet take came back 6x louder, a loud one 10 dB weaker) and gets `MicSlot::boost` =
`audioRecReplayBoost()` (1 / (0.6 x 0.7 x 0.7 x the output's gain): 3.4 in the simulator, ~1.08 on HWV2; MICKEYS.TXT keeps it, 0.1..64
now). Test `sim_hwv2/126_rec_relecture_niveau` (original 1454 RMS, replayed 1361).
**The take's card work runs on a task** (same day, the owner: "il y a un ralentissement lors de l'enregistrement de l'audio"): `pjRecTask`
("pjRec", priority 2 under loop()'s 3, 6 KB stack in PSRAM, made at the first take, `pjWriterStart()`) writes the ring every 8 ms
(`pjWriterStep()`), opens the 8 track files while one loop waits (`s_pjStemPrepReq` -> `pjStemsPrepare()`) and says when a loop is whole
(`s_pjDoneReq`: loop() finishes it). loop() keeps what needs no card: the loop's start (`pjLoopBegin()` in the step block: the tracks
started, the ring emptied) and the waiting's frames dropped. A lock (`PjLock`) around what both touch; the simulator runs the pass from
`pjTick()`. Before, loop() waited on each write (a cluster, the tracks' opens): the sequencer's steps came late (they run in loop()).
**SAMPL could not load the recorded loop** (same day): the internal heap, not the files (MICKEYS.TXT written with 512 zeros: the known
lost write; ~5.8 KB free while SAMPL recorded). Hadamard and Erosion went back to the flash (`SC_HOT_X`, 4.8 KB of IRAM): after boot
16.5 -> 21.4 KB; the scenario then loads P019's 4 files in SAMPL (heap min 10.9 KB). The bridge has `micdir PATH` now.
**A take into SLICER / SAMPL** (2026-12-27, the owner: "ça bug un peu quand je fais FM1 et/ou DRUMS > record via B1 > utiliser de ce
record dans le SLICER. Je veux un système robuste et optimisé, qui permet une expérience utilisateur libre et creative"):
- **PLAY plays step 0 at once** (main.cpp's step block, `clkFresh`): every start set `drum2Step` 0 and the time, but the first block came
  a 16th later and had already advanced to step 1: a pattern's downbeat was never heard at PLAY (the first kick, the metronome's first
  click), a loop armed while stopped began on a silent 16th, and under a host's clock every step ran one ahead (a stale `seen16` granted at
  once). The first pass after a start is now step 0: no advance, none of a bar's changes (GEST LIVE / SONG, CHAIN), the grid from there
  (the first pass, ~1 ms after the press in the simulator: a test's screenshot exactly on a step's boundary flipped, `tests/sim/36`
  waits 60 ms more; HWV1's `76_loop` golden remade: the output's take has its kicks a pixel further); GENE counts its phrases from that
  bar 0 (its first phrase was 5 bars: `94_gene` sees its 3rd child before GEL).
  Test `sim_hwv2/138_play_pas_zero`.
- A loop armed while stopped begins at the transport's first step (`pjLoopStep()`, `s_pjSeenStop`), one armed while playing at 0/L. The
  take's WAV writes its live .smp (`recWavOpen(..., true)`): no conversion afterwards (runner `smpconvs` = `audioSmpConversions()`).
- **A take is busy while it records**: `recWavBusy(path)` (smp_import: every `RecWav` registered until its live .smp is done, plus
  `recPathReserve(slot, path)`: slot 1 the panel's take, slot 0 the loop's future master.wav). The sampler's loader leaves a busy path in
  WAIT (`scanSources()`; `convertStep()` aborts), SLICER says PRISE EN COURS... / CHARGE A LA FIN DE LA PRISE, SAMPL's key the same
  (KLS_WAIT; `micTakeFollow()` stops a loaded key whose file turns busy); at the take's end the whole file loads.
- **The take is followed** (main.cpp's `g_takeRec` / `g_takeFrom` / `g_takeDone` / `g_takeGen`, set by `pjRecToggle()` / `pjRecFinish()`):
  a loop with 2 tracks or more renames audio.wav to master.wav (`smpCacheRename()`: its .smp cache follows, the destination's old one of
  the same size removed); SLICER (`slTakeFollow()`) and SAMPL's keys (`micTakeFollow()`) on audio.wav move to master.wav; the old path
  stays reserved until the next take (the loader would claim a missing file: "unreadable"). A file written again (a free take into the
  same folder) is read again: SLICER compares `audioGranular2LoadGen()` (`SmpSource::readyGen`).
- **SLICER's browser offers the take** (`slTakeLine`: the line under ENREGISTRER L'ENTREE, yellow, "EN COURS P031/master"; the cursor
  on it at the browser's opening while it is not loaded). Errors shown (`slErr`): FICHIER ABSENT, ERREUR: FORMAT, FICHIER VIDE, ERREUR:
  MEMOIRE, ERREUR: CARTE SD.
- **A loop is cut on its steps**: `pjLoopInfoWrite()` writes `boucle.txt` beside it ("PAS 16 BPM 120.00 MS 2000"), `slGridOf()` reads it
  (the length within 2 % + 20 ms), `audioSlicerDetect(..., gridSteps)` -> `slcGridCuts()` (audio_engine.cpp): cuts only on the steps
  (halved while fewer than the slices), the downbeat + the N-1 strongest rises; "GRILLE" in the header, ticks under the wave.
- **The level heard**: a /PROJETS/ take in SLICER gets `audioRecReplayBoost()` (as SAMPL), a /REC/ take its peak to -1 dBFS
  (`smpIsTake()`: a take is never normalised by the conversion, SLICER or SAMPL); test 137: SLICER's slice peak = SAMPL's.
- Runner metrics `slgrid`, `sltakeline`, `sltakedone`, `mictakedone`, `micbusy`, `smpconvs`; test `sim_hwv2/137_rec_vers_slicer`.

The owner: "une fonctionnalité REC dans tous les modes [...] l'audio, la config actuelle [...] un screenshot de l'écran" + "un mode LOAD
qui vient charger une config, et qui nous place dans le dernier mode sélectionné" (picked: B1 + B3 together, the whole project). HWV2:
**B1 + B3 pressed together** open the REC panel (`hwv2QuickTick()`: B1 / B3 alone wait 80 ms for the other, then act as before; the
panel open, B1-B3 are its: `pjButton()`); B1 the AUDIO (the output, mono 16-bit 44.1 kHz through `audioRecSource(1)`, as DJ's F4: refused
while DJ records; it keeps recording with the panel closed, a red "REC m:ss" tag, B1 + B3 then B1 stops it), B2 the CONFIG, B3 the
SCREEN (the panel closes, the next frame is captured by the display task, `pjCaptureFrame()`, and written as a 24-bit BMP). A key, an F
key or A's push close it. One folder per panel: `/PROJETS/Pnnn/` (`projet.grv`, `ecran.bmp`, `audio.wav`). **The project file** =
"GRVPROJ1" + entries [name][size][bytes] of `kPj[]` (`PJV(x)` a variable, `PJM(name, getter, size)` a lazily made memory: TRIBE / TRIG /
ALEA / SIREN / METAL / MACHINE's, the automation lanes, RACK's `rack_t`): a load reads the known names whose size still matches, skips the
rest (a struct that changed keeps its value). `pjGather()` before a save (the live patterns stored, FX, FM knobs from the host, SAMPL's
paths), `pjApply()` after a load (FX chain, mixer, FM instruments then their knobs after the mode's entry, pads, ALEA / SAMPL files) then
the saved mode. **Adding a mode's state to projects = a line in `kPj[]`.** Not saved yet: DJ / LOOP's files and
windows (SLICER's are: below), DR2 / I303's own state. MODE_LOAD (AUTRE tab, after PARAM): the projects newest first, B turned / the keys pick,
B pushed / B1 load, the saved screen shown at a third. Runner metrics `pjopen`, `pjcount`, `pjnum`, `pjcfg`, `pjshot`, `pjrec`, `pjaudio`,
`pjknob1`; test `sim_hwv2/28_rec_load`. HWV1: LOAD only (no chord). On the owner's failing card (2026-12-04) the writes fail: the panel says "CARTE: ECRITURE REFUSEE" (`s_pjErr`; it said "PAS DE CARTE SD" for any failure). **The panel's 4th choice** (2026-12-05, the owner: "une 4ème option de load config"): encoder B turned / pushed or F4 shows the projects in the panel (`s_pjList`, LOAD's list), B turned picks, B pushed or B1 loads, B3 / F4 back (`pjEnc()`, `pjPushB()`, `pjFnKey()`).
**LOAD = the presets' manager (2026-12-08**, the owner: "un mode de gestion des preset enregistré, permettant de les charger / supprimer /
renommer, les renommer via une combinaison de 2 mots parmis une grande liste"): a preset = a project folder; its name is `nom.txt` there
("NOUN ADJECTIVE" from `src/preset_words.inc`: 134 nouns x 134 adjectives, sorted, ASCII, 7 letters at most, the adjectives invariable in
gender), drawn at the folder's first CONFIG (`psRandomName()`). The list shows the names (the folder / mode beside the screenshot); B1
CHARGER, B2 NOMMER (two wheels: encoder A the noun, B the adjective, x4 fast, stopping at the lists' ends; JX the wheel, JY its word; B1 /
B pushed OK, B2 HASARD, B3 ANNULER), B3 SUPPR (B3 again removes the folder's files and the folder, anything else cancels). The card's work
is asked (`s_ldReq`) and done by `ldTick()`: `ldKey()` runs on the keys' task. A new folder takes the number after the highest
(`pjNextNum()`: a deleted one is not reused, so the newest stays first). The simulator's SD got `rmdir()`. Runner metrics `ldview`,
`lddelask`, `ldnum`, `ldnamed`, `ldw1`, `ldw2`, `ldname` (noun x 1000 + adjective), `ldreq`; test `sim_hwv2/48_presets`.

**2026-12-05, the owner's round**: (1) a lit step pressed again in DRUMS / METAL goes off only after a short tap untouched: a knob K1-K4
moved while held (even before its catch: `g_kMoves`, counted in `hwv2PotsToAccum()`) or a hold of 400 ms keeps it (`stepKeptOnRelease()`;
test `sim_hwv2/29_pas_garde`). (2) The screenshot's buffer is 10 KB of palette indexes taken at B3 and freed once written (was 40 KB RGB565
kept: refused when the PSRAM was short, "ECRAN: MEMOIRE PLEINE" now). (3) **The joystick's Y = encoder B turned in the lists**
(`joyStepY()`): the REC panel (opens its projects), LOAD, SLICER's browser on HWV2, STONE's list (its zoom off while the list is open);
the menu, PARAM, DJ's and the SD browsers had it already. (4) **The card pulled out / put back while running**: loop()'s hot-swap poll on
HWV2 probes the card with a CMD13 every 500 ms (`grvSdStatus()`, `timeout_ms` 200: at 0 every call timed out and the card looked gone;
safe beside the streams), two misses = gone: `sdCardLost()` (project.inc: every recording closed, the sampler's files closed, samples
stopped, "CARTE SD RETIREE"; the mode goes on, no bounce to the menu), then `grvSdBegin()` every 1..5 s until it is back (`sdCardBack()`).
Removal not yet tried by hand on the board. Bridge metrics `menutab`, `menuitem`.

**Themes = navigations + layouts + sprites (2026-12-05**, the owner: "au-delà de simplement un skin [...] les menus pas forcément organisés
pareil, un nombre de cases dans la grille un petit peu différent, une manière de naviguer différente"; "différents modes inspirés [du mode
jeu]"; "faire moi-même mes sprites"; picked: DONJON, PLATEFORME, ESPACE, PLATEAU / METRO, LISTE, CARROUSEL, the grid at 2 / 3 / 4, one
PNG per sprite, the layout in theme.txt). `g_set.ui` is the navigation: UI_CLASSIC GAME INDUS + UI_LIST UI_CAROUSEL (`src/menu_styles.inc`,
`msDraw()`) + UI_DUNGEON UI_PLATFORM UI_SPACE UI_BOARD (`src/menu_games.inc`, included by menu_game.inc: `gdDraw()`, `gdTarget()` the hero's
place; `uiGameAny()`; `gmLandPos()` places N tabs per game, `gmMapMove()` by direction or along the road / path); PARAM's THEME card lists
the 9 (`kNavNames[]`, HWV2; 3 on HWV1). **The tabs are data** (`g_menuLay`, main.cpp after the THEMES block: `menuLayDefault()` = the
factory tabs, `menuLayParse()`: a theme.txt's `ONGLET=NAME:LABEL,...` (the first replaces the factory tabs; the recents stay tab 0; 8 + 1
at most, 24 modes a tab) and `COLONNES=2..4`); `MENU_TAB_COUNT` is `g_menuLay.n`, `menuTabName()`, **`menuCols()`** (1 for the list, every
mode on one row for CAROUSEL / PLATFORM / SPACE / BOARD, wrapping in `menuMove()`, else COLONNES) and `menuColW()` replace MENU_COLS /
kMenuCatNames everywhere. `NAV=` (or the old `BASE=`, `grvNavByName()`) picks the navigation. **Sprites**: `src/theme_sprites.inc`
loads the theme's `sprites.bin` into PSRAM (48 KB max), `thSpr()` / `thSprC()` / `thSprFeet()` / `thModeIcon()` (`mode_<label>`) /
`thTabIcon()` (`onglet_<name>`) / `thHero()`; every game element looks for its sprite first, else draws its own (the names:
`docs/themes/README.md`'s table). `tools/theme_build.py` converts `sprites/*.png` (nearest of the 16 colours, 64 x 64 max) and copies
NAV / ONGLET / COLONNES. Example theme `docs/themes/chateau/` (DONJON, 4 tabs, 4 columns, 6 sprites), its build in
`tests/sim_hwv2/assets/themes/CHATEAU`. Runner `ui list|carousel|dungeon|platform|space|board`, `theme NAME`, `sdcopy SRC DST` (relative
to the script), metrics `menutabs`, `menucols`, `themesprites`; test `sim_hwv2/30_themes_navigation`.

**The website** (2026-12-08, the owner: "faire le site web, hébergé par github"): GitHub Pages from `main` / `docs/` (`docs/.nojekyll`).
`docs/index.html` = the GRV-mini site (French, no build step: hero = the press kit's 3D render (`docs/site/rendu-3d.jpg`, its black blended with `mix-blend-mode: lighten`), the controls, the modes' screens from
`docs/livret/images/`, the web simulator `docs/grvmini/`, the videos with posters in `docs/site/`, downloads, docs, licence);
the APK / .exe are NOT in the repo (the owner: "le repo le plus léger possible"): the buttons point to `releases/latest/download/GRV-mini.apk` / `.exe`, files a GitHub Release gets from `.github/workflows/release.yml` (2026-12-17, proposition 16: a tag `v*` builds `GRV-mini-firmware.bin` = HWV2's `firmware.factory.bin`, `GRV-mini.exe`, `GRV-mini.apk`; not yet run) (`docs/telecharger/` is gitignored, a local copy); `old_project/`, `releases/`, `tools/gifs/`, AMY and every built binary left the tree AND the git history on 2026-12-17 (history rewritten, force-pushed: 319 -> 45 MB; the local tag `grvep-original` = the first GrvEP without AMY; never commit binaries / builds again); the Pokémon sprites / data are behind `GRVEP_PKMN`, which no build defines (proposition 15); the friend's technical drawings in the instrument section ("Sous le capot": `docs/site/plan_*.png`, light lines on the site's dark panel, made from his `drawingsgrvmini` captures / front view SVG; the booklet's page 6 has the black-on-white `docs/livret/images/eclate_*.png`); the first board's page moved to
`docs/grvep-v1.html` (its simulator `docs/grvep.js` / `.wasm` where they were). The simulator needs cross-origin isolation:
`docs/coi-serviceworker.js` (first script of `web/grvmini/shell.html`).

**The flasher** (2026-12-24, the owner: "upload le code sur l'esp32 depuis le site web"): `docs/flasher/index.html` (French) = ESP Web
Tools 10.5.2 (from unpkg; esptool-js over Web Serial: Chrome / Edge / Opera on a computer, the board's CH343 port). Its `manifest.json`
and `firmware/*.bin` are NOT in the repo (gitignored): `.github/workflows/pages.yml` deploys the site (docs/ + them) and makes them from
the latest release's GRV-mini-firmware.bin with `tools/flash_parts.py` (bootloader 0x0, partitions 0x8000, otadata 0xE000, synth 0x10000,
transfer 0x310000: the merged image written at 0 fills the NVS with 0xFF, so the settings / speaker EQ would go; `new_install_prompt_erase`:
ESP Web Tools erases a non-Improv board whole by default). A browser cannot fetch a release asset (no CORS): the parts must be on the
site's origin. pages.yml runs again once a Release run succeeded (workflow_run: the github-pages environment deploys from main only). **Needs Settings > Pages > Source = GitHub Actions** (was main / docs/).

**The quick tutorial** `docs/tuto/TUTO.md` -> `TUTO.pdf` (`docs/tuto/build_pdf.py`, needs `sudo apt install python3-markdown weasyprint`, or a venv): the screens in `docs/tuto/img/` from the HWV2 runner's `screen ppm` (2x), the board from `docs/hwv2_agencement.svg`.

## The presentation videos (2026-12-05, `tools/anim/`)

The owner: "créer des animations à partir de ce visuel pour présenter les différents modes [...] avec l'écran, les touches et les potards,
et le son". `tools/anim/grvanim.py` holds the board's LAYOUT (SVG units, the real places the owner measured, aligned):
`python3 tools/anim/grvanim.py svg` writes `docs/hwv2_agencement.svg` from it (the owner's own version kept as
`docs/hwv2_agencement_releve.svg`); `python3 tools/anim/grvanim.py video tools/anim/fm1.txt` -> `docs/videos/fm1.mp4`: a tests/sim-style
script played by the HWV2 runner, whose `film DIR FPS` (`@FILM @FPS` in the scripts) records every frame (`filmFrame()` in sim_test.cpp:
the screen in its colours, the chain's 35 LEDs, the knobs, keys, F row, buttons, encoders, joystick) and the sound from the same moment;
`film note TEXT` = the caption; `# TITRE ...` the title. The board is rendered without its lit parts (inkscape), each frame drawn over it
(Pillow, every core), joined with the sound (ffmpeg, loudnorm -16 LUFS). Scripts: `fm1.txt`, `303s.txt`, `drums.txt` (2026-12-10, the one DRUMS; METAL's video went with the mode), and one per menu navigation `nav_*.txt` (2026-12-05: the 9 + CHATEAU; a script ends with `film stop`, or its last frame is cut and the video fails; `sdcopy` paths are made absolute by grvanim). `GRVANIM_KEEP=1` keeps
the frames. **The skin** (2026-12-08, the owner: "que grvanim.py se base sur un maximum de .svg dans un dossier à côté"): the videos draw
`tools/anim/habillage/*.svg` (planche, touche, its lumiere / appuyee, fonction..., potard + aiguille, led, encodeur + repere / pousse,
bouton, joystick, bandeau; `{COULEUR}` / `{NOM}` placeholders; a "lumiere" in white, tinted by the frame's LED; every element stretched
to its control's box), the places from planche.svg's hidden group "reperes" (`pos_NAME`), rendered once by `inkscape --shell`
(`Habillage`); `grvanim.py habillage [DIR]` writes the missing defaults, `video SCRIPT --habillage DIR` another skin; LISEZMOI.txt there.
**The styles** (same day, "des .svg de plusieurs styles du synthé et de ses modes"): `tools/styles/styles.py [--png]` -> `docs/styles/
{8bit,epure,gameboy,annees80,apple}/{synthe_2d,synthe_3d,mode_slicer,mode_303s,mode_fm1,mode_metal}.svg` (README there); the pixel
styles redraw the simulator's screens (`tools/styles/captures/`, from `captures.txt`), the others redraw the modes in vectors (`scr_*()`);
the 3D = the 2D parts through an SVG matrix over extruded sides. No brand logo or name is drawn. The runner now feeds the VU meter (`g_simTestPeak`, sim_hwv2.cpp's `audio_out_peak()`).

## The skin simulator: the videos' look, in five forms (2026-12-08)

The owner: "les vidéos générés par tools/anim/grvanim.py : un simulateur sous la même forme [...] un script python, un executable linux,
un .exe windows, une version web ainsi qu'une apk pour téléphone android". `python3 tools/anim/grvanim.py simpack` renders the
habillage once (x2) into `simulator/skin/` (base.png 1120 x 1132, each element's PNG, the glows, `layout.txt` = the boxes in pixels,
`skin_pack.h` = all of it embedded): **rerun it after changing `tools/anim/habillage/`**. `simulator/sim_window_hwv2.cpp` draws it as
`Painter.frame()` does (the screen, keys lit by their LED, the LEDs, needles at -135 + 270 v, encoder marks at 22.5 a detent, buttons,
the joystick's cap), mouse + several fingers (knobs dragged up / down or the wheel, encoders 24 px a detent, a tap = the push released
60 ms later by `tapTick()`: no blocking delay), keyboard 1234 / QWER / ASDF / ZXCV, F1-F4, 7890, arrows, Enter, [ ] ; '. The old plain
window is `sim_window_hwv2_plain.cpp.old` (CLEANUP 3a11). The five builds, all from the same simulator sources:
- **Linux**: `cd simulator && ./build.sh hwv2` -> `build_hwv2/grvep_sim` (`GRVEP_SIM_SHOT=f.bmp` saves the window and quits).
- **Python**: `tools/grvsim.py` (pygame; venv `~/.venvs/grvsim`): the core as a library, `simulator/sim_capi.cpp`'s C API (target
  `grvsim`, `EXCLUDE_FROM_ALL`, built by the script when missing), drawn by pygame from the same skin files; `--carte DIR`.
- **Windows**: `cd simulator && ./build_windows.sh hwv2` -> `simulator/GRV-mini.exe` (MinGW, static; `build-windows-hwv2/`).
- **Web**: `web/grvmini/build.sh [pc|tel|all]` -> `docs/grvmini/` (`tel`: **the phone's page** `docs/grvmini/tel/`, 2026-12-09, the owner: "un format téléphone pour le site, avec une disposition similaire a l'appli": the APK's portrait skin (`GRV_WEB_TEL`, `web/grvmini/shell_tel.html`: the whole screen, a ☰ menu: add sounds from the phone to /IMPORT, full screen, the PC page), the card read from `../index.data`; the PC page sends a touch screen held upright there, `?pc` stays) (index.html from `web/grvmini/shell.html`): the desktop simulator itself built by
  Emscripten (`simulator/CMakeLists.txt`'s `EMSCRIPTEN` branch: SDL2 port, setup() / loop() and the tasks on pthreads (a pool of 24),
  the window drawn by `emscripten_set_main_loop()` in `sim_main.cpp`); its sound is `simulator/audio_out_web.c` (miniaudio opens its
  device on the browser's main thread and waits there: impossible from setup()'s pthread): the main thread creates a 44.1 kHz context and
  a Wasm audio worklet that pulls 64-frame blocks and resamples (ECO's 32 kHz = a new ratio), resumed at each gesture
  (`Module._grvAudioResume`; `Module._grvAudioBlocks()` counts the blocks: ~690 a second). Served cross-origin isolated
  (`docs/coi-serviceworker.js`). **The card** (2026-12-08, the owner: "ajoute des samples sur la carte SD du web"): `web/grvmini/make_sd.py`
  makes ORIGINAL samples with the HWV2 runner (METAL / MACHINE pads, 18 FM1 notes named by the runner's `fm1inst` print, 4 loops at 120
  BPM, 2 textures; mono, -1 dBFS) into `web/grvmini/sd/SAMPLES/` (gitignored, made by build.sh when missing), embedded as `index.data`
  (`--preload-file`) at `/home/web_user/Music`; a .wav / .mp3 dropped on the page goes to `/IMPORT` (`Module.FS`). The page
  (`shell.html`) labels each control with its PC key (`docs/grvmini/layout.txt`, the layout from Chrome's `getLayoutMap()`, AZERTY
  guessed for a French Firefox, corrected by each key pressed), a button hides them. **The mouse / fingers**: SDL's renderer already
  gives them in base.png's pixels (`SDL_RenderSetLogicalSize()`): the window used them as is since 2026-12-08 (they were scaled twice:
  a click landed elsewhere, on every target).  **The microphone and the recordings** (2026-12-25, the owner: "pour le site web accessible via téléphone/tablette, on puisse
  enregistrer et utiliser le micro"): `web/grvmini/grv_micro.js` (copied to docs/grvmini/ by build.sh, both pages: the phone's ☰ > Micro /
  Enregistrements, the PC page's bar) asks getUserMedia (no echo cancellation / noise suppression / AGC; needs https or localhost) and
  connects it to the worklet node's input (`numberOfInputs` 1; `Module.grvAudioNode` / `grvAudioCtx` set by `nodeCreated()`'s EM_ASM);
  `audio_out_web.c` keeps the input in a ring at the context's rate and hands 64 frames at the engine's rate to `audioInputBlock()` before
  each render while `grvMicSet(1)`, scaled by the simulated PGA (`simPgaDbGet()`, micro.inc: +12 dB, MICRO's default = unity); so every
  input mode records the phone's microphone. Enregistrements lists the card's /REC and /PROJETS files (MEMFS: lost at a reload) to
  download. `Module._grvMicLevel()` = the input's peak since the last call. Checked in headless Chromium (playwright of `~/.venvs/grvsim`,
  `--use-fake-device-for-media-stream`: its beep is full scale). (`web/` + `docs/index.html` stay the first board's web build.)
- **Android**: `./build_native_apk.sh` (first time `android-native/setup_android.sh`) -> `android-native/app/build/outputs/apk/debug/
  app-debug.apk`, now HWV2 by default (`GRVEP_HWV2` option in its CMake, portrait, "GRV-mini"). **Its own portrait skin** (2026-12-08, the owner: "utiliser au mieux le format
  téléphone [...] plus gros et lisibles [...] un .svg spécial téléphone"): `tools/anim/habillage_telephone/` (its planche.svg 360 x 832:
  the screen on top, VU + PLAY / B1-B3 left, VOLUME / ENC A / B right, K1-K4 a row, R1-R3 + the joystick, F1-F4, the 16 keys 77 x 62;
  the other elements copied from habillage/; `grvanim.py telephone [--force]` rewrites the planche from `TEL` in grvanim.py) ->
  `grvanim.py simpack simulator/skin_tel --habillage tools/anim/habillage_telephone --scale 3 --sans-bandeau` (1080 x 2496), picked by
  `GRV_SKIN_TELEPHONE` (set by the APK's CMake; a desktop build with `-DCMAKE_CXX_FLAGS=-DGRV_SKIN_TELEPHONE` shows it, the window
  follows the skin's proportions).
  **The phone's music and microphone** (2026-12-08, the owner: "aller chercher dans les musiques du téléphone pour les samples, et le
  micro du téléphone en entrée audio"): `simulator/hal/SD.h` maps the card's `/TELEPHONE/...` to `/storage/emulated/0/...` on Android
  (an empty TELEPHONE folder made at the root so the browsers list it; caches and writes stay in the app's folder); `sim_main.cpp` asks
  RECORD_AUDIO and READ_MEDIA_AUDIO (READ_EXTERNAL_STORAGE before Android 13) at launch (`SDL_AndroidRequestPermission()`, blocking,
  before setup()); `audio_out_miniaudio.c` opens a duplex device on HWV2 Android (AAudio preset VOICE_RECOGNITION: no AGC) and hands
  each block's capture to `audioInputBlock()` before the render, as the board's audio task does; refused: output alone. On the desktop
  `GRVEP_SIM_MIC=1` asks for the computer's microphone the same way (checked: "audio: input on").

## MODE_SLICER — a sample cut at its transients (2026-12-04, `src/modes/slicer.inc`)

The owner: "un mode SLICER, qui prend un sample, détecte les éléments saillants, le découpe en 8, et map sur 8 boutons ces portions, et 8
boutons en mode reverse". SAMPL tab. The sample sits on GRANU's engine in a slot of its own (`GRAN2_SLICER_IDX` 4, `GRAN2_ENGINE_SAMPLES` 5
in audio_engine.cpp; GRANU's UI keeps `GRAN2_MAX_SAMPLES` 4), voices `SL_OSC` 40..47 (one per slice). Equal slices at once, then
`audioSlicerDetect()`: audio_engine.cpp's `slicerStep()` on the loader task (beside `djPeaksStep()`, one block every 15 ms while a pad
sounds) reads the .smp once (mean |x| every 256 frames, the first 30 s), `slcAnalyse()`: the first sound (10 % of the loudest), the 7
strongest rises apart (local maxima, `gap` = the span / 48), each refined on its frames (the first past the attack's level, 32 frames
before), the end where the sound ends; fewer rises: the longest halved; polled by `audioSlicerResult()`, windows set by
`audioSetGranular2Windows()` (K3 shortens them, K4 / encoder B move the starts). Rows 1-2 forward, 3-4 reversed; F1 the whole, F2 files
(DJ's browser: `djBrowse()`, `s_djBr`), F4 AUTO / EGAL, B1 ONCE / HELD / LOOP, B2 choke, B3 the next file. Runner `slicer PATH`,
`slicerenc N`, `slicerpush`, metrics `slstate`, `slcut1..9` (ms), `slmode`, `slchoke`, `slsel`, `slbrowse`, `slauto`, `sllen`,
`slcursor`; test `sim_hwv2/27_slicer` (sdbeat kicks: cuts within 1 ms). DJ's browser has ".." first outside the root (2026-12-04). **2026-12-07** (the owner: "modifier le start end speed et pitch de manière individuelle de chaque portion", "utiliser [B3] pour
changer le mode de lecture [...] laissé dérouler le samples avec différents paramètres permettant d'en faire un vrai rythme", "je ne
comprends pas la fonctionnalité CHOKE, peux-tu afficher un pop up quand on maintient B2"): each slice its own window `slA[]` / `slB[]`
(from the cuts, `slWins()`; overlapping allowed), speed `slSpd[]` (varispeed, the voice's note) and pitch `slPit[]` (MICRO's shifter: the
granular voices on the Pads' bus C, `audioGranular2SetBus()`, the slice played last sets it); K1-K4 = the last slice played's DEBUT FIN
VITESSE PITCH, encoder B its start. B3 = the run (`slRun`: MANUEL SUITE ENVERS PING ALEA), F1 starts / stops it: a slice a step on the
tempo, scheduled 15 ms ahead on the audio clock (`slRunTick()`, `audioPlayGranular2(..., at)`; with CHOKE one voice `SL_RUN_OSC`, each
step cutting the one before; `audioStopGranular2(osc, at)` for a rest), each step maybe reversed / the last slice repeated / a rest
(F4's chances); a key in a run plays its slice and the run goes on from it. F4 = the options (COUPES, DIVISION, INVERSER, REPETER, SILENCE,
NIVEAU, PORTIONS reset; B turned the line, A turned / B pushed the value). B1-B3 held: their explanation in a popup (`slHelp`). Runner /
bridge `slrun`, `slrunon`, `slsteps`, `slopt`, `slhelp`, `slspd`, `slpit`, `slend`, `sldiv`; test `sim_hwv2/38_slicer_portions_deroule`.
**2026-12-08** (the owner: "modifier une section en même temps qu'on la joue", "B2 = choix de découpage du sample, (8/8 en normal/reverse
ou 16 normal)", "B3 de ton choix", "utiliser le joystick en SLICER, ainsi que dans le menu F4"): **B2 = the cut** (`slN` 8: forward +
reversed rows, or 16 forward, `slSetN()`, `slKeySlice()`; `GRAN2_MAX_SLICES` 16; the detection takes the count, `audioSlicerDetect(idx,
n)`, `slcAnalyse(..., N)`), **B3 = the next file** (`slNextFile()`); CHOKE and the run are F4's first lines (DEROULE, CHOKE). **Live
edits**: K1-K3 and encoder B on a sounding slice send `audioGranular2Live()` (granExec's `GOP_LIVE`: the voice's pad, if it sounds, gets
its blob again with `live_window`, no new start), every 30 ms at most (`slLiveSend()`, the voices in `slVoSlice[]` / `slVoUntil[]`).
**The joystick** (`slJoy()`): X bends every sounding slice's speed +-12 (`slBend`), Y rolls the last slice (up forward, down reversed,
1/8 / 1/16 / 1/32 with the deflection, on the audio clock, voice `SL_ROLL_OSC`); in F4 Y the line, X the value. Runner `sln`, `slbend`,
`slroll`, `slstartN`; test `sim_hwv2/44_slicer_16_direct` (a held slice's speed raised an octave: 200 -> 400 Hz, no restart).
**BREAK merged into SLICER (2026-12-08**, the owner: "intégré dans SLICER le mode BREAK, accessible via B3, qui permet de lire les portions
selon des paramètres (Complexe, roll, retrig...). Il faudra garder le RSD/SYNC de BREAK, à intégrer dans F4"): B3 = the BREAK view (`slBrk`;
MENU_BREAK off HWV2's menu, CLEANUP 3a10): F1 runs BB Gen's MOVE / STAY generator (`slBrkSelect()`, main.cpp's `breakSelectNext()` on slN
slices, its own xorshift `slBrkRng`) a step per F4 DIVISION on one voice (`SL_RUN_OSC`), K1-K4 COMPLEXITE ANCRE ROLL RETRIG (RETRIG: 2 / 3 /
4 / 8 hits in the step, `slBrkSubTick()`), a key held forces its slice at the next step (`slBrkHeld[]`), F4's INVERSER / SILENCE apply;
F4's new lines (after DEROULE; the options scroll, 9 of 12 shown) BREAK SYNC (a step = the length / the slices, `slStepMsNow()`), BREAK
RSD (a new seed), BREAK BOUCLE (OFF / 1 / 2 / 4 bars: the generator restarts from its seed: a pattern that repeats). Runner / bridge
`slbrk`, `slbrksync`, `slbrkseed`, `slbrkloop`, `slbrkretrig`, `slbrkcx`, `slbrkcur`, `slstepms`; test `sim_hwv2/47_slicer_break`.
**STONE + GRANU + BREAK + SLICER = SLICER (2026-12-10**, the owner: "fusionner les modes STONE, GRANU, BREAK et SLICER [...] SLICER
est cool, mais on manque d'intéraction entre le clavier et la lecture du sample, comme dans BREAK [...] GRANU est un algorithme différent
[...] je veux conserver les 2 [...] un mode pitch play [...] ce que faisait le mode STONE [...] sur un double clic de F4 [...] contrôler le
start et end du sample"; picked: F4 CLAVIER AU PAS / IMMEDIAT, STONE / GRANU off the menu, pitch play in fourths with the GAMME):
encoders A / B = the window's start / end on the file (`slW0` / `slW1`, a pixel of `slView()` a detent; the view: the file, or 3 x a short
window), the slices cut in it 300 ms after the last detent (`slRecut()`, `audioSlicerDetect(idx, n, f0, f1)`: the analysis on that part),
the window = the engine's 17th window (`SL_WIN`, `GRAN2_MAX_SLICES` 17), F1 alone loops it; **B3 = the algorithm** (`slAlgo`: PORTIONS /
BREAK / GRANU; `slBrk` is `slAlgo == 1`); **GRANU** = MODE_GRAIN's engine on the window (`slg*`; `audioGrainLoad(path, from, to)` reads
that part, its buffer's limit 2.6 s / 5.3 s LONG; `audioGrainNotePos()` a voice at its own place): the keys = the slices' places, K1-K4
TAILLE DENSITE PITCH SPRAY, F1 the drone, B1 MAINTIEN, B2 FREEZE, the rest in F4 (each algorithm its options: `slOptList()`, `slOptId()`);
**F4 CLAVIER** (a run going): AU PAS (the held key takes the next steps, DEROULE too: `slBrkHeld*`) / IMMEDIAT (now, the run from it,
`slRunNext` from now); **F4 twice = PITCH PLAY** (`slPitch`, `slF4At`: any action between cancels the double tap; `hwv2LayoutFor()`
gives NOTES, `scaleNoteMode()` the GAMME): `slSemisOf()` = the note - C4 - the root - the octave other modes left (the tonic = the sample's
own pitch); stopped: each key the window (F4 PITCH: or the slice picked) at its pitch, B1's mode; a run going: the last key held
transposes it (`slTransp`); GRANU: a grain voice a key. Runner `slalgo`, `slpitch`, `slw0`, `slw1`, `slkeys`, `sltransp`, `slgstate`,
`sloptid`; test `sim_hwv2/61_slicer_fusion` (window, cuts in it, pitch 200 / 267 Hz, AU PAS, IMMEDIAT, transposition, GRANU).
**SLICER in projects** (2026-12-10): `kPj[]`'s "slicer" = `SlSaved` (PSRAM `pjSlicer`: the file, window, cuts, each slice's window /
speed / pitch, the algorithm, every option, BREAK's and GRANU's values); `slPjApply()` reloads the file and applies them once it is ready
(`slPjPending`: no detection again); no file / a file gone: SLICER left as it is. Test `sim_hwv2/62_slicer_projet`.
**2026-12-11** (the owner: "en SLICER > BREAK, quand j'appuie sur une touche, ça force l'algorithme à lire la portion", "pour SLICER > GRANU,
je n'ai pas l'impression que la case sélectionnée impacte le son"): a key TAPPED takes the next step too (`slBrkTap`, `slKeyForced()`:
held keys first; before, a tap released before the step was lost; BREAK and DEROULE, AU PAS). GRANU: its buffer holds ~2.6 s (5.3 LONG)
from the window's start, so every key past it played the buffer's end: in GRANU the window is kept within the buffer (`slgClampWin()`,
"FENETRE x S MAX"), and the grain engine's SPRAY no longer wraps from a sample's start to its end (`grnRender`: clamped; the scan still
loops). Runner `slforced`, `slforcedlast`; test `sim_hwv2/64_slicer_granu_cases_break_tape`. Then (the owner: "quand je passe de BREAK à GRANU, ça réduit beaucoup la zone [...] je veux utilisé la totalité du sample à chaque fois"): the window is no longer cut to the buffer (`slgClampWin()` gone): `audioGrainLoad(path, from, to, fit true)` holds the whole window, its frames averaged by `g_grnDiv` = ceil(window / buffer) (16 at most: past ~42 s on the board its end is cut; a 40 s window ~4 kHz on the board, F4 BUFFER shows the rate; MODE_GRAIN unchanged). **PITCH PLAY ON / OFF = F4's first line in every algorithm** (`SO_PPON`; the old "PITCH PLAY" line PORTION / FENETRE is "PITCH SUR"; the F4 double tap still toggles it).
**PITCH PLAY = F1 at 16 pitches** (same day, the owner: "disponible pour Portion, Break et Granu [...] comme si on faisait un F1 mais dans 16
notes différentes"): a key held = F1 at its pitch (`slPitchKey()`): PORTIONS the window looped (whatever B1 says; F4 PITCH: the slice
picked), a voice a key, stopped at the release; DEROULE / BREAK: the first key starts the run (`slPpRunByKeys`), the last one held transposes
it, none held stops it (a run F1 started goes on at its pitch); GRANU the drone's grains at POSITION, a voice a key. Test
`sim_hwv2/65_slicer_pitch_play_algos`.
**SLICER's sequencer (2026-12-22**, the owner: "B1 et B2 soit utilisé pour les play et rec classique dans les patterns, on utilise déja le
clic encodeur pour sélectionné le sample"; picked: a sequencer of its own, as FM1's): `SlqMem` (PSRAM, `kPj[]` "slSeq" + `slqCur`): 4
patterns of 16..64 steps, 2 slices a step (slice + reversed, a length in steps); `slqStepPlay()` in the shared step block (plays in the
background; the shifter set only in SLICER), TENU / BOUCLE stop a slice after its length. **F1 = PLAY** (the shared clock; a run picked,
DEROULE / BREAK, starts / stops with it in `slTick()`), **F2 = REC** (stopped: step entry at the cursor, the same slice there again taken
off; playing: the nearest step, `slqRecordPress()` / `Release()`; PORTIONS keys only), F2 held + JY / BEAT's PAS the length (`bmMode()`,
`seqCurLen()`), F4's last lines MOTIF (queued while playing) and EFFACER MOTIF (pushed twice); **the files = encoder B's push only**; GRANU's
drone = F4's DRONE (F1 until then; since 2026-12-26 F1 plays GRANU's whole window, below); F1's window loop went (PITCH PLAY's keys still loop it). The line under the waveform starts "P1 05/16
REC". Metrics `slqpat`, `slqn`, `slqlen`, `slqrec`, `slqcur`, `slqhits`, `slqev`, `slqmaxlen`; test `sim_hwv2/108_slicer_sequenceur`.
**GRANU played as BREAK (2026-12-26**, the owner: "le mécanisme de Maintien on / off et freeze on / off via B1 et B2 est archaïque [...]
comme pour le mode break, la totalité du sample se joue, et que appuyer sur les touches permette de sélectionner momentanément une portion
[...] un B2 permettant d'avoir plusieurs pages"; MAINTIEN / FREEZE / DRONE went, test 107 too): F1 (the transport) plays the whole window,
the drone voice (6) from a playhead (POSITION 0 + the engine's scan at VITESSE; set back to the window's start when the transport starts,
`slgPlayheadToStart()` -> `audioGrainScanTo()`; F4 **SYNC** OFF / 1..16 bars = the window over N bars, `slgSyncSpeed()`, the playhead set
back at each N bars' start). A key held = the focus on its slice (`slgHeld` -> `slgCloud()`'s parts), **B1 = the focus**
(`slgFocus`): NUAGE (anywhere in the slices), BOUCLE (a playhead of their own looping them at the speed), FIGE (at their start, SPRAY a
share of their width), SAUT (no parts: the playhead jumps to the slice, `audioGrainScanTo()`). The engine (`audioGrainFocus(mix, mode)`,
`g_grnFocusMix` / `g_grnFocusMode` / `g_grnLScan` in audio_engine.cpp's GRANU section; reset to 1 / NUAGE at `audioGrainOpen()`, so
MODE_GRAIN is unchanged): the share `mix` of the drone's grains goes to the parts, the rest to the playhead: **FONDU** (`slgMorph`, 0..2 s)
crossfades grain by grain, and morphs the FOCUS page's values (size x, density x, pitch +) in; the last parts kept while it fades out;
stopped, a key held plays its slice alone (mix 1). **B2 = K1-K4's page** (`slgPage`, `kSlgName[][]`, `slgFmt()` / `slgEdit()`): GRAIN
(TAILLE DENSITE PITCH SPRAY), LECTURE (VITESSE SPREAD DETUNE ENVERS), FOCUS (F.TAILLE F.DENSITE F.PITCH FONDU), ENVELOPPE (FORME ATTAQUE
RELACHE NIVEAU); F4's GRANU lines are PITCH PLAY, SYNC, COUPES, BUFFER, MOTIF, EFFACER MOTIF. The playhead drawn white (grey under a
focus). Projects: `kPj[]` PJVs `slgPage` ... `slgFFade`. Metrics `slgfocus`, `slgpage`, `slgbars`, `slghead`, `slgmorph`, `slgspeed`,
`slgheld`, `slgplo`, `slgphi`; test `sim_hwv2/134_slicer_granu_focus`.
**The waveform's body** (same day, "ça l'affiche comme un gros paté"): `smpViewWave(..., avg)` also gives each column's mean level (the block
path: the column's lowest block peak; the fine view: mean |x| x 2.2, `fineAvgs()`), `wavePaint(..., avg)` draws the peak grey and the body
by level (SLICER's view).
**The input instead of a file** (2026-12-05, the owner): the browser's first line "ENREGISTRER L'ENTREE" records MICRO's input setup (`micApply()`, no monitor) to `/REC/SLICEnnn.wav` + live .smp, 60 s at most; a key / F1 / F2 / B pushed / B1-B3 stops it and loads it as a file, raised to -1 dBFS (`audioGranular2SetBoost()`, `GranSample::boost`). Runner `slrec`, `slrecline`, `slboost`; test `sim_hwv2/32_slicer_entree`.

## SAMPL's sequencer; BEAT deleted (2026-12-22)

The owner: "je veux intégrer dans SAMPL la possibilité de play / rec un pattern, et donc on pourra supprimer le mode BEAT" (picked: F1 PLAY,
F2 REC; BEAT's code deleted, not listed in CLEANUP). micro.inc's "SAMPL's sequencer" block (`smq*`, SLICER's model): `SmqMem` (PSRAM, `kPj[]`
"micSeq" + `smqCur`), 4 patterns of 16..64 steps, 4 keys a step each its length; `smqStepPlay()` in the shared step block, only while SAMPL is
shown (its keys are borrowed there), each key stopped after its length. F1 = PLAY (the shared clock), F2 = REC (stopped: step entry at the
cursor, the same key again taken off; playing: the nearest step, `smqRecordPress()` / `Release()`), F2 held + JY / BEAT's PAS the length
(`bmMode()`, `seqCurLen()`, `seqLenJoy()` in `micTick()`). The monitor (F1 until then) and the input's REC mode (F2) are F4's ECOUTE / REC
ENTREE (`MO_MON`, `MO_RECIN`), then MOTIF / EFFACER MOTIF. Runner verbs `micarmtog` / `micmontog` (the old F2 / F1 in the MICRO tests),
metrics `smqpat`, `smqn`, `smqlen`, `smqrec`, `smqcur`, `smqhits`, `smqmaxlen`; test `sim_hwv2/113_sampl_sequenceur`. **MODE_BEAT** (the MPC
Sample's ideas, 2026-12-08: real-time recording, NOTE REPEAT, 16 LEVELS, FLEX...) is gone: `src/modes/beat.inc`, its menu entries, metrics
`beat*`, test 45; the recents key is "recent5"; a project saved in BEAT opens SAMPL. `src/beat_menu.inc` (F2's double-tap panel) stays.

**MENU_RESET** (2026-12-22, the owner: "un mode RESET, qui, quand clique dessus, redémarre le synthé"): an AUTRE item (HWV2), no mode:
`selectMenuItem()` calls `grvRestart()` (pending settings saved, "REDEMARRAGE", then `esp_restart()`; the simulators reload / exec
themselves; the runner counts `resets` with `g_resetNoExec`). Test `sim_hwv2/112_reset`.

**The key LEDs' guard** (same day, the owner: "quand j'accède à SIREN, certains touches sont anormalement illuminés"): HWV2 has 35 LEDs but
the grid's indexes go to 39 (`KBD_GRID_IDX` 40): the guards `idx >= NUM_LEDS + 4` dropped index 39, so one key kept the previous mode's
colour. Every such guard is `KBD_GRID_IDX` now (main.cpp and the modes' .inc).

## MODE_GRAIN — GRANU redone, one sample on one page (2026-12-08, `src/modes/grain.inc`)

The owner: "repenser le mode GRANU : manipulation d'un seul sample, le tout sur une même page, un vrai sampler granulaire [...] EVIL PET"
(design only). The menu's GRANU opens MODE_GRAIN (the old MODE_GRANULAR2: CLEANUP 3a9). Its own DSP, audio_engine.cpp's "GRANU" section:
24 grains (sin² window, SHAPE moves its peak), 7 voices (6 keys in fourths + the DRONE, each an envelope and a grain train at random
intervals), from POSITION + the scan (SPEED, 0 = FREEZE) + SPRAY, DETUNE, ENVERS (a share reversed), SPREAD; a sample's grains stay within
its frames (its end and start do not join). **The buffer comes from the shared arena** (`g_arena`, under `g_arenaMtx`, `kGrnArenaKeep` 64 KB
left to the parts: board 227 KB = 2.6 s (the simulator's arena is bigger: 3.4 s); LONG: averaged by pairs, 22 kHz, ~5.3 s; the Pads heap had
~150 KB free), taken / freed by the loader
task (`grnService()`, after `slicerStep()`), handshake `g_grnReadOk` / `g_grnReading`; a file is read from its .smp cache (4 blocks a pass).
REC: `grnRecBlock()` from `audioInputBlock()` (MICRO's input, `micApply()`), once from the start or LIVE (a ring, the grains behind the
write head, FEEDBACK the overdub). The UI's settings through a sequence lock (`audioGrainParams()`). Controls: encoder A the position,
B the speed (pushed FREEZE), K1-K4 TAILLE DENSITE PITCH SPRAY (B3 ALT: SPREAD DETUNE FORME ENVERS), B1 MAINTIEN, B2 REC, F1 DRONE, F2 the
files (DJ's browser), F4 options (REC mode, FEEDBACK, BUFFER LONG, ATTAQUE, RELACHE, OCTAVE, NIVEAU, SAUVER -> `/REC/GRAINnnn.wav`),
JX scrub, JY bend. SAMPLES bus. Runner `grainfile PATH`, `grainpush`, `grainopt LINE D`, metrics `grain*`; test `sim_hwv2/46_granu_evilpet`
(the runner's `micin` amplitude is a fraction: 0.25, not 8000). Board (2026-12-08): the buffer 227 KB, boot and entry fine.

## MODE_DJ — two decks (2026-12-01, `src/modes/dj.inc`)

The owner: "mixer deux sons ensemble, ainsi que de faire des transitions [...] une piste A et B, pilotées par les potentiomètres A et B"
(the joystick's click does not work: the encoders' pushes). audio_engine.cpp's DJ deck is now two (`g_djDeck[2]`, `g_dj` a macro on
`g_djCur`, `DjSel` in every `audioDJ*(..., deck)`; pads 57 A, 58 B, 59 the grains; `kPadStone` = B's), each its level (`audioDJSetGain`,
volume x the crossfader), DJ filter (`audioDJSetFilter`: the pad blob's SVF, filter 2 = high-pass, a marked GrvEP-fusion change in
`sampler_modules.cpp`) and loop (`audioDJLoop(beats)`: the stutter window). UI (2026-12-02, the owner: "un simple F dédié [...] F1 play / pause, F2 FX, F3 file select, F4 rec"; "un zoom et un défilement
dynamique"; "une pseudo détection des tempo / bpm"; "les encodeurs A et B servent à défiler les 2 pistes"): the encoders scroll deck A / B
(`djScroll()`: a beat of its detected tempo a detent, a bar turned fast; the clock's beat while none: "un tic [...] 1 BPM, de manière à
garder les 2 extraits synchro"), their pushes play / pause A / B (`djPush()`; A's push is not the menu here: PLAY held is); the
joystick X the crossfader (moves while held), Y the zoom (`kDjZoomSec[]` 2..32 s); K1 K2 the speeds, K3 K4 the filters; B1-B3 the picked
deck's LOOP / REVERSE / STUTTER (`djModeBtn()`); F1 PLAY, F2 FX (`fxTriggerBtn()` 1), F3 the files (`s_djBrowse`: B turned the cursor, A / B
pushed a file into deck A / B), F4 REC; rows: PLAY A B / SYNC A B (`djSync()`: speed to the other's played tempo, the nearest octave, then a
jump to the same fraction of the beat), the cues, deck A / B picked / to the start, held cuts / crossfader. The waveforms scroll centred
on the playhead (`audioDJViewWave()`: the block peaks over any frame window, not the fine view), beat ticks under them. The tempo:
`djDetect()` once per load (`audioDJGetLoadGen()`), from `audioDJPeaks()` (one peak per 2048 frames, ~46 ms): the onsets' (positive
differences) autocorrelation, the best comb of 8 beat lags (fractional, interpolated) over 86-172 BPM in 0.05 steps, then the first beat's
phase; the first 4096 peaks (~3 min). A cache made before the block peaks has none: the loader task reads them from its frames (`djPeaksStep()`,
only while no pad sounds: read during playback they took the streams' card time, 183 underruns in 20 s on the board), then keeps them in a
side file `/grvsmp/cache/<hash>.pk` (read at once at the next load); the tempo once a minute of them is read, the view once all are.
Board (2026-12-02): two MP3s of /music, 137.1 / 164.1 BPM found, SYNC, both playing at load 0.48, no underrun. The screen's lower part (2026-12-02, the owner: "dessine une grille correspondant aux 16 touches, avec à l'intérieur texte et/ou
logo"): F1-F4 as rounded buttons ("Fn" tag + action) above, as on the board, then the crossfader + zoom line between them and the grid
(the owner: "sépare les F1-4 des 16 touches"), the 16 keys as a 4 x 4 of 32 x 8 cells (`djCell()`: an icon and / or a word, deck A's
orange / B's cyan, inverted when on). Runner `djdir PATH`, `sdbeat NAME SEC BPM [OFFSET_MS]` (a WAV of kicks), metrics `djplaya` ... `djzoom`, `djview`, `djcursor`, `djbpma/b` (x 10, as played), `djposa/b` (ms); test `sim_hwv2/13_dj`.
**The scrolling zoom in STONE and MICRO (2026-12-02**, the owner: "fais le zoom défilant dans STONE et MICRO aussi"): the joystick's Y
zooms x2..x16 past the mode's own view (`stoneZoom`, MICRO's `s_micZoom` in `micView()`), the view then follows the playhead while it
sounds (`audioStonePlayFrac()`, `audioKeyPlayFrac()`: the pad's `pads_position()`), else STONE's window centre / MICRO's edge last moved
(`s_micEdge`: the encoders edit finer there); the playhead drawn inverted. STONE's Y is the zoom on HWV2 only (the first board keeps Y on the list).
HWV2's encoders in STONE (2026-12-02, the owner: "que l'encodeur A et B soient la position et le zoom, les K1-4 ne permettent pas un
réglage correct d'une portion"): `stoneEnc()`, A the portion's position (a pixel of the view a detent, x8 fast), B its size around its
centre (1/8 octave a detent, x4 fast; the view, 3 x the portion, zooms with it); B pushed opens the list (`stoneList`: B moves it, pushed
again loads and gives the encoders back). Runner `stonestart`, `stonelen` (x 1000), `stonelist`. Board bridge (and runner): `stonefile PATH`, `stoneenc A|B N`, `dj load|play|sync|scroll|start D [N]`, `djdir PATH`; board run 2026-12-02 (LHPTL.mp3: portion 1/16, a note held, load 0.40, no underrun). Runner `stonezoom`, `stoneplay`, `miczoom`, `micplay`; test `sim_hwv2/15_zoom_defilant`.
**Encoder B in every file browser (2026-12-01)**: turned it moves the shared browser's cursor (`hwv2SdBrowserLines()`: SAMPL, STONE, GRANU,
MEDIA, BREAK, SAMPS's FICHIERS view, FM1's bank browser), pushed it picks (the click chain; `hwv2PatSi()` is -1 while SAMPS / FM1 browse,
so it no longer opens "SUPPRIMER PAT"). Runner `sdpathlen`; test `sim_hwv2/14_navigateur_encodeur`.

## MODE_PARAM and the game interface (2026-11-27)

The owner: "un mode paramètre [...] le BPM par défaut, le volume par défaut, la qualité audio par défaut, l'interface
graphique par défaut", and "une interface [...] plus visuelle, avec des logos, des animations, et une méthode de navigation
entre les menus comme un jeu vidéo" (picked: a world map; a load profile; the classic menu kept as a choice).
`GrvSettings g_set` (main.cpp's "GENERAL SETTINGS" block, before RACK's code) is kept in the flash ("grvep"/"settings",
saved 0.8 s after a change and at the mode's exit), loaded in `setup()` after `menuRecentLoad()` (`grvSettingsLoad(true)`:
`bpm`, `gVolGlobal`; `bright` 2026-11-30: the LEDs' `FastLED.setBrightness()` and the screen, `grvSettingsApplyBright()`: HWV2's backlight has no control, so `g_grvBrightPct` scales the colours sent; HWV1: the OLED's contrast); no key = the factory values (BPM 100, volume 100 % = `kVolUnity`, NORMAL, CLASSIQUE: the boot is
as before). The quality profile: `qFxLoadMax()` (ECO 0.70 / NORMAL 0.85 = `FX_LOAD_MAX` / HAUTE 0.90), `qRackFmMax()` /
`qRackStrMax()` (ECO 4 / 12, else 6 / 24) and `audioSetQuality()` (ECO: the SIREN's reverb off). The mode is
`src/modes/param.inc` (MENU_PARAM, first of AUTRE). The game interface is `src/menu_game.inc` (`uiGame()`): it keeps the
classic menu's state (`menuCategory` = the land, `menuOnTabBar` = on the map, `menuRow` / `menuCol` = the house), so
`selectMenuItem()` / `menuBack()` / P2 / P3 / the keys' cross are unchanged; `menuMove()` on the map calls `gmMapMove()`
(the nearest land in that direction), `drawScreen()` calls `gmDraw()`. A new view (`gmMenuPoll()`, every `loop()` pass:
the simulator draws only forced frames) opens an iris over 350 ms. Every logo / icon is drawn with u8g2 primitives
(no bitmap). Since 2026-12-01 eight cards (the list scrolls): the brightness split in three (`bright` the screen, `brightKeys` the keys' LEDs = FastLED's global, `brightPots` the knobs' LEDs = `g_grvKnobLedMul` in `hwv2LedsBoard()`), and **LANGUE** FR / EN (`g_set.lang` = `g_grvLang`): `include/oled.h`'s `GrvTrDisplay` wraps the display type (`GRV_OLED_T`), its `drawStr()` / `getStrWidth()` go through `grvTr()` (main.cpp's "LANGUAGE" block: the phrases of `src/lang_en.inc`, then a binary search per word, the word's case kept); a new French word on screen: add it to `src/lang_en.inc` (sorted). Settings saved before (8 bytes) load with their brightness on all three. Test `77_langue_luminosite` (`parkeys`, `parpots`, `parlang`). Screenshots of the game menu and every mode: `docs/captures/` (README there says how to remake them). Runner: `ui classic|game` (not saved), `settings reload`; test `73_parametres` (simulator only: on the board
it would write the owner's settings).

## MODE_MASTER — the mixer (2026-11-16)

Each sound source's own gain, -36 dB (off) .. +12 dB, kept in the flash ("grvep"/"mixer"): `audioSetBusGain()` /
`audioBusPeak()` (audio_engine.h's `MixBus`: SYNTH = main + mod engines + strum, DRUMS, SAMPLES, 303, FM1, FM2, RACK,
SIREN: 8 since 2026-11-27, rows of 12 px, one mute column each; `MixSaved` version 3, a saved 6-track one is mapped).
DRUMS and SAMPLES share the Pads engine, so their gain goes into the blobs (`sendDrumBlob()`, `smpGain()`; a change
re-sends like the volume), the others are scaled after their render (`mixBusScale()`), which also keeps each one's
peak for the meters (the pads' peak goes to whichever of the two has a pad sounding, `pads_playing()`). UI:
`mixerTick()` / `mixerPots()` / `mixerKey()` / `drawMixer()` in main.cpp. Since 2026-11-18 it also manages the
patterns: the joystick up / down or P2 selects a track (`mixSel`), left / right its pattern (`mixPatStep()`, GEST's 8;
`kMixSeq[]`: DRUMS 0, SAMPL = SAMPS 3, 303 1, FM1 2), P1 = the selected track's gain (not the master volume); a mute is not restored at boot (2026-12-04, the owner: "de base, aucune piste ne soit mute": the gains are),
P3 = the BPM, P4-P7 = the first 4 tracks playing (`mixPotTrack()`, frozen while they are turned), a key column mutes,
B1 = the shared clock's play, B4 = the selected one back to 0 dB, the joystick click opens the selected track's mode
(`kMixMenu[]`, as the menu would; `mixDrill`: the click there comes back to MASTER, except in RACK and SAMPS whose click is
their own). In a mode with its own track (`modeBus()`), P1 sets that track's gain, not a mode level applied to the whole
output (the sequencers in the background jumped in level at each mode change; test `49_volume_modes`). Test `39_master`.

## ECO = the audio at 16 kHz, set live (2026-12-07; 32 kHz until 2026-12-20)

The owner: "fais le mode eco avec la fréquence réduite", then "je ne veux pas 2 versions [...] mais régler le mode eco dans les
paramètres audio quality" (picked: the whole engine at a run-time rate, no restart). PARAM's QUALITE AUDIO = ECO sets the audio at
`GRV_ECO_SR` (audio_engine.h: 16000 Hz since 2026-12-20, 32000 before), NORMAL / HAUTE 44100 (`qSampleRate()`; applied 1 s after the last turn, `grvSettingsTick()`; at boot `audioInit()` starts at the
saved one). **The rate is a variable**: the vendored engine's `sc::kSampleRate` / `kControlRate` (`engine/dsp/config.h` / `.cpp`,
`sc::set_sample_rate()`; `kMaxSampleRate` = ENGINE_SR = 44100 sizes the buffers), Braids' tables both built and picked
(`braids::braids_set_rate()`, `resources_sr.cpp`), Plaits' `kSampleRate` / `a0` variables, osc_engines' `tabs()` one set per rate (all
marked GrvEP-fusion). FM1 / FM2: Felucca takes its rate at compile time, so `src/felucca_host_eco.c` builds the host again with
`felucca/src/fe_tables_16k.h` (its functions `feeco_*`, `src/felucca_host_eco.h`); audio_engine.cpp's `fe_*` macros call the host of the
rate (`g_feEco`), `feRateSwitch()` loads the last instrument and knobs in the other. **`audioSetSampleRate(sr)`**: the blocks silent
(`g_rateHold`), `audioRateCoeffs()` (every coefficient of GrvEP's own DSP: `srPole()` / `srK()` for one-poles given at 44.1, the
limiter, DRIVE, SIREN's lines, METAL's `metalRate()`...), the main / T303 / mod / RACK engines `shutdown()` + `load()` (new instances:
a module computes its coefficients at its creation), the master FX modules made again, then `audio_out_set_rate()` (the HAL: the I2S
clock changed by the audio task between two blocks; the simulator reopens its device). The Pads engine is NOT reloaded (its voices take
the rate at each start; reloading under the card loader's reads would free their rings): its pads are stopped. The drums cooked at
boot keep their rate (`g_drumCookSr`). main.cpp's `audioRateResync()` sends the FX chain, METAL / MACHINE pads, SIREN's FX again; a
mode's own sound (T303, the synth's shape) at its next entry. **Write new DSP from `kSampleRate` (a variable), never 44100 or a
`constexpr` of it; a coefficient computed once goes into `audioRateCoeffs()`.** Runner / bridge `rate 16000|44100|0` (any rate under 44100 = ECO's) (0: the quality's;
the bridge restores it at `end`), metric `rate`; test `sim_hwv2/43_eco_16k` (FM1, drums, METAL, RACK, 303, STONE, REVERB + DELAY
across two switches: the same pitch and level). Board (2026-12-08, one image, switched live by the bridge's `rate`): FM1 / the kick /
METAL / RACK / T303 at the same pitch and level at 32 and 44.1 kHz, no clip; the 131 FM1 instruments x 8 keys at 32 kHz: load avg 0.40
(0.47 at 44.1), max 0.81, 7 instruments losing voices to the governor (24 at 44.1); idle load the same before and after a 32 -> 44.1
round trip (0.195 / 0.197); internal free after boot 49.2 KB (the second Felucca host).
**16 kHz (2026-12-20**, the owner: "je veux que le paramètre de qualité ECO soit à environ 16 kHz"; picked: Felucca ported to 16 kHz,
not FM1 kept at 32 and resampled): Felucca's generator goes down to 16000 (`felucca/tools/gen_engine_tables.py`: FS_MIN, the pitch cap
0xFFFFFFFF under 26.5 kHz) and `dsp.c` takes FS >= 16000 (`FE_OCT` -1 under 31183: the one-poles a shift less), all GrvEP-fusion;
Braids has a `sr16000` table set (`resources_sr.cpp`, from the friend's gen_mi_tables.py) except its oscillator increments, which
overflow at 16 kHz: 32 kHz's table an octave shift less (`braids_inc_sub`, digital / analog_oscillator.cpp). Fixed for 16 kHz (each
the same at 44.1): METAL's filter `2 sin(pi fc / fs)` (fc <= fs / 4: sin(pi) closed it, METAL mute), the engine EQ's mid peak and
DUO's filter under 0.45 fs, HADAMARD's damping in Hz (`kRefRate / kTankSR`: its tail died 10x sooner), SIREN's feedback / comb
low-passes (`srK()`), Plaits' snare / hi-hat per-sample decays and the snare's resonator Q (`plaits::kRateScale` = ENGINE_SR / fs).
Limits: Braids' percussions, DUST / TWIN ring longer at 16 kHz; anything above 8 kHz is clamped; `rack_prices.inc`'s ECO column is
32 kHz's (rerun `tools/rack_cost/`). Sim: the 131 FM1 instruments (`tests/sim/30_fm1` at 16 kHz: 659 checks), the FX stability, the
74 OSC waves compared.

**DRUMS2 blew up in ECO** (2026-12-31, the owner: "même en mode qualité audio ECO [...] le son grésille"): `acoustic_dsp.inc`'s Chamberlin filters, clamped at 0.22
of the rate with a wide damping, rang to full scale at 16 kHz (CL.HAT, OP.HAT, TOM 1, PED.HAT at 32113). Under 30 kHz they run twice a sample (`g_acX2`), the
noise x0.6 (the same amount spread over 8 kHz instead of 22), a make-up per model (`kAcEco[]`; MACHINE's `kMacEco[]`). **After a DSP change compare each sound's
peak at 16 and 44.1 kHz** (`rate`, `measure`). Test `sim_hwv2/150_drums2_eco`.

## CPU: the two cores, the silent renders, FM1's voices (2026-12-07)

The owner: "certains instruments de FM1 crash quand on joue plusieurs notes en même temps", "regarde l'utilisation cpu [...] utiliser
correctement l'entièreté du esp32 s3". **Measure first**: the bridge's `cpu` (each core's tasks in %, from a tick hook: `src/cpu_probe.cpp`,
plus the inputs' scan cost) and `prof` (the render's stages in us per 64 frames: `audioProfTake()`, cycle counts in
`audioEngineRenderBlock()`), metrics `load`, `loadb` (core 0's job), `fecap1` / `fecap2`, `dualcore`, `fesplit`.
- **FM1's "crash"** was the CPU: an 8-key chord on the heaviest instruments took 1.1..1.6 of the block (HOWL 1.64, KOTO 1.52, DARK PAD
  1.47...; late blocks, dropouts). `feVoiceGovern()` (end of each render): 3 blocks over 80 % (or core 0's job over 60 %) and a part
  sounding 3 voices or more, the part with the most loses one (`fe_set_voice_cap()`: the oldest fades out over a block, a new note then
  steals); under 55 % one comes back every 400 ms. Board, the 131 instruments x 8 keys: max load 0.79, no dropout, 24 instruments capped
  (down to 2). The simulator forces a load: runner `govload PM`; test `sim_hwv2/41_fm1_voix_charge`.
- **The silent renders** (`QuietSkip`): the main engine and the Pads (with MICRO's pitch shifter on bus C) rendered silence every block,
  ~210 of 1451 us. Now only while busy (a note held, `pads_busy()`: a voice in use or a start waiting, a marked GrvEP-fusion change in
  `sampler_modules.cpp`) or a command waits, and 400 ms after their output fell silent; an FM part with no voice is not rendered; the
  test tap runs only while the bridge measures. Idle load 0.41 -> 0.20 (FM1), METAL pattern 0.39 -> 0.23.
- **Core 0**: idle 45-60 % before, a third of it the inputs' scan (`src/hwv2/board_hwv2.cpp`: 60 ADC reads of ~50 us every 10 ms):
  the knobs read in turns now (4 a pass, each every 20 ms, 3 reads, smoothing 0.3), the scan task 35 % -> 20 %. **audio2** (pinned
  to core 0, `feStart()` / `feFinish()`) takes SIREN / METAL / MACHINE while core 1 renders the Engines, only while the load asks for it
  (`g_sideOn`: on past 50 %, off after a second under 42 %); always on, an FM chord rendered there starved core 0's idle task and the
  **task watchdog rebooted the board** (it watches IDLE0, not IDLE1). **Splitting FM voices across the cores is off** (`kFeSplit`):
  measured, a voice costs 0.045 of a block on core 1, 0.069 on core 0 alone, 0.16 on core 0 while core 1 renders, core 1 slowing too:
  the two cores contend for the memory (voices' state moved to internal RAM, render code in IRAM: no change). On this chip more work
  in parallel is not more throughput for the audio; the gains were in not doing useless work.
- Felucca's state (`trk`, `va_v`, envelope tables, ~5 KB) is in internal RAM now (`fe_alloc()`), the host's part `g_pt` per thread
  (`__thread`); the render is `fe_render_begin()` / `fe_render_voices(mask)` / `fe_render_stopped()` / `fe_render_end()`.

## CPU: the FX budget

The audio task (core 1, alone since `loop()` moved to core 0) reports its load each second; `audioLoad()` is that
render average over the block budget (1451 us). `overlayFxToggle()` refuses an FX whose cost (`kFxCostUs[]`: measured
on the board on 2026-11-17, the load each FX added under a held FM1 chord) would take the load past `FX_LOAD_MAX`
(0.85; it was 0.70 while `loop()` shared core 1 and starved — the owner: "FX REFUSE CPU 70 %" with 2 FX). At 0.87 the
board had ~80 late blocks a second and no dropout (the DMA ring holds ~8.7 ms). Under that chord 13 FX fit below 70 %.
What made the FX cheaper (2026-11-17): the hand-written FX without a float division or a libm call a sample (DRIVE
220 -> 120 us, TAPE 195 -> 106, TREMOLO 87 -> 31...), `applyMasterFx()` in IRAM (from the flash, the cache the display
shares doubled TAPE's real cost), and `SC_HOT` on the engine's Phaser / Flanger / Compressor / Shifter / TunedComb
(marked GrvEP-fusion changes). Moving the small FX's state from the PSRAM arena to internal RAM gained ~3 %: not done.
**The FX benchmark**: build with `PLATFORMIO_BUILD_FLAGS="-DGRVEP_FX_BENCH"` and read the `[FXBENCH]` lines (each FX
alone, the types that change the code, all 16; silent: timed in `setup()` before the audio output starts). DRIVE
primes its loudness match from the first chunk when switched on (it burst +23 dB for ~50 ms, test `42_drive_attaque`).
**DRIVE redone (2026-12-22**, the owner: "que ça n'impacte pas le volume du son, et que les différents type d'overdrive aient bien plus
de caractère"): `driveShape()` (audio_engine.cpp): OVRD the lows split at 720 Hz and added back clean, the mids into an asymmetric
tanh; DIST the highs above 1 kHz +1.5x before a hard cubic clip; FUZZ a biased x + 0.45 x|x| into tanh, a gate under 12 % of the peak
(sputter), DC out; FOLD a triangle fold rounded to a sine fold. The loudness match compares both sides weighted (+6 dB above ~1.5 kHz,
`kDrvW`) over 250 ms (was plain RMS, 80 ms), gain 0.02..8; Tone 700 Hz .. 17.5 kHz, default 0.75 (7.6 kHz; 0.6 at 3.6 kHz hid the
harmonics). FM1 chord: RMS -2.1..+0.3 dB, brightness 0.08 -> 0.12..0.27. Test `sim_hwv2/111_drive_caractere`.
RACK sits 4 dB above its old level (`kRackGain`: -8 dB on 2026-11-13, +12 dB on 2026-11-26, the owner: "règle le rack à 0 dB par défaut" — his MASTER RACK track was at +12; a saved mixer of version 1 gets its RACK gain 12 dB lower, `mixLoad()`), FM1 12 dB lower (`kFm1Level`).

## RAM is tight on real hardware — measure, don't guess

The ESP32-S3's internal DRAM (~320KB) is shared by `main.cpp`'s ~19K lines of state, the
engine instances' static state (each `Engine` is dominated by its `ENGINE_CMD_RING` command
queue — kept at `-DENGINE_CMD_RING=32` in `platformio.ini`), FreeRTOS stacks and the SD/USB
drivers. The simulator has effectively unlimited RAM and catches none of this:
- Too large a static buffer overflowed DRAM at link time; too small an engine heap failed
  `Engine::load()` silently (`Err::NoMem`) and starved a later `xTaskCreatePinnedToCore()`
  (frozen OLED, no other symptom). Free internal heap after boot was **~10KB with AMY**,
  **~78KB without it** (2026-11-01, SD mounted), **~65KB** since the FX code went to IRAM (2026-11-17), **~102KB** since the UI tables went to PSRAM (2026-11-24).
- **PSRAM is shared too, and the board has only 2 MB** (measured 2026-11-13): `audioInit()` carves it
  once, in order — the Pads heap (576 KB since 2026-12-10, 784 before; `kPadsReserve` keeps back the rest), the punch history
  (176 KB), then **one shared arena** (`g_arena`, 879 KB on the board, the simulator gets the same) for
  the master FX (314 KB) and the four parts' engines (main 37, T303 32, mod 31, RACK the rest) — and
  `kArenaKeep` (96 KB) for the streaming workers and later small tables. Nothing asks the PSRAM for a
  big block after boot: each engine used to have its own fixed heap (~335 KB reserved and idle), and
  RACK, created last, found none. The `[PSRAM]` / `[HEAP]` boot lines are the map; every part's
  `load()` / `gc()` holds `g_arenaMtx` (the audio thread only tries it). `structure/ENGINE_PLAN.md`.
- Big tables that aren't touched by DMA go to PSRAM (`smpBigAlloc()`); this framework has
  no PSRAM `.bss` (`CONFIG_SPIRAM_ALLOW_BSS_SEG_EXTERNAL_MEMORY` is off): **`EXT_RAM_ATTR` / `EXT_RAM_BSS_ATTR` expand to
  nothing** (a deprecation warning), the "PSRAM" pattern banks marked with it sat in internal RAM until 2026-11-24. A static
  table the UI alone uses is declared `PSRAM_TABLE(name, type);` + `#define name PSRAM_TAB(name)` in main.cpp (allocated,
  zeroed, by `psramTablesInit()` at the start of `setup()`, used as before): 13 tables (28 KB), static RAM 135.7 -> 107.9 KB,
  internal free after boot 72.7 -> **102 KB** (board, 2026-11-24). **Never allocate PSRAM during static initialization**: the
  board's `qio_qspi` libs have no `CONFIG_SPIRAM_BOOT_INIT`, the PSRAM joins the heap in `initArduino()`, after the
  constructors, and a static-init `heap_caps_malloc(MALLOC_CAP_SPIRAM)` fails (`smpBigAlloc()` then silently takes internal
  RAM: the first version of `PSRAM_TABLE` gained nothing on the board). The boot line `[PSRAM] UI tables: N bytes (M of them in
  internal RAM)` must say 0. The map, what is left and why: `structure/RAM_BUDGET.md`
  (proposition 06). Boot failures (a task not created, an engine not loaded) go to `[BOOT] FAILED`, a popup and DIAG.
- **The SD card's DMA cannot reach the RTC RAM, and the driver does not say so** (2027-01-02, the owner: "si je reset le synthé, le sample
  peut être chargé"; board: SAMPL, FM1, SAMPL = every .smp refused, each header the same garbage): the 8 KB of RTC fast memory are in
  malloc()'s heap (precompiled option); a file's stdio buffer landing there was read / written "with success" while nothing moved
  (ESP-IDF 5.5's `sdmmc_host_check_buffer_alignment()` checks the alignment only). Probably also the earlier "writes lost without an
  error" (files of zeros). `include/rtc_ram.h` takes all of it first thing in `setup()`: the keys' task's stack, the rest held (boot line
  `[BOOT] RTC RAM: ... 0 free`). **Never put in MALLOC_CAP_RTCRAM anything the card reads or writes.** "sdRead"'s stack went to PSRAM and the
  cache check's files to 512-byte buffers: SAMPL's heap 12 -> 16 KB, its minimum 5 -> 10 KB.
- **A card that "fails" can be internal RAM** (2026-12-10, the owner: loads / recordings refused on a freshly formatted card): static RAM had grown 140 -> 153.8 KB, the heap after boot was ~11 KB with a 7.6 KB largest block, and FatFs / fopen / the SDMMC bounce buffers failed ("unreadable (err 2)", a project written as zeros). HWV2's display buffers (`shown`, `shownAttr`, `shownBg`) went to PSRAM and the cordic's six 1 KB scratches became one (`cordic_bins_scratch()`, GrvEP-fusion): static 153.1 -> 143.9 KB, "I2S running" 36 -> 45 KB, the menu's heap 20 KB (block 12 KB). Board 2026-12-10: a MICRO take recorded and replayed, a project saved, read back and loaded. Read the bridge's `heap` / `heapblk` / `heapmin` before blaming a card. **A write can be lost without an error** (2026-12-10, the owner: "je n'arrive plus à save la config dans SAMPLE" after
  many takes): FatFs's sector buffers are in PSRAM (`CONFIG_FATFS_ALLOC_PREFER_EXTRAM`), the SDMMC bounces them through internal DMA
  RAM, and with ~10 KB free the file kept its size but held zeros. `pjSaveConfig()` now reads the file back whole and compares an
  FNV-1a checksum (`pjWriteConfig()` / `pjCheckConfig()`), retries 3 times, logs `[PROJ] ... saved (try N, X bytes)` and says
  "CARTE: ECRITURE PERDUE" when all fail. Board 2026-12-10 (OMNI, I303... deleted): "I2S running" 46.7 KB, SAMPL with 16 takes
  16.4 KB (block 8 KB), two saves right at the first try. Then (the owner: "fais le 2 et le 3"): **a 4 KB write reserve** (`include/sd_reserve.h`): taken at the end of
  `setup()` (boot line `[SD] write reserve held`), handed back to the heap only while card writes run (`SdWriteGuard`, nested, any
  task: the project panel / pjTick / LOAD, irTick, the ticks of MICRO LOOP DUO SLICER DJ LOAD GRANU, `SmpImporter` / `SmpLiveWriter`'s
  writes, the cooked drums, DJ's peak file), taken again after; **a new card writer goes inside a guard.** METAL's sine table and
  pads' patches moved to PSRAM (`metalAlloc()`, 6.6 KB): static RAM 142.5 -> 135.9 KB.
- **2026-12-22, the internal heap at ~10 KB after boot again** (the owner: "après avoir été jouer dans d'autres modes, je n'arrive plus à
  charger de samples dans SLICER"; board: `[SD] write reserve held; internal free 9988`, ~5 KB once SAMPL's streams held the 4 KB
  read bounce): the IRAM had grown to 147 KB (`.iram0.text`: Reverb / Hadamard / Erosion / eqRun since 12-15) and DRUMS2 / SERUM added
  their state. Moved to PSRAM: DR2's live grids (`dr2Vel` / `dr2Mod` / `dr2SynthVel` / `dr2T303Vel`), GAMME's `s_chKey`, `grvTr()`'s
  buffers, LOAD's delete list (PSRAM_TABLEs), the ACOUSTIC voices (`g_acV`, taken with the pads' patches: rendered from a local copy).
  Static RAM 152.3 -> 144.9 KB; board: "I2S running" 41.3 KB, after boot 17.4 KB, ~12 KB after a tour of the modes. Bridge: `heap`.
- `tools/check_ram_budget.py` (run in CI) fails a build whose static RAM grows more than
  512 bytes over `tools/ram_budget.txt`. After a deliberate increase: flash, read the
  `[AUDIO] I2S running; internal free ...` boot line, then `--update`.

## The four build targets

| Target | Source | Build |
|---|---|---|
| **ESP32-S3** (real hardware) | `src/` + `engine/` via PlatformIO | `pio run -e esp32-s3-devkitc-1` |
| **Linux/Windows desktop simulator** | `src/` + `engine/` + `simulator/` via SDL2 | `cd simulator && ./build.sh` (Linux) or `./build_windows.sh` (cross-compile a Windows .exe) |
| **Android APK** | `src/` + `engine/` + the same SDL2 simulator, native C++ | `./build_native_apk.sh` (first run: `cd android-native && ./setup_android.sh`) |
| **Web (WASM/Emscripten)** | `src/` + `engine/` + `web/` via Emscripten | `cd web && ./build.sh`, see `structure/WEB_SIMULATOR.md` |

`platformio.ini`'s `src_dir` is the repo root (not the default `src`) specifically so its
`build_src_filter` can pull in both `src/` and `engine/` as one firmware image — mirrors
`SevenistSynth_RitualMachine/apps/ritual_machine/platformio.ini`'s own `src_dir = ../..`
for the identical split. `simulator/CMakeLists.txt` and `web/CMakeLists.txt` each have
their own `ENGINE_SOURCES` glob doing the same job for their targets.

Full commands (flashing, monitor, `--install`, release builds, etc.) are in the root
`README.md`.

If PlatformIO ever seems to build stale objects (or a link step can't find an object file
after switching build flags):
```bash
rm -rf .pio/build/esp32-s3-devkitc-1
pio run -e esp32-s3-devkitc-1     # first run after clearing can hit a transient SCons error; just re-run
```
Switching `PLATFORMIO_BUILD_FLAGS` (e.g. a temporary instrumented build) invalidates the
whole cache: a plain upload with unchanged flags only recompiles what changed (~1 min).

## Architecture docs (`structure/`)

**The code's map: `codemap/`** (2026-12-01, the owner: a Graphify-style index as plain .md, so a new session need not read the whole code):
`codemap/README.md` (by hand: the layers, the threads, where to change what), then `codemap/GRAPH_REPORT.md` (god nodes, communities, their
links), `codemap/communities/*.md` (each section's functions, lines, calls), `codemap/SYMBOLS.md` (every function's file:line). Generated by
`python3 tools/codemap.py` (2 s): **rerun it after a big change** (a new mode, moved code) and check the README still holds.

Deep-dive documentation lives in `structure/` — see `structure/README.md` for an index.
Taking over the project? Read `structure/HANDOFF.md` first (owner's working agreements,
current state, pitfalls, pending work). Then `structure/SOFTWARE.md` (modes, FX chain; its AMY channel map is historical) and
`structure/TEMPLATES.md` (the shared UI conventions every mode follows — read this before
adding a new mode, most of the wiring is copy-a-template-and-fill-in-the-blanks).

`docs/GUIDE_UTILISATEUR.md` is the end-user manual (French), not developer documentation.

## Testing methodology

**Automated headless tests first** (`tests/sim/README.md`; a `tests/sim` script whose line `#@HWV1` says it tests the first board's
controls is skipped by the HWV2 run, 2026-12-09: RACK's 16, 17, 18, 21): `tests/run_sim_tests.sh` builds
the simulator and runs every `tests/sim/*.txt` script through `grvep_sim --test` — the real
firmware code with no window/sound card, a virtual clock (`millis()`/`delay()`), and audio
rendered offline through `audioEngineRenderBlock()` (the exact function the audio output
calls for every block). Scripts drive modes/keys/pots/buttons/FX and `expect` on RMS/peak/clipping/
brightness, mode, FX order. The whole suite runs in seconds; CI
(`.github/workflows/ci.yml`) runs it plus the ESP32 build and the static-RAM budget check
(`tools/check_ram_budget.py`, baseline in `tools/ram_budget.txt`). For a new behavior, add a
script (calibrate with `show`, then `expect`) rather than temporary `setup()` injection;
the temporary-instrumentation recipes below remain for what the runner can't reach yet
(e.g. real hardware, OLED inspection beyond `oled f.pbm`).

**Testing on the board itself (2026-11-22, the owner: "fais en sorte de pouvoir tester par toi-même via l'usb")**:
`~/.platformio/penv/bin/python tools/hw_test.py tests/sim/X.txt [--reset] [--verbose]` plays a tests/sim script on the
real board over its serial port (the CH343 bridge, `/dev/ttyACM*` "USB Single Serial"; the firmware's side is
`src/hw_test.cpp`, built in by default with `-DGRVEP_HW_TEST`). Each line goes as `T> #N VERB ARGS`, answered
`T< #N ok [VALUE]` / `err`; the verbs call main.cpp's `simt*` hooks (compiled for the board too), a key goes through the
keyboard task (`kbdInject()`), the joystick is overridden (`g_testJoy*`), and `wait` is real time. **The output is muted
from the first command** (the owner: "en n'oubliant pas de mute le clavier"): the measures (`rms`, `peak`, `clip`, `jump`,
`hz`...) are taken in `audioOutRender()` before the mute (`audioTestStatsGet()`); `end` (always sent) or 60 s without a
command releases the test's keys, stops the transport and unmutes. Board-only verbs / metrics: `ls PATH` (the card,
spaces as `|`), `sdbench PATH` (a card read's cost: 16 x 4 KB into internal RAM / PSRAM / with a 512-byte buffer, random,
16 KB reads, raw sectors), `heap`, `heapblk`, `heapmin`, `psram`, `psramblk`, `psrammin`, `load`, `stacks` (the tasks' high water), `mixinfo` (the mixer's
saved gains: **a bus muted in the owner's MASTER is silent on the board**, RACK's is, 2026-11-24 — an `rms` of 0 there is not a bug). Both: `aleaset PAD PATH`
(a fixed file on an ALEA pad, a reproducible kit), `smpreads` (the streams' card reads since `measure`), `keyled R C
white|color`. The `[SMP]` line also gives a read's average / worst time and the files reopened. **The board's levels depend on its VOLUME knob as it sits** (2026-12-31: the same script gave 10080 then 2100 RMS, the owner had turned it): a script comparing levels starts with `knob VOL 0.7`. The sim-only verbs (`sdgen`, `wav`,
`realtime`...) are skipped: the owner's card is never written. Opening the port may reboot the board (the script waits
for its answer). The rule below still holds for anything heard: the bridge's runs are silent.

**Simulator first, then the board — always.** The owner hears the synth while it's being
tested, and unvalidated hardware runs have produced horrible sounds (e.g. 13 FX switched on
at once over a chord). Any scenario about to run on the ESP32 must first run *as is* (same
steps, FX, params) as a `tests/sim` script: check peak/clip/levels (and record a `wav` when
in doubt), fix anything harsh, and only then port it to the board — short, at moderate
volume — saying in the report which hardware steps were pre-validated in the simulator.

- **Interactive GUI automation (`xdotool` driving the SDL window) has proven unreliable**
  in sandboxed/headless environments partway through past sessions — inputs stop reaching
  the app despite correct window IDs/focus. This is an X11/WM-level issue, not a code
  regression; don't spend long debugging it.
- **The reliable fallback is headless boot-time injection**: temporarily edit `setup()` to
  force a mode/state and fire the sequence of actions you want to test, verify via
  `Serial.printf`/`fprintf(stderr, ...)` output (redirect stdout/stderr to a file, `grep`
  it) and, for anything audio-observable on the board, a tap in `src/audio_out_esp32.cpp`'s
  audio task (or, better, the `[AUDIO]` statistics it already reports). On
  real hardware without a serial monitor attached to a TTY, read `/dev/ttyACM*`/
  `/dev/ttyUSB*` directly with `pyserial` instead of `pio device monitor` (which refuses
  piped/non-interactive stdin) — toggle RTS low→high→low first to force a clean reset so
  the baud-rate framing lines up with the bootloader's own banner. **Always remove the
  temporary instrumentation before finishing** — grep the diff for stray `TEMP DBG`/debug
  defines before considering a fix done.
- `setup()` runs to completion before `loop()` ever starts — a test that blocks with
  `delay()` inside `setup()` will never see `loop()`-driven ticks (10ms modulation engines,
  sequencer clocks, etc.) run at all. Either drive those ticks manually in a loop inside
  `setup()` (e.g. call the tick function directly, `delay(10)` between calls) or restructure
  the test to not need `loop()`'s natural cadence.
- The two extra simulator windows (spectrogram + real-time EQ curve, see README) are the
  fastest way to visually sanity-check a filter/EQ/FX change, especially with the NOISE
  category instruments (WHT/PINK/BRWN) whose full-band spectrum makes a filter's frequency
  response immediately visible.
- Kill any simulator process you started for a test before finishing your turn —
  `pgrep -af grvep_sim` / `kill`. Background instances left running (especially ones still
  holding a note or looping FX) both hint at test state you haven't cleaned up and can make
  a *later* test's audio device contend with a zombie instance and hang.

## Recurring bug classes worth knowing about

These have each shown up more than once across different modes — worth checking for by
default when touching related code:

- (AMY-era classes — a full `amy_event` reconfigure killing a sounding voice, shared FX not
  reaching dedicated oscillator ranges — are gone with AMY: every sound now goes through
  `audioEngineRenderBlock()`'s single master FX chain.)
- **The simulator lists a folder in name order** (`simulator/hal/SD.h`'s `nextEntryName()`, 2026-12-08): readdir() follows the
  filesystem (ext4: a hash seeded per disk), so a draw among a folder's entries (ALEA) gave GitHub's CI other files than here and
  52_alea's golden failed there only. A test whose result depends on a listing is then the same on every machine. (Check such a
  test with its card on another filesystem: copy `tests/sim/assets/` to a `/dev/shm` dir, `GRVEP_SD_ROOT=` it.)
- **A test that streams a sample from the SD must run `realtime on`** before waiting on the
  load: the sampler's loader task works in real time, the test runner renders ~50x faster.
  A test that passed by luck broke once rendering got cheaper (AMY's removal). (A `sleep` under
  `realtime on` used to leave the rendering behind the wall clock, which then caught up unpaced
  and starved the loader: a far start in a long sample stayed silent. `sleep` now keeps pace.)
- **Every mode has its line in `kModes[]`** (`src/modes/mode_table.inc`, 2026-11-24, proposition 05): its name, its flags
  (`MF_SEQ`) and, for a mode moved into its own file under `src/modes/` (BATT, DIAG, LANIM, LIFE so far), its hooks (enter,
  exit, play, button, key, pots, tick, draw, leds, labels), which main.cpp's central switches call before their own cases.
  It replaced the positional `kIsSeq[]` / `kVizMode[]` (a short `bool[]` zero-padded in silence: DR2 lost its filter at every
  exit; a short `const char*[]` crashed): each entry carries its `AppMode` and a `static_assert` checks the order, so a new
  `AppMode` without its line, or a line out of place, does not compile. A mode's file is `#include`d at the end of main.cpp
  (it sees every static there, its own state stays in the file). Test `62_modes_fichiers` (goldens made before the move).
- Before adding a new FX or mode, check whether an existing generic mechanism already
  covers what's needed rather than adding a special case — e.g. the generic modulation-slot
  engine (`ModSlot`/`gModSlots[]`) can automate any `fxList[]` param already; a bespoke
  fixed-destination FX (the project used to have a dedicated filter-cutoff-only "LFO" FX
  slot) is redundant once that exists.
- **The pots are endless encoders: a value that belongs to a selection moves by `rawDelta`, from its own value.**
  `pots[i].value` is one running integral per physical pot, shared by every pad / part / module / mode: mapping it
  absolutely onto a selected item's value set a newly picked pad to the last one's (the owner, 2026-11-24: kick at -5,
  clap picked, its first touch -> -5). Fixed in DRUMS (P4-P6), RACK (modules' P4-P7 and P2 target, FM / STRINGS pages:
  `rackVpPos()` / `rackVpSteps()`, a virtual position re-taken from the target's own value), the FX automation overlay
  and GEN's P2; TRIBE, TRIG, ALEA, SAMPS, EUCLI, FM1, DR2, MASTER were already relative. The global params of 303S / I303
  / BREAK / DJ / OMNI / EXP* / SWARM / GEN / NOOB* / LIFE still map `pots[].value` absolutely (a pot turned in another
  mode moves their first touch). The pot popup (`drawPotPopup()`) reads the picked pad's values live (`potLive()`:
TRIBE, TRIG, ALEA, SAMPS, DRUMS, and the FX's when P4-P7 are theirs), its gauge too (it drew `pots[].value`, where the
previous pad left the pot), and a step's leftover fraction is kept per pot and per pad / step (`potAcc()`: a kick's
-0.8 semitone no longer eats the clap's first +1). On the board the sensors' noise can add a step to a test's turn: give
board-run expectations a step of margin. Test `68_potards_relatifs` (`drumpadpitch`, `drumpaddecay`, `drumpadvol`,
`drumpad`, `tribepitch`).
- **A mode's key hook runs on the keys' task (`audioHdlr`, priority 22, 5 KB of stack), not in `loop()`.** Card work there (opening /
  closing a file, a .smp, a map saved) races `loop()`'s own writes and the small stack: SAMPL crashed switching takes (2026-12-06). Set a
  request flag and do it in the mode's tick (MICRO's `s_micReqStart`, SLICER's `slRecStopReq`, `irStopReq()`).
- **`constrain()` is Arduino's macro on the board: it evaluates its value up to three times.** A value with a side effect (a pot's
  `stepped()` / `rel(acc, ...)`, which consume an accumulator) then moved 2-3 steps, past the clamp: NOISE's K2 crashed the board
  (a palette past its table, a division by zero, 2026-12-03); METAL / MACHINE's model, MOD's shape, TRIG's groove could leave their
  tables too. Use `grvClamp()` (main.cpp, evaluates once) for such values. The simulator's `constrain` is now the same macro.
- **The engine's Shaper `drive` is in octaves of gain** (Q8: 256 = x2, clamped at x64), not a
  multiplier — go through `shaperDriveFromGain()`. Writing a plain gain there made the 303's
  P2 fold silence SAW and pinned the 303 disto / REP at x64.
- **Exact-equality thresholds and flat clamps near a parameter's own range boundary are
  fragile, in two different ways.** (1) A hard `value >= 18000.0f`-style bypass check can
  flicker unpredictably even at a fixed knob position, because an exponential pot-to-value
  mapping (`mn*powf(mx/mn, potValue)`) doesn't reliably land exactly on the literal even at
  `potValue==1.0` — plain float rounding in `powf` is enough to land a few units on either
  side. (2) A flat clamp like `fminf(value, ceiling)` applied above some threshold can turn
  a large fraction of a knob's travel into a dead zone with zero perceptible change (e.g.
  capping FILT's cutoff at a patch's native ~994Hz made ~half the pot's range — everything
  from 994Hz to 18000Hz — sound identical). The fix in both cases: don't gate on
  "value crossed a threshold" — either add real margin/hysteresis, or better, replace the
  clamp with a continuous remap so the *whole* physical range of the control stays
  meaningful (see `remapCutoffResToNative()` in `audio_engine.cpp`). The same "half the
  control does nothing" symptom can also come from splitting one physical pot into two
  logically-independent halves (e.g. a BPM-sync toggle whose "off" half didn't drive the
  displayed rate at all) — reads to a user as "the pot got stuck," worth checking for
  whenever a single control's range is conceptually divided into sub-modes.
- **GIF playback (MEDIA/`MODE_VID`) is simulator/Android-only.** `imgDecodeGifFrames()` (in
  `simulator/hal/jpegdec.h`) uses stb_image's already-vendored GIF decoder
  (`stbi_load_gif_from_memory`); the ESP32-side `include/jpegdec.h` copy is a stub that logs
  and points at `tools/to_bvid.py` — no on-device LZW/multi-frame GIF decoder has been
  written (a much bigger undertaking than the existing hand-rolled streaming PNG decoder in
  that same file, and not something to attempt untested against real hardware).

## Working method: delegate the collecting (the owner, 2026-11-16)

To save the main model's usage, split the work by role:
- **Collect: subagents on `haiku` or `sonnet`** (the Agent tool with `model`; `Explore` for searches). They read
  the code, find files, functions and call sites, and gather excerpts, logs and measurements. Use `haiku` for plain
  lookups (where X is defined, which files call Y) and `sonnet` for collecting across several files (tracing a path
  through main.cpp / audio_engine.cpp, summarizing a mode's wiring). Give each one a precise question and the
  answer's expected form (paths with line numbers, short excerpts). Several independent questions go out in
  parallel.
- **Think and decide: the main model (Opus).** It reads the subagents' reports, works out the design and makes the
  decisions. It writes the edits itself and runs the builds, tests and board steps.
- Subagents report facts. They never decide or edit the tree. Their reports are a starting point: check a key
  line yourself before building on it.
- A file or function already read in the session, or a one-line `grep`, needs no subagent.
- **The project's agents** (`.claude/agents/`, 2026-11-20, the owner: "les agents les plus intelligents réfléchissent,
  les moins coûteux lisent le code et les sorties de commandes"): `lecteur` (haiku: where X is, who calls Y, a short
  excerpt), `collecteur` (sonnet: tracing across files, a mode's wiring), `executant` (haiku: the full test suite, a
  build, a log — returns pass/fail and the failing lines, never flashes). All three are read-only.
  `.claude/settings.json` makes sonnet the default model of any other subagent. Flashing the board, its serial
  reads, the diff check and a single short test the main model is calibrating stay with the main model.
- No plugin is installed (ecc was removed on 2026-11-20: ~48K tokens a session, unused here).

## Conventions

- Commits are made only when explicitly requested — don't `git add`/`commit`/`push` as a
  side effect of finishing a task, even a large one. Report what changed and wait.
- No `Co-Authored-By` / Claude attribution line in commit messages (the owner's Claude Code
  setting `includeCoAuthoredBy: false`).
- "Done" means built cleanly for the target(s) touched, `tests/run_sim_tests.sh` passing,
  *and* the change itself verified (a new/updated test script where it fits), not just
  "compiles."
