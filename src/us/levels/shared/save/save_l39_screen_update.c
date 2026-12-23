#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005A5010 (src/levels/shared/L39_005A5000.c) */
/* localdecomp:start func_L39_005A33A0 */
__asm__(".extern D_L39_0024BF78, 16");
__asm__(".extern D_L39_0024BF74, 16");
__asm__(".extern D_L39_0024057C, 16");
__asm__(".extern D_L39_00240578, 16");
typedef struct {
    char pad00[8];
    int f08;
    char pad0c[4];
    int f10;
    char pad14[0x10];
    int f24;
    char pad28[0x144];
    int f16c;
} SaveScreenCardState;
extern SaveScreenCardState mp_memcard_block_us;
extern char save_card_trouble_mp_us;
extern int save_state_frame_count_mp_us;
extern int card_dialog_flags_mp_us;
extern int D_L39_00240578;
extern int D_001D4CE8_sda_005A33A0 __attribute__((section(".sdata")));
extern void (*save_state_handlers_mp_us[])(void);

/* Runs the current game-mode handler from the function table `save_state_handlers_mp_us`, first switching mode
 * to 24 or 22 when flag 0x80 or 0x100 is set, and resets a frame counter when the mode changes. */
void save_l39_screen_update(void) {
    int old;
    if (mp_memcard_block_us.f16c != 0 || (mp_memcard_block_us.f08 == 2 && mp_memcard_block_us.f10 != 0) || mp_memcard_block_us.f24 > 0)
        save_card_trouble_mp_us = 1;
    old = D_001D4CE8_sda_005A33A0;
    if (card_dialog_flags_mp_us & 0x80) {
        D_L39_00240578 = 24;
        card_dialog_flags_mp_us = (card_dialog_flags_mp_us & ~0x80) | 0x40;
    }
    if (card_dialog_flags_mp_us & 0x100) {
        D_L39_00240578 = 22;
        card_dialog_flags_mp_us = (card_dialog_flags_mp_us & ~0x100) | 0x40;
    }
    save_state_handlers_mp_us[D_L39_00240578]();
    save_state_frame_count_mp_us++;
    if (D_L39_00240578 != old)
        save_state_frame_count_mp_us = 0;
}
/* localdecomp:end func_L39_005A33A0 */
