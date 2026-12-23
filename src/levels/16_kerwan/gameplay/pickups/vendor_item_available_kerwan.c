#include "common.h"
#include "names/levels/data_16.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"
#include "names/variants/levels/16_kerwan/gameplay/pickups/vendor_item_available_kerwan.h"

typedef struct { int key; int off; } VendorItemLevelKerwan;

/* localdecomp:start func_L16_004298B8 */
/* PAL port of the NTSC-U match src/us/levels/func_L16_00426FF8.c */

extern VendorItemLevelKerwan vendor_item_levels[];
__asm__(".extern D_L16_002DCFC0, 16");
extern unsigned char level_visited[8];
__asm__(".extern D_1D5570, 16");
extern unsigned char tyhrranosis_boss_defeated_flag[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* Returns whether an id counts as available for an index: true if `challenge_mode_active` says so, if
   id 0x67 has its flag set, or if the id's table entry names that index or has its flag set. */
int vendor_item_available_kerwan(int id, int index) {
    int i;
    if (challenge_mode_active(id, index) != 0) return 1;
    if (id == 0x67) return tyhrranosis_boss_defeated_flag[0] != 0;
    for (i = 0; vendor_item_levels[i].key != 0; i++) {
        if (id == vendor_item_levels[i].key) {
            if (vendor_item_levels[i].off == index || level_visited[vendor_item_levels[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L16_004298B8 */
