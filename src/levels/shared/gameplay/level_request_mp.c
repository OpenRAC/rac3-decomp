#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/level_request_mp.h"

/* localdecomp:start func_L39_0059A578 */
typedef struct {
    u8 pad00[0x18];
    s16 saved_level;
    u8 pad1A[0x17C - 0x1A];
    s32 autosave_pending;
} MpMemcardBlock;
extern MpMemcardBlock mp_memcard_block;
extern s32 level_exit_requested;
extern s32 requested_level_mp __attribute__((section(".sdata")));
extern s32 current_level_mp;
__asm__(".extern D_L39_002412DC, 16");
extern s32 mp_previous_level_mp;
__asm__(".extern D_L39_00240400, 16");
extern s32 card_dialog_flags_mp;
__asm__(".extern D_L39_002403FC, 16");
extern void func_L01_003D4C00_0059A578(s32 *);

/* Records a level change request for the given level and saves the current level as the previous
   one. For level -1 it also drops a pending autosave, resets a non-negative saved level to -1
   and clears bit 0x200 of the menu flags. */
void level_request_mp(s32 level) {
    s32 level_copy = level;
    s32 new_level;
    func_L01_003D4C00_0059A578(&level_copy);
    new_level = level_copy;
    level_exit_requested = 1;
    mp_previous_level_mp = current_level_mp;
    requested_level_mp = new_level;
    if (new_level == -1) {
        if (mp_memcard_block.autosave_pending != 0) {
            mp_memcard_block.autosave_pending = 0;
        }
        if (mp_memcard_block.saved_level >= 0) {
            mp_memcard_block.saved_level = new_level;
        }
        card_dialog_flags_mp &= ~0x200;
    }
}
/* localdecomp:end func_L39_0059A578 */
