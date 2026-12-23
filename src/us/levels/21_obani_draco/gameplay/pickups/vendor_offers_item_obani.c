#include "common.h"
#include "names/us/levels/level_21.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L21_003F27E8 (src/levels/21_obani_draco/L21_003F27E8.c) */
/* localdecomp:start func_L21_003F0228 */
typedef struct { int key; int off; } VendorItemLevel;
extern VendorItemLevel vendor_item_levels_obani_us[];
__asm__(".extern D_L21_002DA100, 16");
extern unsigned char level_visited_us[8];
__asm__(".extern D_001D5570, 16");
extern unsigned char tyhrranosis_boss_defeated_flag_us[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* Returns 1 when challenge_mode_active is set, or for key 0x67 when `tyhrranosis_boss_defeated_flag_us` is non-zero, or when
 * the key's table entry in `vendor_item_levels_obani_us` matches a1 or its flag in `level_visited_us` is set; else 0. */
int vendor_offers_item_obani_us(int a0, int a1) {
    int i;
    if (challenge_mode_active(a0, a1) != 0) return 1;
    if (a0 == 0x67) return tyhrranosis_boss_defeated_flag_us[0] != 0;
    for (i = 0; vendor_item_levels_obani_us[i].key != 0; i++) {
        if (a0 == vendor_item_levels_obani_us[i].key) {
            if (vendor_item_levels_obani_us[i].off == a1 || level_visited_us[vendor_item_levels_obani_us[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L21_003F0228 */
