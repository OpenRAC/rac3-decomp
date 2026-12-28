#include "common.h"
#include "version.h"
#include "names/us/levels/shared.h"

extern s32 mp_memcard_block_us[];

/* localdecomp:start func_L39_005A34C8 */
/* Sets a global mode value (0x578) from the state in `mp_memcard_block_us` and a flags word (bit 4 gives 0x1E,
 * bit 2 gives 0x1D), and maps flag bit 0x80 to mode 0x18 or 0x100 to mode 0x16, clearing that bit
 * and setting 0x40. */
void save_card_state_ready_us(void) {
    s32 flags;
    s32 initial_mode;
    s32 button_mode;
    s32 updated_flags;
    if (mp_memcard_block_us[2] != 2) {
        initial_mode = 4;
    } else {
        flags = *(s32 *)BY_VERSION(0x0024057C, 0x246AFC, 0x286D7C);
        if (flags & 4) {
            initial_mode = 0x1E;
        } else if (flags & 2) {
            initial_mode = 0x1D;
        } else {
            goto check_buttons;
        }
    }
    *(s32 *)BY_VERSION(0x00240578, 0x246AF8, 0x286D78) = initial_mode;
    flags = *(s32 *)BY_VERSION(0x0024057C, 0x246AFC, 0x286D7C);
check_buttons:
    if (flags & 0x80) {
        updated_flags = flags ^ 0x80;
        button_mode = 0x18;
    } else if (flags & 0x100) {
        updated_flags = flags ^ 0x100;
        button_mode = 0x16;
    } else {
        return;
    }
    *(s32 *)BY_VERSION(0x00240578, 0x246AF8, 0x286D78) = button_mode;
    *(s32 *)BY_VERSION(0x0024057C, 0x246AFC, 0x286D7C) = updated_flags | 0x40;
}
/* localdecomp:end func_L39_005A34C8 */
