#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_35.h"
#include "names/levels/level_35.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L35_003F2E38 */
typedef struct { int key; int off; } VendorItemLevelVidcomic5;

extern VendorItemLevelVidcomic5 vendor_item_levels[];
__asm__(".extern D_L35_002D1B00, 16");
extern unsigned char level_visited[8];
extern unsigned char tyhrranosis_boss_defeated_flag[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* Returns whether the vendor offers an item on the given level: always in challenge mode, for
   item 0x67 when `tyhrranosis_boss_defeated_flag` is set, and for listed items on their level or once that level's
   byte at `level_visited` is set. */
int vendor_offers_item_vidcomic5(int item, int level) {
    int i;
    int challenge;

    challenge = challenge_mode_active(item, level);
    if (challenge != 0) return 1;
    if (item == 0x67) return tyhrranosis_boss_defeated_flag[0] != 0;
    for (i = 0; vendor_item_levels[i].key != 0; i++) {
        if (item == vendor_item_levels[i].key) {
            if (vendor_item_levels[i].off == level || level_visited[vendor_item_levels[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L35_003F2E38 */
