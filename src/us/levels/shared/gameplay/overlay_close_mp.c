#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_00597450 */
extern s32 screen_is_pending_us(s32);
extern void sound_resume_groups_us(s32);
extern void stream_resume_us(void);
extern void sound_pump_us(void);
extern void pad_history_clear(s32);
extern s32 mp_dialog_overlay_state_us[];

/* If `screen_is_pending_us`(3) is zero, calls `sound_resume_groups_us`(0x4D), `stream_resume_us` and `sound_pump_us`; then
 * calls `pad_history_clear`(0) and clears `mp_dialog_overlay_state_us`[0]. */
void overlay_close_mp_us(void) {
    if (screen_is_pending_us(3) == 0) {
        sound_resume_groups_us(0x4D);
        stream_resume_us();
        sound_pump_us();
    }
    pad_history_clear(0);
    mp_dialog_overlay_state_us[0] = 0;
}
/* localdecomp:end func_L39_00597450 */
