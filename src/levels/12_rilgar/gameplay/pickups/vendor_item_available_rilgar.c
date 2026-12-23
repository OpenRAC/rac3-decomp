#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_12.h"
#include "names/levels/level_12.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L12_0041B6B0 */
typedef struct { s32 key; s32 off; } VendorItemLevel;
extern VendorItemLevel vendor_item_levels[];
extern u8 level_visited[8];
extern u8 tyhrranosis_boss_defeated_flag[];
extern s32 challenge_mode_active(s32, s32);

/* Returns whether the vendor offers an item on the given level: always in challenge mode, for
   item 0x67 when `tyhrranosis_boss_defeated_flag` is set, and for listed items on their level or once that level's
   byte at `level_visited` is set. */
s32 vendor_item_available_rilgar(s32 item, s32 level) {
    s32 i;

    if (challenge_mode_active(item, level) != 0) {
        return 1;
    }
    if (item == 0x67) {
        return tyhrranosis_boss_defeated_flag[0] != 0;
    }
    for (i = 0; vendor_item_levels[i].key != 0; i++) {
        if (item == vendor_item_levels[i].key) {
            if (vendor_item_levels[i].off == level || level_visited[vendor_item_levels[i].off] != 0) {
                return 1;
            }
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L12_0041B6B0 */
