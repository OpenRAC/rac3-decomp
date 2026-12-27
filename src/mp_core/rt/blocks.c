#include "common.h"
#include "structs/mp_rt_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    /* 0x000 */ u8 pad[0x184];
    /* 0x184 */ DmeBlock64 first;
    /* 0x1C4 */ DmeBlock64 second;
} DmeBlockPairStore;
extern DmeBlockPairStore *dme_key_store;

/* localdecomp:start rt_get_default_blocks */
/* Copy both default 64-byte blocks from the key store into first and second. */
void rt_get_default_blocks(DmeBlock64 *first, DmeBlock64 *second) {
    *first = dme_key_store->first;
    *second = dme_key_store->second;
}
/* localdecomp:end rt_get_default_blocks */
TEXT_FILL(1);
