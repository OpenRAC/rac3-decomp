#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/level_17.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_003ED6D0 */
typedef struct { int key; int off; } VendorItemLevel;
extern int challenge_mode_active(int, int);
extern VendorItemLevel vendor_item_levels[];
extern unsigned char tyhrranosis_boss_defeated_flag[];
extern unsigned char level_visited[] __attribute__((section(".sdata")));

/* from `unlock_entry_available_crash_site` */
int vendor_offers_item_vidcomic_unnamed(int a, int b) {
    int i;

    if (challenge_mode_active(a, b) != 0) return 1;
    if (a == 0x67) return tyhrranosis_boss_defeated_flag[0] != 0;
    for (i = 0; vendor_item_levels[i].key != 0; i++) {
        if (a == vendor_item_levels[i].key) {
            if (vendor_item_levels[i].off == b || level_visited[vendor_item_levels[i].off] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L30_003ED6D0 */
