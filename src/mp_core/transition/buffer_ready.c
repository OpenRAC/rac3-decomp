#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_transition_buffer_ready */
extern s32 mp_menu_first_buffer[];
extern s32 mp_menu_load_state;
/*
 * Return 1 when the first load buffer is set and the menu loader has reached state 2 or later.
 * Otherwise return 0.
 */
s32 mp_transition_buffer_ready(void) {
    if (mp_menu_first_buffer[0] != 0 && mp_menu_load_state >= 2) return 1;
    return 0;
}
/* localdecomp:end mp_transition_buffer_ready */

LINKER_REMNANT("asm/mp_core/remnants", func_00295C00);
