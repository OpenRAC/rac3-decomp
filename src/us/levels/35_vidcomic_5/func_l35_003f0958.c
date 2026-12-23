#include "common.h"
#include "names/us/levels/level_35.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L35_003F2E38 (src/levels/35_vidcomic_5/L35_003F2E38.c) */
/* localdecomp:start func_L35_003F0958 */
typedef struct { int key; int off; } S_L35_003F2E38;

extern S_L35_003F2E38 D_L35_002D1B40[];
__asm__(".extern D_L35_002D1B40, 16");
extern unsigned char level_visited_us[8];
extern unsigned char tyhrranosis_boss_defeated_flag_us[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* Returns 1 if challenge_mode_active says so; for key 0x67 returns whether a global byte is
 * nonzero, else looks the key up in a table and returns 1 when its offset equals a1 or the matching
 * flag is set, else 0. */
int vendor_offers_item_vidcomic5(int a0, int a1) {
    int i;
    int r;

    r = challenge_mode_active(a0, a1);
    if (r != 0) return 1;
    if (a0 == 0x67) return tyhrranosis_boss_defeated_flag_us[0] != 0;
    for (i = 0; D_L35_002D1B40[i].key != 0; i++) {
        if (a0 == D_L35_002D1B40[i].key) {
            if (D_L35_002D1B40[i].off == a1 || level_visited_us[D_L35_002D1B40[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L35_003F0958 */
