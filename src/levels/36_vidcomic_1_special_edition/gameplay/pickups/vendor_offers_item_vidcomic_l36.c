#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_36.h"
#include "names/levels/level_36.h"
#include "names/levels/shared.h"
#include "structs/gameplay_types.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L36_003F8850 */
extern struct VendorItemLevels vendor_item_levels[];
__asm__(".extern D_L36_002D1CC0, 16");
extern unsigned char level_visited[8];
extern unsigned char tyhrranosis_boss_defeated_flag[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* Returns 1 if `challenge_mode_active` (challenge mode) holds, or if id passes its unlock test: id
   0x67 needs the byte `tyhrranosis_boss_defeated_flag`, an id in the table needs its entry to equal index or that
   entry's flag in `level_visited` to be set. Otherwise returns 0. */
int vendor_offers_item_vidcomic_l36(int id, int index) {
    int i;
    if (challenge_mode_active(id, index) != 0) return 1;
    if (id == 0x67) return tyhrranosis_boss_defeated_flag[0] != 0;
    for (i = 0; vendor_item_levels[i].key != 0; i++) {
        if (id == vendor_item_levels[i].key) {
            if (vendor_item_levels[i].level == index || level_visited[vendor_item_levels[i].level] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L36_003F8850 */
