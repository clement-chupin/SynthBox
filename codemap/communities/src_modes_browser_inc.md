# src/modes/browser.inc

src/modes/browser.inc, lines 11-68, 6 functions.

> The shared file browser (moved out of dj.inc on 2026-12-06: DJ, SLICER and SAMPL / MICRO use it): one folder's audio files and sub-folders, folders first, by name; ".." first outside the root. Included before micro.inc. the browser: the folder's entries (PSRAM: 160 x 40), folders first

Calls into: [src/smp_import.cpp](./src_smp_import_cpp.md) (1), [src/main.cpp § SAMPLE BROWSER](./src_main_cpp_SAMPLE_BROWSER.md) (1)

Called from: [src/modes/dj.inc](./src_modes_dj_inc.md) (11), [src/modes/grain.inc](./src_modes_grain_inc.md) (7), [src/modes/slicer.inc](./src_modes_slicer_inc.md) (6), [src/modes/micro.inc](./src_modes_micro_inc.md) (5), [src/modes/inrec.inc](./src_modes_inrec_inc.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 11 | `djBrowse(const char* path)` | ---- the browser ---- | isAudioFile, smpBigAlloc |
| 36 | `djBrowseFirst(const char* path)` | a folder, the cursor on its first sound | djBrowse |
| 40 | `djBrowseUp()` |  | djBrowse |
| 51 | `djBrowseMove(int d)` |  |  |
| 57 | `djEntryPath(char* out, size_t n)` |  |  |
| 62 | `djOpen()` | a folder: into it | djBrowse, djBrowseUp, djEntryPath |
