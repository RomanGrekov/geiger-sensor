#pragma once

#include <stddef.h>
#include <stdint.h>

// Counts per minute over the last 60 one-second samples. Until 60 samples
// exist, the result is scaled up from the samples collected so far.
class RateWindow {
public:
    void add(uint32_t counts) {
        sum_ = sum_ - samples_[next_] + counts;
        samples_[next_] = counts;
        next_ = (next_ + 1) % SIZE;
        if (filled_ < SIZE) ++filled_;
    }

    // CPM corrected for pulses lost during the dead time after each count.
    float cpm(uint32_t deadTimeUs) const {
        if (filled_ == 0) return 0.0f;
        const float cps = static_cast<float>(sum_) / filled_;
        const float live = 1.0f - cps * deadTimeUs * 1e-6f;
        // Near saturation the correction is meaningless, so limit it to 10x.
        return 60.0f * cps / (live > 0.1f ? live : 0.1f);
    }

private:
    static constexpr size_t SIZE = 60;
    uint32_t samples_[SIZE] = {};
    uint32_t sum_ = 0;
    size_t next_ = 0;
    size_t filled_ = 0;
};
