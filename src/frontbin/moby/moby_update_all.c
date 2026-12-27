#include "common.h"
#include "names/frontbin.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/remnants", func_003CD048);


/* localdecomp:start func_003CD058 */
typedef struct UpdateListMoby {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s8 state;
    /* 0x21 */ u8 unk_21[0x7];
    /* 0x28 */ struct UpdateListMoby *next;
    /* 0x2C */ u8 unk_2C[0x8];
    /* 0x34 */ u16 mode_bits;
    /* 0x36 */ u8 unk_36[0x2E];
    /* 0x64 */ void (*update)(struct UpdateListMoby *);
} UpdateListMoby;
extern UpdateListMoby *moby_update_list_build();
extern void moby_anim_advance();
extern void moby_update_bounds();
extern u8 D_001DA4AC[];
extern UpdateListMoby *moby_update_list_head;
/*
 * Runs every moby in the list once per frame: advances its animation, calls its update function
 * and updates its bounds, each skipped by a flag. Mobys with a negative state are skipped
 * entirely.
 */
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
