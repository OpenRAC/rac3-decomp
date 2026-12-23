#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00598720 */
void sound_pump();
void sound_resume_groups(s32);
s32 screen_is_pending(s32);
void stream_resume();
void pad_history_clear(s32);
extern s32 mp_dialog_overlay_state[];

/* Closes the overlay: unless `screen_is_pending`(3) is nonzero, resumes the paused sound groups and
   pumps the sound system, then clears the pad history and sets the overlay state to 0. */
void overlay_close_mp(void) {
    if (screen_is_pending(3) == 0) {
        sound_resume_groups(0x4D);
        stream_resume();
        sound_pump();
    }
    pad_history_clear(0);
    mp_dialog_overlay_state[0] = 0;
}
/* localdecomp:end func_L39_00598720 */
