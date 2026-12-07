// GrvEP-fusion: the engine's rate, set at run time (engine/dsp/config.h).
#include "engine/dsp/config.h"
#include "engine/mi/braids/resources.h"

namespace plaits { void set_sample_rate(float sr); }

namespace sc {
int kSampleRate = ENGINE_SR;
int kControlRate = ENGINE_SR / ENGINE_BLOCK;
void set_sample_rate(int sr) {
    kSampleRate = sr;
    kControlRate = sr / ENGINE_BLOCK;
    braids::braids_set_rate(sr);
    plaits::set_sample_rate(static_cast<float>(sr));
}
}  // namespace sc
