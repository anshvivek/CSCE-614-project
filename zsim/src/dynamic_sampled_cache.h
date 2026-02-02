// dynamic_sampled_cache.h
#pragma once
#include <vector>
#include <cstdint>
#include <algorithm>
#include <cassert>

// Lightweight Dynamic Sampled Cache helper (DSC)

class DynamicSampledCache {
public:
    DynamicSampledCache(uint32_t num_sets = 0,
                        uint32_t num_sampled = 32,
                        int counter_bits = 6,
                        uint64_t epoch_access_count = 100000)
      : num_sets_(num_sets),
        num_sampled_(num_sampled),
        counter_max_((1u << counter_bits) - 1),
        epoch_access_count_(epoch_access_count),
        access_accum_(0),
        counters_(num_sets, 0),
        sampled_(num_sets, 0)
    {
        assert(num_sets_ == 0 || (num_sampled_ > 0 && num_sampled_ <= num_sets_));
    }

    // Call for every cache access. If is_miss==true, increment the per-set counter.
    inline void on_access(uint32_t set_index, bool is_miss) {
        if (set_index >= num_sets_) return;
        access_accum_++;
        if (is_miss) {
            if (counters_[set_index] < counter_max_) counters_[set_index]++;
        }
    }

    // Returns true if an epoch was triggered
    inline bool maybe_epoch() {
        if (epoch_access_count_ == 0) return false;
        if (access_accum_ >= epoch_access_count_) {
            do_epoch();
            access_accum_ = 0;
            return true;
        }
        return false;
    }

    inline void force_epoch() {
        do_epoch();
        access_accum_ = 0;
    }

    inline bool is_sampled(uint32_t set_index) const {
        if (set_index >= num_sets_) return false;
        return sampled_[set_index] != 0;
    }

    // Accessors for logging
    const std::vector<uint8_t>& get_counters() const { return counters_; }
    const std::vector<uint8_t>& get_sampled_mask() const { return sampled_; }

    uint32_t num_sets() const { return num_sets_; }
    uint32_t num_sampled() const { return num_sampled_; }

private:
    void do_epoch() {
        if (num_sets_ == 0) return;
        // Decay (right shift)
        for (uint32_t i = 0; i < num_sets_; ++i) counters_[i] >>= 1;

        // Build index vector
        std::vector<uint32_t> idx(num_sets_);
        for (uint32_t i = 0; i < num_sets_; ++i) idx[i] = i;

        auto cmp = [&](uint32_t a, uint32_t b) {
            // descending by counter, break ties with index for determinism
            if (counters_[a] != counters_[b]) return counters_[a] > counters_[b];
            return a < b;
        };

        if (num_sampled_ < num_sets_) {
            std::nth_element(idx.begin(), idx.begin() + num_sampled_, idx.end(), cmp);
        }
        std::fill(sampled_.begin(), sampled_.end(), 0);

        uint32_t limit = std::min(num_sampled_, num_sets_);
        for (uint32_t i = 0; i < limit; ++i) {
            sampled_[idx[i]] = 1;
        }
    }

    uint32_t num_sets_;
    uint32_t num_sampled_;
    uint8_t counter_max_;
    uint64_t epoch_access_count_;
    uint64_t access_accum_;

    std::vector<uint8_t> counters_; // 6-bit counters by default
    std::vector<uint8_t> sampled_;  // mask
};
