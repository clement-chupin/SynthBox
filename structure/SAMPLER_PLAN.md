# Sampler and controls plan (the owner, 2026-11-18)

The owner's requests (French, verbatim in the session):
- Every mode follows the same button scheme: **B1 play, B2 rec, B3 FX, B4 pattern / octave / the mode's special**;
  **B4 held + joystick** = patterns (JX previous / next, JY down = clear with a popup), as FM1's joystick did. The
  **joystick alone only changes the sound** (pitch, filter, rhythm, the sample / grain position); a mode's former
  joystick function (navigation) is reached by holding one or two buttons. Adapted to each mode.
- The sample modes merged into **one SAMPLER mode with pages**; a **real granular** engine; files and folders chosen as
  ergonomically as possible; **no kit saving**, but a **history of the samples / folders loaded**, and P2 changes the
  sample within its folder. Recordings and patterns of samples, sample portions and grains, playing on the shared
  clock like FM1's, so the mode can be left to add other parts to the running pattern.

## Step 1 — buttons (validated 2026-11-18; done 2026-11-18)

Physical buttons are remapped per mode (`btnMap()` in main.cpp) onto each mode's former handler indices, so the
handlers keep their logic; the button row labels are permuted the same way (`ctrlLabelsFor()`). B1, B2 and B4 act at
their release (a button held with the joystick does the navigation instead, `g_physJoyUsed`); B1 held 600 ms opens the
menu in every mode (the FX-on-B1 700 ms hold is gone); B3 = FX (punch on press, the menu on release) everywhere.

| Mode | B1 · B2 · B3 · B4 | Joystick alone | Held + joystick |
|---|---|---|---|
| FM1 | PLAY · REC · FX · OCT (kit: BANK) | X bend, Y filter | B4: JX patterns, JY down clear |
| DRUMS | PLAY · REC · FX · PAT | X swing, Y velocity (shared) | B4: patterns / clear |
| 303S | PLAY · PATCH · FX · PAT | X bend, Y filter | B4: patterns / clear; B2: JX wave, JY octave |
| SAMPS | PLAY · REC/MAP · FX · SEQ/PAD | PAD view: the file list; SEQ view: swing / velocity | SEQ view, B4: the pad |
| GEST, GEST2 | PLAY · LOOP/LIVE · FX · COPY | swing / velocity | GEST2 303: B2 + joy wave / octave |
| EUCLI | PLAY · BANK · FX · RESET | swing / velocity | B4: JX rotate, JY lane |
| OMNI | BEAT · BANK · FX · OCT | the strum (unchanged) | — |
| I303 | ARP · ENV · FX · PATCH | X bend, Y filter | B4: JX wave, JY octave |
| RACK | PAGE · SUPPR · FX · MODULE | the cursor (2026-11-24: no B4 to hold; a bend would need another control) | B4 held: the cursor too |
| SAMPL / STONE / GRANU | (until SAMPLER replaces them) | unchanged | — |
| DJ | PLAY · MODE · FX · BROWSE | unchanged (scratch, grain) | — |
| BREAK | PLAY · FILE · FX · RSD/SYNC | — | — |
| NOOB | PLAY · OCTAVE · FX · — | — | — |
| LIFE, GEN | PAUSE · — · FX · — | — | GEN: B4: generator / voice |
| SWARM | — · — · FX · — | the attractor (unchanged) | — |

## Step 2 — the shared file browser

One browser for every sample mode: no 31-entry cap (pages), folders first, JX right = enter / left = up, preview on a
short dwell, long names scrolled, each file's length, the last folder per mode, and the **history** (the last samples
and folders loaded, kept in the flash). P2 = the next / previous sample of the current folder.

## Step 3 — SAMPLER, one mode with pages

Keys = pads; a pad = a file + its window (start / end), loop (off / loop), direction, pitch, gain, play mode.
Pages: PADS (play, record), EDIT (the zoomed waveform of the selected pad; chop N equal / on the attacks, filling the
next pads), CHROMA (one pad across the keyboard, STONE), GRAIN (step 5). DJ and BREAK stay modes of their own (BREAK
plays a pad's slices). SAMPL / SAMPS / STONE / GRANU leave the menu (kept in the tree, structure/CLEANUP.md).

## Step 4 — recording

As FM1: B1 play, B2 rec (live, quantized; step entry when stopped), patterns of 16 steps, a step = up to 4 pad hits
{pad, velocity, length, an optional window / pitch lock}; GEST's 4th row (replacing SAMPS's), on the shared clock, in
the background. Grain parameters moved by the joystick while recording are kept per step.

## Step 5 — the granular engine

A new engine module (GrvEP-fusion, marked): grains read from a window kept in memory (the runtime marks' heads, or a
resident window), position / size / density / spray / pitch, the joystick on X = position, Y = spray.

## Done

- 2026-11-18: step 1 (buttons; test 45).
- 2026-11-18: loop crossfade, runtime marks, the zoomed waveform from the audio, `[SMP]` (CLAUDE.md, "Windows and loops").
- 2026-11-18: STONE's window moved under a held note (a crossfaded jump, marks added while it plays, the zoom read once still; test 47).
- 2026-11-19: SAMPS, several samples at once (a start without its head waits for its data; end heads only when the memory
  is plentiful; test 48). MASTER: the click opens the selected track's mode (test 39).
- 2026-11-19: SAMPS as DRUMS: 8 pads, per-step alterations (REV, RND, 50%), P4-P7 per pad (pitch, length, volume, RND
  range), REC (test 50).
