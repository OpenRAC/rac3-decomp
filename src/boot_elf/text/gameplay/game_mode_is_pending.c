#include "common.h"
#include "names/boot_elf.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 screen_is_pending(s32);
/* --- end of declarations from other files --- */

/* declarations of 3A0EC0.c's earlier functions (tools/port_from_us.py) */

/* localdecomp:start func_003A12A8 */
extern s32 game_mode_pending[];

/* Returns whether the pending game mode change is to the given mode. */
s32 screen_is_pending(s32 mode) {
    return game_mode_pending[0] == mode;
}
/* localdecomp:end func_003A12A8 */
