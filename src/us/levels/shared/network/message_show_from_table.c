#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"

/* NTSC-U version of `message_show_from_table`. Constants changed from PAL to NTSC-U: 150 -> 180. */
/* localdecomp:start func_L01_0044C9C8 */

extern struct MessageTextIds message_text_ids_us;
extern void message_show(s32, s32, s32);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);

/* Shows message i from a table of 38 text numbers: with flag set, through message_show for the
   default time; otherwise, when the entry is not 0, in message slot 0 (owner 15) for 180 frames.
   */
void message_show_from_table_us(s32 i, u8 flag) {
    struct MessageTextIds t = message_text_ids_us;

    if (flag) {
        message_show(t.unk_00[i], -1, 0);
    } else if (t.unk_00[i] != 0) {
        message_slot_show(0, 15, t.unk_00[i], 180, 0, 0, 0);
    }
}
/* localdecomp:end func_L01_0044C9C8 */
