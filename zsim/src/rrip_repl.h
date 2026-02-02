#ifndef RRIP_REPL_H_
#define RRIP_REPL_H_

#include "repl_policies.h"

#define CACHE_HIT               0
#define SEARCHING_FOR_VICTIM    1
#define CLEAR_CACHE_ENTRY       0                    

class SRRIPReplPolicy : public ReplPolicy {
     protected:
        // add class member variables here
        uint32_t* rrpv_array;
        uint32_t numLines;           
        uint32_t MAX_VALUE;          
        // bool isNewEntry;

    public:
    // add member methods here, refer to repl_policies.h
    // Constructor
		explicit SRRIPReplPolicy(uint32_t _numLines, uint32_t _MAX_VALUE) : numLines(_numLines), MAX_VALUE(_MAX_VALUE) {
            rrpv_array = gm_calloc<uint32_t>(numLines);
			for(uint32_t i = 0; i < numLines; i++){
		        rrpv_array[i] = MAX_VALUE;
			}
        }
		
        ~SRRIPReplPolicy() {
            gm_free(rrpv_array);
        }

        // input: instructionID = the index in the array of the hit/miss we want to update
		void update(uint32_t id, const MemReq* req){
            // Reset is_new_entry to be false
            if(rrpv_array[id] == MAX_VALUE) {
                rrpv_array[id] = MAX_VALUE - 1 ;
            }
            else { // update() called after a HIT!!!
                rrpv_array[id] = CACHE_HIT;
            }

            // rrpv_array[id] = CACHE_HIT;
		}


        void replaced(uint32_t id){           
            
            // isNewEntry = true; // used to set value in update()
            rrpv_array[id] = MAX_VALUE;
      
        }
        
        template <typename C> inline uint32_t rank(const MemReq* req, C cands) {
            uint32_t id;
            // Will remain in here until it finds the earliest entry with MAX_VALUE
            // If no entry has MAX_VALUE it will increment the all values in the array
            // until eventually there is a match
            while (SEARCHING_FOR_VICTIM){
                for (auto ci = cands.begin(); ci != cands.end(); ci.inc()) {
                    id = *ci;
                    if (rrpv_array[id] == MAX_VALUE){ // 3
                        // assert(rrpv_array[id] >= 0);
                        // assert(rrpv_array[id] <= MAX_VALUE);
                        rrpv_array[id] = MAX_VALUE - 1;
                        return id; // FOUND VICTIM, return its ID
                    }
                }
            // No match found! Increment each RRPV value in cache and search again
                for (auto ci = cands.begin(); ci != cands.end(); ci.inc()) {
                    id = *ci;
                    if (rrpv_array[id] < MAX_VALUE) {
                        rrpv_array[id]++;
                    }
                }                          
            }
        }
    
    DECL_RANK_BINDINGS; 
};
#endif // RRIP_REPL_H_