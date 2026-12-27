#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_19.h"
#include "structs/hero.h"

/* localdecomp:start func_L19_004438B0 */
extern struct Hero hero;

/* from rac2-decomp's func_L00_00324120, renamed, constants adapted */
s32 hero_standing_on_moby_thran(s32 a0) {
    struct Hero *b = &hero;
    if (b->state_type == 3 || b->state == 0x1B) {
        if ((s32)b->ledge_moby != a0)
            goto Lzero;
        return 1;
    }
    if (b->air_frames != 0)
        goto Lzero;
    if ((s32)b->ground_moby == a0) {
        return 1;
    }
Lzero:
    return 0;
}
/* localdecomp:end func_L19_004438B0 */
