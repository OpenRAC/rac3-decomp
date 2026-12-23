#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_0044FC48 */
typedef struct {
    s32 v[38];
} MessageTextIdTable;

extern MessageTextIdTable message_text_ids;
extern void message_show(s32, s32, s32);
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);

/* Shows message i from a table of 38 text numbers: with flag set, through message_show for the
   default time; otherwise, when the entry is not 0, in message slot 0 (owner 15) for 150 frames. */
void message_show_from_table(s32 message_index, u8 use_default) {
    MessageTextIdTable table = message_text_ids;

    if (use_default) {
        message_show(table.v[message_index], -1, 0);
    } else if (table.v[message_index] != 0) {
        message_slot_show(0, 15, table.v[message_index], 150, 0, 0, 0);
    }
}
/* localdecomp:end func_L01_0044FC48 */

LINKER_REMNANT("asm/levels", func_L01_0044FD80);
