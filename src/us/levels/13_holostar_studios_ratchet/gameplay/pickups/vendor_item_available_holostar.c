#include "common.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L13_003FB2E8 (src/levels/13_holostar_studios_ratchet/L13_003FB2E8.c) */
/* localdecomp:start func_L13_003F8928 */
typedef struct { int key; int off; } VendorItemLevel;
extern VendorItemLevel vendor_item_levels_holostar_us[];
__asm__(".extern D_L13_002CFEC0, 16");
extern unsigned char level_visited_us[8];
__asm__(".extern D_001D5570, 16");
extern unsigned char tyhrranosis_boss_defeated_flag_us[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* Returns 1 when challenge_mode_active(a0, a1) is nonzero, when a0 is 0x67 and a flag byte is set,
 * or when a0 is found in a key table whose offset matches a1 or whose flag array entry is set;
 * otherwise 0. */
int vendor_offers_item_holostar_us(int a0, int a1) {
    int i;
    if (challenge_mode_active(a0, a1) != 0) return 1;
    if (a0 == 0x67) return tyhrranosis_boss_defeated_flag_us[0] != 0;
    for (i = 0; vendor_item_levels_holostar_us[i].key != 0; i++) {
        if (a0 == vendor_item_levels_holostar_us[i].key) {
            if (vendor_item_levels_holostar_us[i].off == a1 || level_visited_us[vendor_item_levels_holostar_us[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L13_003F8928 */
