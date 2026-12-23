#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_18.h"
#include "names/levels/level_18.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L18_0042D0F0 */
typedef struct { s32 id; s32 flag_index; } VendorItemLevel;
extern VendorItemLevel vendor_item_levels[];
extern u8 level_visited[] __attribute__((section(".sdata")));
extern u8 tyhrranosis_boss_defeated_flag[];
extern s32 challenge_mode_active(s32, s32);

/* Returns 1 if entry id is available: always in challenge mode; id 0x67 depends on the saved
   byte `tyhrranosis_boss_defeated_flag`; an id listed in the table needs its flag index to equal flag_index or its
   flag byte to be set; other ids are not available. Probably an unlock test. */
s32 vendor_offers_item_aridia(s32 id, s32 flag_index) {
    s32 i;
    if (challenge_mode_active(id, flag_index) != 0) return 1;
    if (id == 0x67) return tyhrranosis_boss_defeated_flag[0] != 0;
    for (i = 0; vendor_item_levels[i].id != 0; i++) {
        if (id == vendor_item_levels[i].id) {
            if (vendor_item_levels[i].flag_index == flag_index || level_visited[vendor_item_levels[i].flag_index] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L18_0042D0F0 */
