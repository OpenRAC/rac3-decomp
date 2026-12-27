#include "common.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L30_003EB030 */
extern VendorItemLevel vendor_item_levels_vidcomic_unnamed_us[];
__asm__(".extern D_L30_002CFD80, 16");
extern unsigned char level_visited_us[8];
__asm__(".extern D_001D5570, 16");
extern unsigned char tyhrranosis_boss_defeated_flag_us[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* Returns 1 when challenge_mode_active says so, or when a lookup in `vendor_item_levels_vidcomic_unnamed_us` for the key a0
 * finds a row whose offset is a1 or whose entry in `level_visited_us` is set; key 0x67 reads `tyhrranosis_boss_defeated_flag_us`
 * instead. Else 0. */
int vendor_offers_item_vidcomic_unnamed_us(int a0, int a1) {
    int i;
    if (challenge_mode_active(a0, a1) != 0) return 1;
    if (a0 == 0x67) return tyhrranosis_boss_defeated_flag_us[0] != 0;
    for (i = 0; vendor_item_levels_vidcomic_unnamed_us[i].key != 0; i++) {
        if (a0 == vendor_item_levels_vidcomic_unnamed_us[i].key) {
            if (vendor_item_levels_vidcomic_unnamed_us[i].off == a1 || level_visited_us[vendor_item_levels_vidcomic_unnamed_us[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L30_003EB030 */
