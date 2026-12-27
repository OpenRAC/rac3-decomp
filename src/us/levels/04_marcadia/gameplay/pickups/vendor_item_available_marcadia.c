#include "common.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "structs/gameplay_types.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L04_00427EE0 */
extern struct VendorItemLevels vendor_item_levels_marcadia_us[];
__asm__(".extern D_L04_002D1EC0, 16");
extern unsigned char level_visited_us[8];
extern unsigned char tyhrranosis_boss_defeated_flag_us[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* Returns 1 when challenge_mode_active says so, or for key 0x67 when a byte flag is set; otherwise
 * looks the key up in a table and returns 1 if the stored offset equals a1 or the byte at that
 * offset in `level_visited_us` is set, else 0. */
int vendor_item_available_marcadia_us(int a0, int a1) {
    int i;
    if (challenge_mode_active(a0, a1) != 0) return 1;
    if (a0 == 0x67) return tyhrranosis_boss_defeated_flag_us[0] != 0;
    for (i = 0; vendor_item_levels_marcadia_us[i].key != 0; i++) {
        if (a0 == vendor_item_levels_marcadia_us[i].key) {
            if (vendor_item_levels_marcadia_us[i].level == a1 || level_visited_us[vendor_item_levels_marcadia_us[i].level] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L04_00427EE0 */
