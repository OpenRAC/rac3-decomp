#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_04.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L04_0042A9A0 */
typedef struct { int key; int index; } VendorItemLevelMarcadia;
extern VendorItemLevelMarcadia vendor_item_levels[];
__asm__(".extern D_L04_002D1E80, 16");
extern unsigned char level_visited[8];
extern unsigned char tyhrranosis_boss_defeated_flag[];
__asm__(".extern D_0014271D, 16");
extern int challenge_mode_active(int a0, int a1);

/* Returns 1 in challenge mode. Otherwise id 0x67 depends on the byte `tyhrranosis_boss_defeated_flag`, and any other
   id is looked up in a table that pairs it with an index: 1 if that index is the one passed in
   or its byte in `level_visited` is set, else 0. Probably tells whether an item is available, with
   the index a level number. */
int vendor_item_available_marcadia(int id, int index) {
    int i;
    if (challenge_mode_active(id, index) != 0) return 1;
    if (id == 0x67) return tyhrranosis_boss_defeated_flag[0] != 0;
    for (i = 0; vendor_item_levels[i].key != 0; i++) {
        if (id == vendor_item_levels[i].key) {
            if (vendor_item_levels[i].index == index || level_visited[vendor_item_levels[i].index] != 0) return 1;
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L04_0042A9A0 */
