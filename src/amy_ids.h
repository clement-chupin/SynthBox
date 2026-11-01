#pragma once
// Wave / filter identifiers inherited from AMY (same numeric values as its amy.h), still used as
// plain data across main.cpp (POKEMON timbres, MOD2/FELU algorithms, the 303's wave, ...) and
// translated to the fusion engine's own ids by audio_engine.cpp (e.g. t303WaveFromAmy()). Kept
// here so AMY itself could be removed (structure/MIGRATION_PLAN.md, phase D) without rewriting
// every table that names a wave this way.
#define SINE      0
#define PULSE     1
#define SAW_DOWN  2
#define SAW_UP    3
#define TRIANGLE  4
#define NOISE     5
#define KS        6
#define PCM       7

#define FILTER_NONE  0
#define FILTER_LPF   1
#define FILTER_BPF   2
#define FILTER_HPF   3
#define FILTER_LPF24 4
