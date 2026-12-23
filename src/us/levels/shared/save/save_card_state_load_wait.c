#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005A5B10 (src/levels/shared/L39_005A5B10.c) */
/* localdecomp:start func_L39_005A3EA0 */
typedef struct { u8 pad0[0x15C]; s32 f15C; s32 f160; s32 f164; s32 f168; s32 f16C; } MpCardLoadWaitView;
extern MpCardLoadWaitView mp_memcard_block_us;
extern s32 card_dialog_flags_mp_us;
extern s32 D_L39_00240578;

/* Clears bit 4 of the menu flags and, when the hero record shows state 2 with a negative counter,
 * sets the menu state to 0x16 (with flag 0x40) or 2 depending on a field. */
void save_card_state_load_wait(void) {
    card_dialog_flags_mp_us &= ~4;
    if (mp_memcard_block_us.f15C == 2 && mp_memcard_block_us.f164 < 0) {
        if (mp_memcard_block_us.f16C != 0) {
            card_dialog_flags_mp_us |= 0x40;
            D_L39_00240578 = 0x16;
        } else {
            D_L39_00240578 = 2;
        }
    }
}
/* localdecomp:end func_L39_005A3EA0 */
