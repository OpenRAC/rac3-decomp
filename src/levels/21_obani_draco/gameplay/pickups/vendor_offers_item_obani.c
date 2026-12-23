#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_21.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"
#include "names/variants/levels/21_obani_draco/gameplay/pickups/vendor_offers_item_obani.h"

typedef struct { int key; int off; } VendorItemLevel;

/* localdecomp:start func_L21_003F27E8 */
/* PAL port of the NTSC-U match src/us/levels/func_L21_003F0228.c */

extern VendorItemLevel vendor_item_levels[];
__asm__(".extern D_L21_002DA0C0, 16");
extern unsigned char level_visited[8];
__asm__(".extern D_1D5570, 16");
extern unsigned char tyhrranosis_boss_defeated_flag[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* Returns 1 when `challenge_mode_active` does, for key 0x67 when `tyhrranosis_boss_defeated_flag` is set, or when the key's
   entry in the table `vendor_item_levels` names a1 or has its flag in `level_visited` set; otherwise 0. */
int vendor_offers_item_obani(int key, int slot) {
    int i;
    if (challenge_mode_active(key, slot) != 0) return 1;
    if (key == 0x67) return tyhrranosis_boss_defeated_flag[0] != 0;
    for (i = 0; vendor_item_levels[i].key != 0; i++) {
        if (key == vendor_item_levels[i].key) {
            if (vendor_item_levels[i].off == slot || level_visited[vendor_item_levels[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L21_003F27E8 */
