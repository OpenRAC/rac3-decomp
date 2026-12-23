#include "common.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L10_003FA668 */
typedef struct { int key; int off; } VendorItemLevel;
extern VendorItemLevel vendor_item_levels_starport_us[];
__asm__(".extern D_L10_002CF7C0, 16");
extern unsigned char level_visited_us[8];
extern unsigned char tyhrranosis_boss_defeated_flag_us[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* Returns 1 when challenge_mode_active is set, or for id 0x67 when a global flag is nonzero,
 * otherwise looks the id up in a table and returns whether its flag byte is set (or the offset
 * matches a1). */
int vendor_offers_item_starport_us(int a0, int a1) {
    int i;
    if (challenge_mode_active(a0, a1) != 0) return 1;
    if (a0 == 0x67) return tyhrranosis_boss_defeated_flag_us[0] != 0;
    for (i = 0; vendor_item_levels_starport_us[i].key != 0; i++) {
        if (a0 == vendor_item_levels_starport_us[i].key) {
            if (vendor_item_levels_starport_us[i].off == a1 || level_visited_us[vendor_item_levels_starport_us[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L10_003FA668 */
