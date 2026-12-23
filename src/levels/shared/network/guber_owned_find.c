#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/network/guber_owned_find.h"

/* localdecomp:start func_L39_0061E118 */
typedef struct OwnedGuberKeyNode {
    u32 key;
    struct OwnedGuberKeyNode *next;
} OwnedGuberKeyNode;

extern s32 guber_owned_record_sizes[8] __attribute__((section(".sdata")));
extern s32 guber_owned_pool_bases[8] __attribute__((section(".sdata")));
extern OwnedGuberKeyNode *guber_owned_used_lists[8] __attribute__((section(".sdata")));

/* Returns the owned record of a guber UID, or 0: tries the pool entry at the UID's index, then
   the type's used list. */
OwnedGuberKeyNode *guber_owned_find(u32 uid)
{
    s32 type = (uid >> 24) & 0xF;
    OwnedGuberKeyNode *record = (OwnedGuberKeyNode *)(guber_owned_pool_bases[type] + (uid & 0xFFF) * guber_owned_record_sizes[type]);
    if (record->key == uid) return record;
    for (record = guber_owned_used_lists[type]; record != 0; record = record->next) {
        if (record->key == uid) return record;
    }
    return 0;
}
/* localdecomp:end func_L39_0061E118 */

LINKER_REMNANT("asm/levels", func_L39_0061E1A0);
