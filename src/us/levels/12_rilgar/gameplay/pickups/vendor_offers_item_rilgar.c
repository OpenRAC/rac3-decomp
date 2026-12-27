#include "common.h"
#include "names/us/levels/level_12.h"
#include "names/us/levels/shared.h"
#include "structs/gameplay_types.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L12_00418E50 */
extern struct VendorItemLevels vendor_item_levels_rilgar_us[];
__asm__(".extern D_L12_002D15C0, 16");
extern unsigned char level_visited_us[8];
extern unsigned char tyhrranosis_boss_defeated_flag_us[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* Returns 1 when challenge_mode_active says so, when a0 is 0x67 and a byte flag is set, or when a0
 * matches an entry of a key table whose offset equals a1 or whose flag byte is set; else 0. */
int vendor_offers_item_rilgar_us(int a0, int a1) {
    int i;
    if (challenge_mode_active(a0, a1) != 0) return 1;
    if (a0 == 0x67) return tyhrranosis_boss_defeated_flag_us[0] != 0;
    for (i = 0; vendor_item_levels_rilgar_us[i].key != 0; i++) {
        if (a0 == vendor_item_levels_rilgar_us[i].key) {
            if (vendor_item_levels_rilgar_us[i].level == a1 || level_visited_us[vendor_item_levels_rilgar_us[i].level] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L12_00418E50 */
