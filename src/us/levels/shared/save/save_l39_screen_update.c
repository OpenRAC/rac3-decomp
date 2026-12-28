#include "common.h"
#include "version.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_save.h"

/* localdecomp:start func_L39_005A33A0 */
__asm__(".extern save_card_settle_frames, 4");
extern s32 save_card_settle_frames;
__asm__(".extern D_L39_0024BF78, 16");
__asm__(".extern D_L39_0024BF74, 16");
__asm__(".extern D_L39_0024057C, 16");
__asm__(".extern D_L39_00240578, 16");
extern struct MpMemcardBlock mp_memcard_block_us;
extern char save_card_trouble_mp_us;
extern int save_state_frame_count_mp_us;
extern int card_dialog_flags_mp_us;
extern int D_L39_00240578;
extern int D_001D4CE8_sda_005A33A0 __attribute__((section(".sdata")));
extern void (*save_state_handlers_mp_us[])(void);

/* Runs the current game-mode handler from the function table `save_state_handlers_mp_us`, first switching mode
 * to 24 or 22 when flag 0x80 or 0x100 is set, and resets a frame counter when the mode changes. */
void save_l39_screen_update_us(void) {
    int old;
#ifdef VERSION_ASIA
    save_card_settle_frames = save_card_settle_frames - 1 >= 0 ? save_card_settle_frames - 1 : 0;
#endif
    if (mp_memcard_block_us.error != 0 || (mp_memcard_block_us.type == 2 && mp_memcard_block_us.result != 0) || mp_memcard_block_us.load_errors > 0)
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
