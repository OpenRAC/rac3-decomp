#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0066C748 */
typedef struct {
    u8 pad0[0x18];
    s32 index;
    s32 unk_1C;
    s32 unk_20;
    u8 pad24[0x20];
    s32 unk_44;
} GuberType5Entry;

extern GuberType5Entry guber_pool_type5[];

/* Resets an entry of the 0x48-byte table at `guber_pool_type5`: stores its own index, zeroes two
   words and sets +0x44 to -1. */
void guber_type5_entry_reset(GuberType5Entry *entry) {
    s32 index = entry - guber_pool_type5;
    entry->unk_44 = -1;
    entry->unk_1C = 0;
    entry->unk_20 = 0;
    entry->index = index;
}
/* localdecomp:end func_L39_0066C748 */
