#include "common.h"
#include "names/levels/data_03.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001df99c.h"

LINKER_REMNANT("asm/levels", func_L03_00433088);

/* localdecomp:start func_L03_004330B8 */
extern s16 *moby_group_member_lists[];
extern u8 *moby_array;
extern void moby_set_triggered(u8 *, s32);

/* Sets or clears the triggered bit on every moby in a moby group. */
void moby_group_set_triggered(s32 group, s32 on) {
    s16 *list = moby_group_member_lists[group];
    s16 *entry;
    if (list != 0) {
        entry = list;
        do {
            moby_set_triggered(moby_array + ((*entry & 0x7fff) << 8), on);
        } while (*entry++ >= 0);
    }
}
/* localdecomp:end func_L03_004330B8 */
