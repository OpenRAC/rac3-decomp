#include "common.h"
#include "names/us/levels/level_16.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L16_004298B8 (src/levels/16_kerwan/L16_004298B8.c) */
/* localdecomp:start func_L16_00426FF8 */
typedef struct { int key; int off; } VendorItemLevelKerwan;
extern VendorItemLevelKerwan vendor_item_levels_kerwan_us[];
__asm__(".extern D_L16_002DCF80, 16");
extern unsigned char level_visited_us[8];
__asm__(".extern D_001D5570, 16");
extern unsigned char tyhrranosis_boss_defeated_flag_us[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* Returns 1 when challenge_mode_active is true, or when key a0 is found in a lookup table and a1
 * equals its offset or that offset's slot is set (a0 == 0x67 checks a separate flag); otherwise 0. */
int vendor_item_available_kerwan_us(int a0, int a1) {
    int i;
    if (challenge_mode_active(a0, a1) != 0) return 1;
    if (a0 == 0x67) return tyhrranosis_boss_defeated_flag_us[0] != 0;
    for (i = 0; vendor_item_levels_kerwan_us[i].key != 0; i++) {
        if (a0 == vendor_item_levels_kerwan_us[i].key) {
            if (vendor_item_levels_kerwan_us[i].off == a1 || level_visited_us[vendor_item_levels_kerwan_us[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L16_00426FF8 */
