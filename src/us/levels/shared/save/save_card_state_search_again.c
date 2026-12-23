#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005A5590 (src/levels/shared/L39_005A5238.c) */
typedef struct MpCardJobCancelView {
    u8 pad_000[0x164];
    s32 f164;
    s32 f168;
} MpCardJobCancelView;
typedef struct MpCardSearchQueueView {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x148];
    s32 f15C;
    s32 f160;
    s32 f164;
    s32 f168;
} MpCardSearchQueueView;
extern MpCardJobCancelView mp_memcard_block_us;
extern MpCardJobCancelView mp_memcard_block_us;
extern s32 D_L39_00240578;
extern s32 card_dialog_flags_mp_us;
extern s32 D_L39_00240578;
extern s32 card_dialog_flags_mp_us;
extern s32 card_dialog_flags_mp_us;
extern s32 D_L39_00240578;
extern s32 D_001D4CEC_sda_005A3920;
extern int D_001D4CEC_sda_005A3920;
extern int D_L39_00240578;
extern s32 D_001D4CEC_sda_005A3920;

/* localdecomp:start func_L39_005A3920 */
extern s32 D_001D4CEC_sda_005A3920;
extern s32 D_L39_00240578;
extern s32 card_dialog_flags_mp_us;

/* When the struct's mode at +0x15C is 2 and +0x164 is negative, resets fields (+0x10, +0x164,
 * +0x168), sets a global to 0x20 and clears bit 0x800 in another global. */
void save_card_state_search_again(void)
{
    MpCardSearchQueueView *p = (MpCardSearchQueueView *)&mp_memcard_block_us;

    if (p->f15C == 2 && p->f164 < 0) {
        p->f10 = 0;
        p->f164 = 7;
        p->f168 = 0;
        D_L39_00240578 = 0x20;
        card_dialog_flags_mp_us = D_001D4CEC_sda_005A3920 & ~0x800;
    }
}
/* localdecomp:end func_L39_005A3920 */
