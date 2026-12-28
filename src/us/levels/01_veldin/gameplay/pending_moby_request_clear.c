#include "common.h"
#include "version.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/globals_save.h"
#include "structs/globals_ui.h"
#include "structs/hero.h"
#include "structs/stream.h"

/* localdecomp:start func_L01_00418028 */


extern struct HelpState help_state_us;
extern StreamState sound_stream_state_us;
extern struct DiscToc disc_toc_us;
__asm__(".extern D_00160C40, 16");
__asm__(".extern D_001E0530_sda, 4");
extern HelpTable *D_001E0530_sda;
extern s32 *help_voice_list_get(void); /* Asia only: the list in the disc directory */

/* Clears a pending global request: if its entry's moby id is one that two global slots refer to,
 * sets their state values to 5, then resets the request fields to idle (-1 or 0). */
void pending_moby_request_clear_us(void) {
    s32 a;
    s32 i;
    HelpTable *tbl;
    HelpTable *e;
#ifdef VERSION_ASIA
    s32 *voices;
#endif

    if (help_state_us.state != 0) {
#ifdef VERSION_ASIA
        voices = help_voice_list_get();
#endif
        i = help_state_us.index;
        if (i != -1) {
            tbl = D_001E0530_sda;
            e = (HelpTable *)(i * 16 + (s32)tbl);
            a = e->voice;
            if (a != -1 && ASIA_OR(voices[a], disc_toc_us.unk_2648[a]) != 0) {
                if (a == sound_stream_state_us.channels[2].track - 0x1B58 || a == sound_stream_state_us.channels[1].track - 0x1B58) {
                    if ((u16)(sound_stream_state_us.channels[1].state - 6) >= 2) {
                        sound_stream_state_us.channels[1].state = 5;
                    }
                    if ((u16)(sound_stream_state_us.channels[2].state - 6) >= 2) {
                        sound_stream_state_us.channels[2].state = 5;
                    }
                }
            }
        }
#ifdef VERSION_ASIA
        help_state_us.state = 0;
        help_state_us.unk_44 = 0;
        help_state_us.unk_48 = 0;
        help_state_us.request = -1;
        help_state_us.index = -1;
        help_state_us.timer = 0;
#else
        help_state_us.state = 0;
        help_state_us.request = -1;
        help_state_us.index = -1;
        help_state_us.timer = 0;
#endif
    }
}
/* localdecomp:end func_L01_00418028 */
