# Third-party code, data and credits

GRV·MINI's own material is under the [LICENSE](LICENSE) (CC BY-NC-SA 4.0 with two additional permissions). The parts
below were written by other people: they keep their own licenses, whose notices must ship with any copy, source or
binary (a firmware or simulator build is a copy). When code is copied, ported or generated from someone else's work, add
it here and keep its original notice in the source.

## Included, under their own licenses

| What | Where | Author | License |
|---|---|---|---|
| Felucca-Engines (the FM-1 firmware's synthesis engines) | `felucca/` | Leo Kuroshita (@kurogedelic), Hügelton Instruments | MIT, `felucca/LICENSE` |
| Mutable Instruments DSP (Braids, Plaits, stmlib) | `engine/mi/` | Émilie Gillet | MIT, `engine/mi/LICENSE` |
| SOPHIE metallic FM percussion, ported (METAL mode) | `src/metal_sophie.inc` | Matt Estela; digisophie contributors | MIT, notice in the file |
| U8g2 display library | `lib/U8g2/` (simulator), PlatformIO dependency (firmware) | Oliver Kraus | BSD 2-clause, `lib/U8g2/LICENSE` |
| JPEGDEC (JPEG decoding on the board, MEDIA's photos) | PlatformIO dependency (`hwv2`) | Larry Bank (bitbank2) | Apache 2.0 |
| stb_image (images in the simulators) | `simulator/hal/stb_image.h` | Sean Barrett | public domain or MIT, in the file |
| miniaudio | `simulator/third_party/miniaudio/` | David Reid | public domain or MIT-0, in the file |
| FastLED | PlatformIO dependency | FastLED contributors | MIT |
| Adafruit TCA8418, Adafruit BusIO | PlatformIO dependencies (first board) | Adafruit Industries | BSD / MIT |
| libhelix-mp3 (MP3 decoding on the board) | Arduino-ESP32 libraries | RealNetworks | RPSL / RCSL 1.0 |
| Arduino-ESP32, ESP-IDF | firmware platform | Espressif Systems | Apache 2.0, LGPL 2.1 parts |
| SDL2 (simulator) | system library | Sam Lantinga and contributors | zlib |

## The sound engine and the rack (sevenist)

`engine/` (the graph-based engine, `framework/engine/` of SevenSynthCore) and `ritual/` (the rack model and its graph
compiler) come from sevenist's [SevenistSynth_RitualMachine](https://github.com/sevenist/SevenistSynth_RitualMachine),
copyright sevenist, included with the author's agreement and distributed here under the same terms as GRV·MINI
([LICENSE](LICENSE)). The parts of that engine written by others keep their own licenses: see its
`THIRD_PARTY_NOTICES.md` (Mutable Instruments, MIT; DX7 algorithm wirings from AMY / MSFA, MIT / Apache 2.0; the
DX7 factory patches are Yamaha's ROM data). The vendored files changed for GRV·MINI are marked "GrvEP-fusion".

## Data and designs from other projects

| What | Where | Origin |
|---|---|---|
| FM-1+VA "Virtual Analog pack" presets, decoded | `src/baud_presets.h` | Baud Girl's published preset pack (baudgirl.com); her rights, not covered by this LICENSE |
| FX ideas from the FM-1 firmwares Sloop and Felucca FX, Overtone's machines, the Digitone II firmwares, the EP-136 | design references only | GPL / AGPL / proprietary: no code copied |

## Excluded: not covered by the LICENSE, to remove before a release

These files sit in the repository but GRV·MINI holds no rights on them. They are not licensed by the LICENSE, and should
not be redistributed:

| What | Where |
|---|---|
| Pokémon sprites (Nintendo / Game Freak / Creatures) | `src/sprites/pokemon_sprites.h`, `tools/gen_pokemon_sprites.py` (kept out of every build: `GRVEP_PKMN`) |
| GIF animations collected from the web | removed from the tree and the git history on 2026-12-17 (they were `tools/gifs/`) |
| The old project and its AMY library, sounds and samples | removed from the tree and the git history on 2026-12-17 (the local tag `grvep-original` keeps the first GrvEP without AMY; AMY: MIT, Brian Whitman and Dan Ellis) |
