/* FM1 / FM2 at ECO's rate (2026-12-07, the owner: one firmware, the rate chosen in PARAM > QUALITE AUDIO; 32 kHz, 16 kHz since
 * 2026-12-20): the Felucca engines take their rate at compile time (FS, felucca/src/fe_tables_16k.h from
 * tools/gen_engine_tables.py --fs 16000, GrvEP-fusion: upstream stops at 32000), so the host is built a second time, its functions
 * named feeco_*; audio_engine.cpp calls the one of the rate. */
#define FE_RATE_ECO 1
#include "felucca_host_eco.h"
#include "felucca_host.c"
