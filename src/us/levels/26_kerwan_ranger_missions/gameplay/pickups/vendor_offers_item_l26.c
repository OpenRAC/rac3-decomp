#include "common.h"
#include "names/us/levels/level_26.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L26_00423CE8 (src/levels/26_kerwan_ranger_missions/L26_00423CE8.c) */
/* localdecomp:start func_L26_00421128 */
typedef struct { int key; int off; } VendorItemLevelL26;
extern VendorItemLevelL26 vendor_item_levels_l26_us[];
__asm__(".extern D_L26_002D1480, 16");
extern unsigned char level_visited_us[8];
__asm__(".extern D_001D5570, 16");
extern unsigned char tyhrranosis_boss_defeated_flag_us[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* Returns 1 if challenge_mode_active says so; for key 0x67 returns whether a global byte is
 * nonzero, else looks the key up in a table and returns 1 when its offset equals a1 or the matching
 * flag is set, else 0. */
int vendor_offers_item_l26_us(int a0, int a1) {
    int i;
    if (challenge_mode_active(a0, a1) != 0) return 1;
    if (a0 == 0x67) return tyhrranosis_boss_defeated_flag_us[0] != 0;
    for (i = 0; vendor_item_levels_l26_us[i].key != 0; i++) {
        if (a0 == vendor_item_levels_l26_us[i].key) {
            if (vendor_item_levels_l26_us[i].off == a1 || level_visited_us[vendor_item_levels_l26_us[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L26_00421128 */
