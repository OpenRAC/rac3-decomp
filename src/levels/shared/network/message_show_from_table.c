#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L01_0044FC48 */

extern struct MessageTextIds message_text_ids;
extern void message_show(s32, s32, s32);
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);

/* Shows message i from a table of 38 text numbers: with flag set, through message_show for the
   default time; otherwise, when the entry is not 0, in message slot 0 (owner 15) for 150 frames. */
void message_show_from_table(s32 message_index, u8 use_default) {
    struct MessageTextIds table = message_text_ids;

    if (use_default) {
        message_show(table.unk_00[message_index], -1, 0);
    } else if (table.unk_00[message_index] != 0) {
        message_slot_show(0, 15, table.unk_00[message_index], 150, 0, 0, 0);
    }
}
/* localdecomp:end func_L01_0044FC48 */

LINKER_REMNANT("asm/levels", func_L01_0044FD80);
