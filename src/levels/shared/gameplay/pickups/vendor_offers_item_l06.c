#include "common.h"
#include "names/levels/data_06.h"
#include "names/levels/level_06.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/pickups/vendor_offers_item_l06.h"

typedef struct { int key; int off; } VendorItemLevelL06;

/* localdecomp:start func_L06_003FE6D8 */
/* PAL port of the NTSC-U match src/us/levels/func_L06_003FC198.c */

extern VendorItemLevelL06 vendor_item_levels[];
__asm__(".extern D_L06_002CF780, 16");
extern unsigned char level_visited[8];
__asm__(".extern D_1D5570, 16");
extern unsigned char tyhrranosis_boss_defeated_flag[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* Returns 1 if `challenge_mode_active`(id, a1) holds. Otherwise id 0x67 returns whether `tyhrranosis_boss_defeated_flag` is
   set, and an id listed in the key table returns 1 when its entry's value equals a1 or the byte
   of `level_visited` at that value is set; anything else returns 0. */
int vendor_offers_item_l06(int id, int a1) {
    int i;
    if (challenge_mode_active(id, a1) != 0) return 1;
    if (id == 0x67) return tyhrranosis_boss_defeated_flag[0] != 0;
    for (i = 0; vendor_item_levels[i].key != 0; i++) {
        if (id == vendor_item_levels[i].key) {
            if (vendor_item_levels[i].off == a1 || level_visited[vendor_item_levels[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L06_003FE6D8 */
