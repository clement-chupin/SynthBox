# engine/core/heap.cpp

engine/core/heap.cpp, lines 8-87, 6 functions (vendored: keep changes minimal and marked).

Called from: [src/main.cpp § TRIG — Elektron-style trigs (the owner, 2026-11-21)](./src_main_cpp_TRIG_Elektron_style_trigs_the_owner_2026_11_21.md) (11), [src/smp_import.cpp](./src_smp_import_cpp.md) (11), [src/hw_test.cpp](./src_hw_test_cpp.md) (9), [src/audio_engine.cpp § SLICER: the transients (2026-12-04)](./src_audio_engine_cpp_SLICER_the_transients_2026_12_04.md) (7), [src/audio_engine.cpp](./src_audio_engine_cpp.md) (4), [src/audio_engine.cpp § DUO: a two-channel DJ mixer of the two inputs (2026-12-01, MODE_DUO)](./src_audio_engine_cpp_DUO_a_two_channel_DJ_mixer_of_the_two_inputs_2026_12_01_MOD.md) (4), [src/felucca_host.c](./src_felucca_host_c.md) (3), [src/project.inc](./src_project_inc.md) (2), [src/theme_sprites.inc](./src_theme_sprites_inc.md) (2), [engine/modules/mi_osc.cpp](./engine_modules_mi_osc_cpp.md) (2), [src/main.cpp § CONTROL LABELS (simulator/terminal legend)](./src_main_cpp_CONTROL_LABELS_simulator_terminal_legend.md) (1), [simulator/sim_spectrogram.cpp](./simulator_sim_spectrogram_cpp.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 8 | `Heap::next(Hdr *h)` |  |  |
| 13 | `Heap::init(void *mem, size_t size)` |  |  |
| 29 | `Heap::alloc(size_t bytes)` |  | next |
| 55 | `Heap::free(void *p)` |  | next |
| 69 | `Heap::largest_free()` |  | next |
| 76 | `Heap::check()` |  | next |
