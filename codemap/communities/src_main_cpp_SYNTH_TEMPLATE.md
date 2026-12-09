# src/main.cpp § SYNTH TEMPLATE

src/main.cpp, lines 9796-9816, 2 functions.

> Shared button layout for every "synth-like" instrument mode (plays notes across the keyboard with one active timbre): B1=FX, B2=Scale/Arp, B3=Env, B4=preset/instrument list. B1 and B2 are wired globally in handleButton (search "template default"); B4 is wired via the two functions below. To add a new synth-template mode: 1. Add it to the B1/B2 global mode lists in handleButton. 2. Add a case here returning its preset-browser overlay type, and another in synthTemplateInitPresetBrowser seeding that browser's cursor to the mode's current preset (so opening it doesn't jump to an unrelated item).

Called from: [src/main.cpp § SEQUENCER TRANSPORT](./src_main_cpp_SEQUENCER_TRANSPORT.md) (2)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 9796 | `synthTemplatePresetOverlay(AppMode m)` | Shared button layout for every "synth-like" instrument mode (plays notes across the keyboard with one active timbre): B1=FX, B2=Scale/Arp, B3=Env, B4=preset/... |  |
| 9803 | `synthTemplateInitPresetBrowser(AppMode m)` |  |  |
