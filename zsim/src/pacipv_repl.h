#ifndef PACIPV_REPL_H_
#define PACIPV_REPL_H_

#include "repl_policies.h"

// PACIPV replacement policy for zsim.
// Paper: "Light-weight Cache Replacement for Instruction Heavy Workloads"
class PACIPVReplPolicy : public ReplPolicy {
protected:
    static const uint32_t NUM_RRPV  = 4;
    static const uint32_t MAX_RRPV  = NUM_RRPV - 1;  // 3
    static const uint32_t IPV_LEN   = NUM_RRPV + 1;  // 5

    uint8_t*  rrpv_array;
    uint32_t  numLines;

    uint8_t demand_ipv[IPV_LEN];
    uint8_t prefetch_ipv[IPV_LEN];

    bool next_is_prefetch;

    inline bool isPrefetchReq(const MemReq* req) const {
        return req && req->is(MemReq::PREFETCH);
    }

    inline uint8_t clampRRPV(uint8_t r) const {
        return (r > MAX_RRPV) ? MAX_RRPV : r;
    }

public:
    explicit PACIPVReplPolicy(uint32_t _numLines)
        : numLines(_numLines), next_is_prefetch(false)
    {
        rrpv_array = gm_calloc<uint8_t>(numLines);

        // Default demand IPV: [0, 1, 1, 0, 3]
        demand_ipv[0] = 0;
        demand_ipv[1] = 1;
        demand_ipv[2] = 1;
        demand_ipv[3] = 0;
        demand_ipv[4] = 3;

        // Default prefetch IPV: [0, 1, 0, 0, 3]
        prefetch_ipv[0] = 0;
        prefetch_ipv[1] = 1;
        prefetch_ipv[2] = 0;
        prefetch_ipv[3] = 0;
        prefetch_ipv[4] = 3;

        for (uint32_t i = 0; i < numLines; i++) {
            rrpv_array[i] = MAX_RRPV;
        }
    }

    PACIPVReplPolicy(uint32_t _numLines,
                     const uint8_t demand_ipv_in[IPV_LEN],
                     const uint8_t prefetch_ipv_in[IPV_LEN])
        : numLines(_numLines), next_is_prefetch(false)
    {
        rrpv_array = gm_calloc<uint8_t>(numLines);

        for (uint32_t i = 0; i < IPV_LEN; i++) {
            demand_ipv[i]   = demand_ipv_in[i];
            prefetch_ipv[i] = prefetch_ipv_in[i];
        }

        for (uint32_t i = 0; i < numLines; i++) {
            rrpv_array[i] = MAX_RRPV;
        }
    }

    ~PACIPVReplPolicy() {
        gm_free(rrpv_array);
    }

    void update(uint32_t id, const MemReq* req) override {
        assert(id < numLines);

        uint8_t cur = rrpv_array[id];
        // Clamp just in case, but should already be valid
        if (cur > MAX_RRPV) cur = MAX_RRPV;

        // Select IPV based on access type
        const uint8_t* ipv = isPrefetchReq(req) ? prefetch_ipv : demand_ipv;

        // Promotion: new RRPV = IPV[cur]
        uint8_t new_rrpv = ipv[cur];
        if (new_rrpv > MAX_RRPV) new_rrpv = MAX_RRPV;
        
        rrpv_array[id] = new_rrpv;
    }

    void replaced(uint32_t id) override {
        assert(id < numLines);

        // Use the IPV for the NEW line being inserted
        const uint8_t* ipv = next_is_prefetch ? prefetch_ipv : demand_ipv;
        
        // Insertion RRPV is the last element
        uint8_t ins_rrpv = ipv[IPV_LEN - 1];
        if (ins_rrpv > MAX_RRPV) ins_rrpv = MAX_RRPV;
        
        rrpv_array[id] = ins_rrpv;
    }

    // SRRIP-style victim selection
    template <typename C>
    inline uint32_t rank(const MemReq* req, C cands) {
        // Store whether this is a prefetch for use in replaced()
        next_is_prefetch = isPrefetchReq(req);

        while (true) {
            // Find first candidate at MAX_RRPV
            for (auto ci = cands.begin(); ci != cands.end(); ci.inc()) {
                uint32_t id = *ci;
                assert(id < numLines);

                if (rrpv_array[id] >= MAX_RRPV) {
                    // DON'T modify RRPV here!
                    // Let replaced() set the new insertion RRPV
                    return id;
                }
            }

            // No candidate at MAX_RRPV, age all by +1
            for (auto ci = cands.begin(); ci != cands.end(); ci.inc()) {
                uint32_t id = *ci;
                if (rrpv_array[id] < MAX_RRPV) {
                    rrpv_array[id]++;
                }
            }
        }
    }

    DECL_RANK_BINDINGS;
};

#endif  // PACIPV_REPL_H_
