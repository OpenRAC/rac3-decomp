#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005A5B98 (src/levels/shared/L39_005A5B98.c) */
/* localdecomp:start func_L39_005A3F28 */
typedef struct MpCardSaveWaitView {
    u8 pad0[0x24];
    s32 w24;
    u8 pad28[0x15C - 0x28];
    s32 w15C;
    u8 pad160[4];
    s32 w164;
    u8 pad168[4];
    s32 w16C;
} MpCardSaveWaitView;

extern MpCardSaveWaitView mp_memcard_block_us;
extern s32 card_dialog_flags_mp_us;
extern s32 D_L39_00240578;
__asm__(".extern D_001D7958_sda, 4");
extern void (*D_001D7958_sda)(void);

/* Clears flag 2 of `card_dialog_flags_mp_us`; if the state's word 0x15C is 2 and 0x164 is negative, sets
 * either flag 0x40 and 0x18 or value 1 at D_L39_00240578, then calls and clears a pending callback. */
void save_card_state_save_wait(void) {
    s32 v = card_dialog_flags_mp_us & ~2;

    card_dialog_flags_mp_us = v;
    if (mp_memcard_block_us.w15C == 2) {
        if (mp_memcard_block_us.w164 < 0) {
            if (mp_memcard_block_us.w16C != 0 || mp_memcard_block_us.w24 != 0) {
                card_dialog_flags_mp_us = v | 0x40;
                D_L39_00240578 = 0x18;
            } else {
                D_L39_00240578 = 1;
            }
            if (D_001D7958_sda != 0) {
                D_001D7958_sda();
                D_001D7958_sda = 0;
            }
        }
    }
}
/* localdecomp:end func_L39_005A3F28 */
