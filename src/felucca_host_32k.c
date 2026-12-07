/* FM1 / FM2 at 32 kHz (ECO, 2026-12-07, the owner: one firmware, the rate chosen in PARAM > QUALITE AUDIO): the Felucca
 * engines take their rate at compile time (FS, felucca/src/fe_tables_32k.h from tools/gen_engine_tables.py --fs 32000), so the
 * host is built a second time, its functions named fe32_*; audio_engine.cpp calls the one of the rate (FE_CALL). */
#define FE_RATE_32K 1
#include "felucca_host_32k.h"
#include "felucca_host.c"
