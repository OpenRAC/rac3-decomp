#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/ring_entry_add.h"
#include "structs/globals_ui.h"

/* localdecomp:start func_L40_00449B20 */

extern s32 check_value_id_base;
extern s32 check_value_id_counter;
extern struct CheckCacheTable check_cache_table[];
extern s32 check_range_is_new(void *, s32 *, s32 *, u16 *, u8 *);

/*
 * Adds an entry to the 16-slot ring `check_cache_table`: reads two words, a short and a byte from
 * the source (`check_range_is_new`), stores them and returns the 16-bit id (slot | counter << 6),
 * or 0 when the source gives nothing.
 * @return the entry id, or 0.
 */
s32 ring_entry_add(void *source) {
    u16 segment;
    u8 wrapped;
    s32 start;
    s32 end;
    s32 slot;
    s16 id;

    if (source != 0 && check_range_is_new(source, &start, &end, &segment, &wrapped) != 0) {
        slot = check_value_id_base;
        id = check_value_id_base | (check_value_id_counter << 6);
        check_cache_table[slot].wrapped = wrapped;
        check_cache_table[slot].unk_08 = start;
        check_cache_table[slot].unk_0C = end;
        if (wrapped == 0) {
            check_cache_table[slot].unk_04 = start;
        } else {
            check_cache_table[slot].unk_04 = end;
        }
        check_value_id_counter++;
        check_cache_table[check_value_id_base].segment = segment;
        check_cache_table[check_value_id_base].id = id;
        check_cache_table[check_value_id_base].unk_10 = -1;
        check_value_id_base = (check_value_id_base + 1) & 0xF;
        return id;
    }
    return 0;
}
/* localdecomp:end func_L40_00449B20 */

/* localdecomp:start func_L40_00449C10 */
typedef struct {
    u8 pad0[0xC];
    s32 unk_0C[0xC0];
} ConsistencyCheckConfig;

extern ConsistencyCheckConfig consistency_check_config;
extern s32 consistency_check_code_count;
extern s32 rand_below_mp(s32);

/*
 * Picks a random entry from the 0xC0-word list `consistency_check_config`: counts down a random
 * number below `consistency_check_code_count` over the non-zero words and returns the one it lands
 * on, or 0.
 * @return the entry word, or 0.
 */
s32 ring_entry_pick_random(void) {
    s32 n = rand_below_mp(consistency_check_code_count);
    s32 i;

    for (i = 0; i < 0xC0; i++) {
        if (consistency_check_config.unk_0C[i] != 0) {
            if (--n == 0) {
                return consistency_check_config.unk_0C[i];
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L40_00449C10 */
