#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_26.h"
#include "names/levels/level_26.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L26_00423CE8 */
typedef struct { int key; int off; } VendorItemLevelL26;
extern VendorItemLevelL26 vendor_item_levels[];
__asm__(".extern D_L26_002D1440, 16");
extern unsigned char level_visited[8];
__asm__(".extern D_001D5570, 16");
extern unsigned char tyhrranosis_boss_defeated_flag[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* Returns 1 if challenge mode is active, or if id passes its unlock test: id 0x67 needs the flag
   at 0x14271D, ids listed in the table need their entry to equal index or its flag to be set.
   Otherwise returns 0. */
int vendor_offers_item_l26(int id, int index) {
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
/* localdecomp:end func_L26_00423CE8 */
