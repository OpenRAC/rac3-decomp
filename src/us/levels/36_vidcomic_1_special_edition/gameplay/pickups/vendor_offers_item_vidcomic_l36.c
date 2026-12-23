#include "common.h"
#include "names/us/levels/level_36.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L36_003F8850 (src/levels/36_vidcomic_1_special_edition/L36_003F8850.c) */
/* localdecomp:start func_L36_003F6330 */
typedef struct { int key; int off; } VendorItemLevelVidcomic;
extern VendorItemLevelVidcomic vendor_item_levels_vidcomic_us_l36[];
__asm__(".extern D_L36_002D1C80, 16");
extern unsigned char level_visited_us[8];
extern unsigned char tyhrranosis_boss_defeated_flag_us[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* Returns 1 when challenge mode is active, or for key 0x67 when a global byte is set; otherwise
 * looks the key up in a table and returns 1 if its entry matches the argument or its indexed flag
 * is set, else 0. */
int vendor_item_available_vidcomic_us_l36(int a0, int a1) {
    int i;
    if (challenge_mode_active(a0, a1) != 0) return 1;
    if (a0 == 0x67) return tyhrranosis_boss_defeated_flag_us[0] != 0;
    for (i = 0; vendor_item_levels_vidcomic_us_l36[i].key != 0; i++) {
        if (a0 == vendor_item_levels_vidcomic_us_l36[i].key) {
            if (vendor_item_levels_vidcomic_us_l36[i].off == a1 || level_visited_us[vendor_item_levels_vidcomic_us_l36[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L36_003F6330 */
