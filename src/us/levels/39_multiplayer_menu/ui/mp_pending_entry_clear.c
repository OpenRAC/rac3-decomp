#include "common.h"
#include "version.h"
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
extern s32 *help_voice_list_get(void); /* Asia only: the list in the disc directory */

/* If a pending entry is set, checks its target against the two held slot values and sets those
 * slots' counters to 5 when they are not 6 or 7, then clears the pending entry. */
void mp_pending_entry_clear_us(void) {
    s32 a;
    s32 i;
    HelpTable *tbl;
    HelpTable *e;
#ifdef VERSION_ASIA
    s32 *voices;
#endif

    if (help_box_mp_us.state != 0) {
#ifdef VERSION_ASIA
        voices = help_voice_list_get();
#endif
        i = help_box_mp_us.row;
        if (i != -1) {
            tbl = D_001E0530_sda;
            e = (HelpTable *)(i * 16 + (s32)tbl);
            a = e->voice;
            if (a != -1 && ASIA_OR(voices[a], mp_disc_directory_level_us.list[a]) != 0) {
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
#ifdef VERSION_ASIA
        help_box_mp_us.state = 0;
        help_box_mp_us.yoff_timer = 0;
        help_box_mp_us.unk_48 = 0;
        help_box_mp_us.pending_id = -1;
        help_box_mp_us.row = -1;
        help_box_mp_us.timer = 0;
#else
        help_box_mp_us.state = 0;
        help_box_mp_us.pending_id = -1;
        help_box_mp_us.row = -1;
        help_box_mp_us.timer = 0;
#endif
    }
}
/* localdecomp:end func_L39_005994D8 */
