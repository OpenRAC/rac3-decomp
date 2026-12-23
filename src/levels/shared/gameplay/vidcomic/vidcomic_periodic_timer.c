#include "common.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L31_00347CB8 */
extern s32 vidcomic_spawner_frame_counter[];
/* Periodic trigger on the frame counter: returns 1 when the frame is in the first a2 frames of a
   period of a0 (offset a1) and a2 frames have passed since the last firing kept in *a3, which it
   updates. Returns 0 for a non-positive period or window. */
s32 vidcomic_periodic_timer(s32 period, s32 offset, s32 window, s32 *last_fired) {
    s32 now = vidcomic_spawner_frame_counter[0];
    s32 phase = now + period - offset;
    s32 last;
    if (period <= 0 || window <= 0) {
        return 0;
    }
    last = -period;
    if (last_fired != 0) {
        last = *last_fired;
    }
    if (phase % period < window && last + window < now) {
        if (last_fired != 0) {
            *last_fired = now;
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L31_00347CB8 */
