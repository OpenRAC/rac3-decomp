#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005A55E8 (src/levels/shared/L39_005A5238.c) */
typedef struct MpCardJobCancelView {
    u8 pad_000[0x164];
    s32 f164;
    s32 f168;
} MpCardJobCancelView;
typedef struct MpCardSearchResultView {
    u8 pad_00[8];
    s32 f08;
    s32 f0C;
    u8 pad_10[8];
    s16 f18;
    u8 pad_1A[6];
    s32 f20;
    u8 pad_24[0x138];
    s32 f15C;
    s32 f160;
    s32 f164;
    s32 f168;
    s32 f16C;
} MpCardSearchResultView;
extern MpCardJobCancelView mp_memcard_block_us;
extern MpCardJobCancelView mp_memcard_block_us;
extern s32 D_L39_00240578;
extern s32 card_dialog_flags_mp_us;
extern s32 D_L39_00240578;
extern s32 card_dialog_flags_mp_us;
extern s32 card_dialog_flags_mp_us;
extern s32 D_L39_00240578;
extern s32 D_001D4CEC_sda_005A3978;
extern int D_001D4CEC_sda_005A3978;
extern int D_L39_00240578;
extern s32 D_001D4CEC_sda_005A3978;
extern s32 D_001D4CEC_sda_005A3978;
extern s32 D_L39_00240578;
extern s32 card_dialog_flags_mp_us;

/* localdecomp:start func_L39_005A3978 */
__asm__(".extern D_001D4CEC_sda_005A3978, 4");
__asm__(".extern D_001D7950_sda, 4");
__asm__(".extern D_001D7964_sda, 4");
extern s32 D_001D4CEC_sda_005A3978;
extern s32 D_001D7950_sda;
extern void (*D_001D7964_sda)(void);
extern s32 D_L39_00240578;
extern s32 card_dialog_flags_mp_us;

/* Picks the next memory-card state number (0x18, 4, 0x15 or 0x12) from the card record's mode and
 * phase fields when its state is 2, then runs and clears a pending callback. */
void save_card_state_search_again_wait(void) {
    MpCardSearchResultView *p = (MpCardSearchResultView *)&mp_memcard_block_us;
    void (*cb)(void);
    s16 phase;
    s32 w;
    u16 h;

    if (p->f15C == 2 && p->f164 < 0) {
        if (p->f16C != 0) {
            D_L39_00240578 = 0x18;
            D_001D4CEC_sda_005A3978 = D_001D4CEC_sda_005A3978 | 0x40;
        } else if (p->f08 != 2) {
            D_L39_00240578 = 4;
        } else {
            phase = p->f18;
            if (phase == -2) {
                if (p->f0C + p->f20 < 600) {
                    D_L39_00240578 = 0x15;
                } else {
                    D_L39_00240578 = 0x18;
                    D_001D4CEC_sda_005A3978 = card_dialog_flags_mp_us | 0x40;
                }
            } else if (phase >= -1) {
                if (phase == -1) {
                    w = card_dialog_flags_mp_us;
                    if (w & 0x1000) {
                        h = D_001D7950_sda;
                        D_001D7950_sda = -1;
                        p->f18 = h;
                        card_dialog_flags_mp_us = w & ~0x1000;
                    }
                }
                D_L39_00240578 = 0x12;
            }
        }
        cb = D_001D7964_sda;
        if (cb != 0) {
            cb();
            D_001D7964_sda = 0;
        }
    }
}
/* localdecomp:end func_L39_005A3978 */
