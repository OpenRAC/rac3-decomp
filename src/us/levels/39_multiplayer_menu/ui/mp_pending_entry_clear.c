#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"
#include "structs/hero.h"

/* localdecomp:start func_L39_005994D8 */



extern struct HelpBoxMp help_box_mp_us;
extern struct MpStreamStateLevel mp_stream_state_level_us;
extern struct MpDiscDirectoryLevel mp_disc_directory_level_us;
__asm__(".extern D_L39_001F0B80, 16");
__asm__(".extern D_001E0530_sda, 4");
extern HelpTable *D_001E0530_sda;

/* If a pending entry is set, checks its target against the two held slot values and sets those
 * slots' counters to 5 when they are not 6 or 7, then clears the pending entry. */
void mp_pending_entry_clear_us(void) {
    s32 a;
    s32 i;
    HelpTable *tbl;
    HelpTable *e;

    if (help_box_mp_us.state != 0) {
        i = help_box_mp_us.row;
        tbl = D_001E0530_sda;
        if (i != -1) {
            e = (HelpTable *)(i * 16 + (s32)tbl);
            a = e->voice;
            if (a != -1 && mp_disc_directory_level_us.list[a] != 0) {
                if (a == mp_stream_state_level_us.unk_98 - 0x1B58 || a == mp_stream_state_level_us.unk_70 - 0x1B58) {
                    if ((u16)(mp_stream_state_level_us.unk_76 - 6) >= 2) {
                        mp_stream_state_level_us.unk_76 = 5;
                    }
                    if ((u16)(mp_stream_state_level_us.unk_9E - 6) >= 2) {
                        mp_stream_state_level_us.unk_9E = 5;
                    }
                }
            }
        }
        help_box_mp_us.state = 0;
        help_box_mp_us.pending_id = -1;
        help_box_mp_us.row = -1;
        help_box_mp_us.timer = 0;
    }
}
/* localdecomp:end func_L39_005994D8 */
