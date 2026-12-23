#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/moby/moby_update_all.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void moby_update_all();
/* --- end of declarations from other files --- */

/* declarations of 3CD1B0.c's earlier functions (tools/port_from_us.py) */
typedef struct { u8 p[0x24]; } ClassUpdateDataRecord;
typedef struct { s32 k; s32 f4; ClassUpdateDataRecord *f8; } ClassUpdateEntry;
extern ClassUpdateEntry moby_class_update_table[];
extern ClassUpdateDataRecord moby_class_data_records[];
extern s32 moby_class_count;
extern s32 moby_missing_class_count;
extern s32 moby_unloaded_class_update_funcs[];
extern u8 moby_unloaded_class_data_index[];
extern s32 moby_class_update_funcs[];
extern u8 moby_class_data_index[];

LINKER_REMNANT("asm/boot_elf/remnants", func_003CD400);

/* US draft of `moby_update_all` (rac3-uya-decomp func_003CD2A8, commit 13cf5c5), names moved to PAL addresses
   where known. The unmapped US symbol func_003C7250 is the PAL function `moby_anim_advance`. */


/* localdecomp:start func_003CD410 */
typedef struct UpdateListMoby { u8 p0[0x20]; s8 f20; u8 p21[0x7]; struct UpdateListMoby *f28; u8 p2C[0x8]; u16 h34; u8 p36[0x2E]; void (*f64)(struct UpdateListMoby *); } UpdateListMoby;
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
        if (moby->f20 >= 0) {
            if ((moby->h34 & 0x40) == 0) {
                moby_anim_advance(moby);
            }
            if (moby->f64 != 0 && (moby->h34 & 2) == 0) {
                moby->f64(moby);
            }
            if ((moby->h34 & 4) == 0) {
                moby_update_bounds(moby);
            }
        }
        moby = moby->f28;
    }
}
/* localdecomp:end func_003CD410 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003CD4B8);
