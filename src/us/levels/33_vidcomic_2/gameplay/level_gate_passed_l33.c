#include "common.h"
#include "names/us/levels/level_33.h"
#include "names/us/levels/shared.h"
#include "structs/gameplay_types.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L33_003F02A8 */
extern struct VendorItemLevels vendor_item_levels_vidcomic_us[];
__asm__(".extern D_L33_002D1300, 16");
extern unsigned char level_visited_us[8];
__asm__(".extern D_001D5570, 16");
extern unsigned char tyhrranosis_boss_defeated_flag_us[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* Returns 1 when `challenge_mode_active` (challenge_mode_active) says so, or when a lookup of a0 in the
 * level's key/offset table matches a1 or a set flag byte; id 0x67 checks a separate byte instead. */
int vendor_item_available_vidcomic_us(int a0, int a1) {
    int i;
    if (challenge_mode_active(a0, a1) != 0) return 1;
    if (a0 == 0x67) return tyhrranosis_boss_defeated_flag_us[0] != 0;
    for (i = 0; vendor_item_levels_vidcomic_us[i].key != 0; i++) {
        if (a0 == vendor_item_levels_vidcomic_us[i].key) {
            if (vendor_item_levels_vidcomic_us[i].level == a1 || level_visited_us[vendor_item_levels_vidcomic_us[i].level] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L33_003F02A8 */
