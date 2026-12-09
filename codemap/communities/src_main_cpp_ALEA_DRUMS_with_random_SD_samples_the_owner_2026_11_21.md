# src/main.cpp § ALEA — DRUMS with random SD samples (the owner, 2026-11-21)

src/main.cpp, lines 5679-6108, 43 functions.

> « un mode drums mais avec des samples choisis aléatoirement sur la carte SD... La première rangée joue le sample, la deuxième sélectionne un sample aléatoire, la troisième revient en arrière, la quatrième est le séquenceur » (16 steps on 2 pages). 8 pads on the sampler's keys 32-39 (ALEA_KEY_BASE), their own 4 patterns, the SAMPL track's gain. A random pick walks the card from its root (a random entry per folder, folders and short audio files alike) a few entries per loop() pass (alPickTick()): never a long stall, never a listing of the whole card. "Short": what converts in a moment and fits a drum: under ALEA_MAX_SEC, read from the file's header (alAudioSeconds(): a WAV's data size over its byte rate, an MP3's Xing / Info frame count or else its bitrate), and checked again once loaded (the converted length). The first entry fills the 8 pads (2026-11-21, the owner: "init avec des sons...

Calls into: [simulator/hal/Arduino.h](./simulator_hal_Arduino_h.md) (19), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (11), [src/main.cpp § DRANI STATE](./src_main_cpp_DRANI_STATE.md) (3), [src/main.cpp § TRIBE — an Electribe-style rhythm machine (the owner, 2026-11-21)](./src_main_cpp_TRIBE_an_Electribe_style_rhythm_machine_the_owner_2026_11_21.md) (2), [src/smp_import.cpp](./src_smp_import_cpp.md) (1), [src/main.cpp § SAMPLE BROWSER](./src_main_cpp_SAMPLE_BROWSER.md) (1)

Called from: [src/main.cpp § LOOP](./src_main_cpp_LOOP.md) (18), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (13), [src/main.cpp § NOTE KEY AUDIO HANDLER](./src_main_cpp_NOTE_KEY_AUDIO_HANDLER.md) (7), [src/main.cpp § RACK STATE (MODE_RACK)](./src_main_cpp_RACK_STATE_MODE_RACK.md) (5), [src/main.cpp § TRIBE — an Electribe-style rhythm machine (the owner, 2026-11-21)](./src_main_cpp_TRIBE_an_Electribe_style_rhythm_machine_the_owner_2026_11_21.md) (2), [src/main.cpp § LED UPDATE TASK](./src_main_cpp_LED_UPDATE_TASK.md) (2), [src/main.cpp § MODE_MASTER: the mixer](./src_main_cpp_MODE_MASTER_the_mixer.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 5679 | `alEnsure()` |  | smpBigAlloc |
| 5687 | `alPatLen()` |  |  |
| 5688 | `alPlayed()` |  | alPatLen |
| 5689 | `alLenChange(bool twice)` | x2 / /2 (8 <-> 16): the 2nd half a copy, or what a /2 hid | alEnsure, alPatLen, seqLenLimit, seqLenPopup |
| 5706 | `alStepUnlock(uint8_t pat, uint8_t pad, uint8_t step)` |  |  |
| 5710 | `alLe32(const uint8_t* b)` | A WAV's / MP3's length in seconds from its header, or -1 when it cannot be read. |  |
| 5711 | `alBe32(const uint8_t* b)` |  |  |
| 5712 | `alAudioSeconds(File& f, bool mp3)` |  | alBe32, alEnsure, alLe32 |
| 5760 | `alDecayMs(uint8_t p)` |  |  |
| 5761 | `alGain(uint8_t p)` |  |  |
| 5762 | `alFileName(uint8_t p)` |  |  |
| 5766 | `alLenMs(float len)` |  |  |
| 5767 | `alDbGain(float db)` |  |  |
| 5769 | `alStepPitch(uint8_t pad, int step)` | A step's values: its own (lk) or else the pad's. |  |
| 5773 | `alStepLen(uint8_t pad, int step)` |  |  |
| 5777 | `alStepVol(uint8_t pad, int step)` |  |  |
| 5788 | `alStreamOn(uint8_t q)` | A streamed pad sounding, or hit in the last 60 ms (its note not yet taken by the engine: several pads on one step) | audioKeySounding, audioKeyStreamed, millis |
| 5792 | `alStreamRoom(uint8_t pad)` |  | alStreamOn, audioKeyStreamed, audioStopKey |
| 5807 | `alPlay(uint8_t pad, float vel, int step = -1)` | step -1: the pad's own values (a key, a new pick); | alDbGain, alLenMs, alStepLen, alStepPitch, alStepVol, alStreamRoom, audioKeyLoaded, audioPlayKeyEx +1 |
| 5816 | `alSetPath(uint8_t pad, const char* path)` |  | audioLoadKey |
| 5823 | `alPush(char (*st)[128], uint8_t& n, const char* path)` | The 3rd row's "back": the pad's previous sample (the one replaced by the last pick). |  |
| 5827 | `alNavPopup(uint8_t pad)` |  | alFileName, bigPopupShow |
| 5833 | `alBack(uint8_t pad)` | the joystick's left: the sound before (the current one kept for the right) | alPush, alSetPath |
| 5840 | `alForward(uint8_t pad)` | the joystick's right: back towards the last drawn | alPush, alSetPath |
| 5847 | `alPickRequest(uint8_t pad)` |  | alEnsure |
| 5849 | `alFillEmpty()` | The mode's entry: every empty pad gets a random sound, without playing it. | alEnsure |
| 5868 | `alInDir(const char* path, const char* dir)` | (a card of long tracks and a few drum folders), the least used by the pads first (was: always the last one, so the 8 pads all came from one folder) |  |
| 5874 | `alDirUses(const char* dir)` |  | alInDir |
| 5879 | `alPathUsed(const char* path, uint8_t pad)` | on a pad already, or in this pad's history |  |
| 5884 | `alDirLearn(const char* dir)` |  | random |
| 5892 | `alDirPick()` | A retry's start: a learned folder (the least used by the pads, ties drawn), or one of its parents, drawn (the owner's card, 2026-11-22: 6 folders at the root... | alDirUses, random |
| 5910 | `alDead(const char* path)` |  |  |
| 5914 | `alDeadLearn(const char* path)` |  | alDead, random |
| 5919 | `alSkipDir(const char* n)` |  |  |
| 5922 | `alEligible(const char* n, bool isDir)` |  | alSkipDir, isAudioFile |
| 5923 | `apOpen()` |  |  |
| 5929 | `apRestart()` |  | apOpen |
| 5930 | `apFail()` | this try found nothing: from the root again, or give up | alDirPick, apOpen, apRestart, bigPopupShow |
| 5945 | `alPickDone(uint8_t pad, const String& full)` |  | alPush, alSetPath |
| 5957 | `alPickTick()` |  | alAudioSeconds, alDead, alDeadLearn, alDirLearn, alDirUses, alEligible, alPathUsed, alPickDone +4 |
| 6022 | `alLoopTick()` | Each loop() pass: the walk, the pads' load state, the hit asked while a file was loading. | alFillEmpty, alPickTick, alPlay, audioKeyError, audioKeyLengthMs, audioKeyLoaded, audioStopKey |
| 6048 | `alPatClear()` |  | msgShow |
| 6052 | `alCurPat()` |  |  |
