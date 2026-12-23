#include "common.h"
#include "names/us/levels/level_34.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L34_003F3E38 (src/levels/34_vidcomic_3/L34_003F3E38.c) */
/* localdecomp:start func_L34_003F18D8 */
typedef struct { int key; int off; } VendorItemLevel;
extern VendorItemLevel vendor_item_levels_vidcomic3_us[];
__asm__(".extern D_L34_002D1A80, 16");
extern unsigned char level_visited_us[8];
__asm__(".extern D_001D5570, 16");
extern unsigned char tyhrranosis_boss_defeated_flag_us[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* Returns 1 when challenge_mode_active says so, when a0 is 0x67 and byte `tyhrranosis_boss_defeated_flag_us` is set, or when
 * a0 matches a key in the `vendor_item_levels_vidcomic3_us` table and the table's byte in `level_visited_us` is set (or equals
 * a1); else 0. */
int vendor_offers_item_vidcomic3_us(int a0, int a1) {
    int i;
    if (challenge_mode_active(a0, a1) != 0) return 1;
    if (a0 == 0x67) return tyhrranosis_boss_defeated_flag_us[0] != 0;
    for (i = 0; vendor_item_levels_vidcomic3_us[i].key != 0; i++) {
        if (a0 == vendor_item_levels_vidcomic3_us[i].key) {
            if (vendor_item_levels_vidcomic3_us[i].off == a1 || level_visited_us[vendor_item_levels_vidcomic3_us[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L34_003F18D8 */
