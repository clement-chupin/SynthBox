# src/NoteMap.cpp

src/NoteMap.cpp, lines 12-109, 16 functions.

Called from: [src/scale_menu.inc](./src_scale_menu_inc.md) (14), [src/modes/gene.inc](./src_modes_gene_inc.md) (3), [src/main.cpp § DISPLAY](./src_main_cpp_DISPLAY.md) (2), [src/arp_menu.inc](./src_arp_menu_inc.md) (1), [src/hwv2/hwv2_map.cpp](./src_hwv2_hwv2_map_cpp.md) (1)

| Line | Function | Description | Calls (in the repo) |
|---|---|---|---|
| 12 | `scaleLongName(Scale s)` |  |  |
| 14 | `noteNameOf(int semi)` |  |  |
| 16 | `scaleName(Scale s)` |  |  |
| 37 | `scaleSizeOf(Scale s)` |  |  |
| 38 | `scaleInterval(Scale s, int deg)` |  | scaleSizeOf |
| 40 | `NoteMap::setRoot(uint8_t semi)` |  | buildMap |
| 45 | `NoteMap::setScale(Scale s)` |  | buildMap |
| 50 | `NoteMap::nextScale()` |  | buildMap |
| 55 | `NoteMap::setOctave(int8_t oct)` |  | buildMap |
| 60 | `NoteMap::nextOctave()` |  | buildMap |
| 66 | `NoteMap::buildMap()` |  |  |
| 83 | `NoteMap::getMidiNoteByIdx(int idx)` |  |  |
| 91 | `NoteMap::getMidiNote(uint8_t row, uint8_t col)` |  |  |
| 97 | `NoteMap::isNoteKey(uint8_t row, uint8_t col)` |  |  |
| 101 | `NoteMap::isMenuKey(uint8_t row, uint8_t col)` |  |  |
| 105 | `NoteMap::getMenuButton(uint8_t row, uint8_t col)` |  | isMenuKey |
