#include "common.h"
#include "names/boot_elf.h"
#include "structs/globals_moby.h"
#include "structs/moby_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void moby_update_all();
/* --- end of declarations from other files --- */

/* declarations of 3CD1B0.c's earlier functions (tools/port_from_us.py) */

LINKER_REMNANT("asm/boot_elf/remnants", func_003CD400);


/* localdecomp:start func_003CD410 */
typedef struct UpdateListMoby {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ s8 state;
    /* 0x21 */ u8 unk_21[0x7];
    /* 0x28 */ struct UpdateListMoby *moby;
    /* 0x2C */ u8 unk_2C[0x8];
    /* 0x34 */ u16 mode_bits;
    /* 0x36 */ u8 unk_36[0x2E];
    /* 0x64 */ void (*unk_64)(struct UpdateListMoby *);
} UpdateListMoby;
extern UpdateListMoby *moby_update_list_build();
extern void moby_anim_advance();
extern void moby_update_bounds();
extern u8 D_001DA4AC[];
extern UpdateListMoby *moby_update_list_head;
/* Runs one tick over the list of live mobys: steps each one's animation, calls its update
   function and refreshes it with `moby_update_bounds`, each step skippable by a mode flag. */
void moby_update_all(void) {
    UpdateListMoby *moby;
    moby = moby_update_list_head = moby_update_list_build(D_001DA4AC);
    while (moby != 0) {
        if (moby->state >= 0) {
            if ((moby->mode_bits & 0x40) == 0) {
                moby_anim_advance(moby);
            }
            if (moby->unk_64 != 0 && (moby->mode_bits & 2) == 0) {
                moby->unk_64(moby);
            }
            if ((moby->mode_bits & 4) == 0) {
                moby_update_bounds(moby);
            }
        }
        moby = moby->moby;
    }
}
/* localdecomp:end func_003CD410 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003CD4B8);
