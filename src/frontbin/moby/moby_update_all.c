#include "common.h"
#include "names/frontbin.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void moby_update_all();
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/remnants", func_003CD048);

/* US draft of `moby_update_all` (rac3-uya-decomp func_003C7AE8, commit 13cf5c5), names moved to PAL addresses
   where known. The US call to func_003C1A90 is the PAL function `moby_anim_advance` (src/frontbin/3C6FB0.c). */


/* localdecomp:start func_003CD058 */
typedef struct UpdateListMoby { u8 p0[0x20]; s8 state; u8 p21[0x7]; struct UpdateListMoby *next; u8 p2C[0x8]; u16 mode_bits; u8 p36[0x2E]; void (*update)(struct UpdateListMoby *); } UpdateListMoby;
extern UpdateListMoby *moby_update_list_build();
extern void moby_anim_advance();
extern void moby_update_bounds();
extern u8 D_001DA4AC[];
extern UpdateListMoby *moby_update_list_head;
/* Runs every moby in the list once per frame: advances its animation, calls its update function
   and updates its bounds, each skipped by a flag at +0x34. Mobys with a negative state are
   skipped entirely. */
void moby_update_all(void) {
    UpdateListMoby *moby;
    moby = moby_update_list_head = moby_update_list_build(D_001DA4AC);
    while (moby != 0) {
        if (moby->state >= 0) {
            if ((moby->mode_bits & 0x40) == 0) {
                moby_anim_advance(moby);
            }
            if (moby->update != 0 && (moby->mode_bits & 2) == 0) {
                moby->update(moby);
            }
            if ((moby->mode_bits & 4) == 0) {
                moby_update_bounds(moby);
            }
        }
        moby = moby->next;
    }
}
/* localdecomp:end func_003CD058 */

LINKER_REMNANT("asm/remnants", func_003CD100);
