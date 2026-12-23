#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005A5288 (src/levels/shared/L39_005A5238.c) */
typedef struct MpCardJobCancelView {
    u8 pad_000[0x164];
    s32 f164;
    s32 f168;
} MpCardJobCancelView;
extern MpCardJobCancelView mp_memcard_block_us;
extern MpCardJobCancelView mp_memcard_block_us;

/* localdecomp:start func_L39_005A3618 */
extern s32 D_L39_00240578;
extern s32 card_dialog_flags_mp_us;

/* Clears flag 0x20 in a global; if the state record is in state 2, sets the global at 0x240578 to 7
 * (when its field 5 is 0) or 0xB, clearing field 4 first if set. */
void save_card_state_checked(void) {
    s32 *s = (s32 *)&mp_memcard_block_us;

    card_dialog_flags_mp_us = card_dialog_flags_mp_us & ~0x20;
    if (s[2] == 2) {
        if (s[5] == 0) {
            D_L39_00240578 = 7;
        } else if (s[4] != 0) {
            s[4] = 0;
            D_L39_00240578 = 0xB;
        } else {
            D_L39_00240578 = 0xB;
        }
    }
}
/* localdecomp:end func_L39_005A3618 */
