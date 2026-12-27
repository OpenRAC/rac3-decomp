#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/pad.h"

/*
 * NTSC-U version of `mp_frame_counters_update` in src/levels/shared/movie/mp_movie_start.c: 0x2EE
 * -> 0x384 (15 s at 60 Hz).
 */
/* localdecomp:start func_L39_005F9670 */

extern struct Pad *mp_active_pad_us;
extern s32 D_001D9718_sda_005F9670;
__asm__(".extern D_001D9718_sda_005F9670, 4");
extern s32 frame_count_mp_us;
extern s32 D_L39_00240508_005F9670;
extern s32 D_001D4C78_sda_005F9670;
__asm__(".extern D_001D4C78_sda_005F9670, 4");
extern s32 play_time_counting_enabled_mp_us;
extern s32 D_001D5BCC_sda_005F9670;
__asm__(".extern D_001D5BCC_sda_005F9670, 4");
extern s32 level_play_time_frames_us[];
extern s32 D_L39_0024C118;
extern s32 D_L39_002433A0;

/* Updates idle counters: resets the idle counter when any of the pad inputs is nonzero, otherwise
 * increments it, advances a frame counter, and counts per-slot usage while the idle count is under
 * 900. */
void mp_frame_counters_update_us(void) {
    struct Pad *p = mp_active_pad_us;

    if (p->held != 0 || p->lx != 0.0f || p->ly != 0.0f || p->rx != 0.0f || p->ry != 0.0f) {
        D_001D9718_sda_005F9670 = 0;
    } else {
        D_001D9718_sda_005F9670 = D_001D9718_sda_005F9670 + 1;
    }
    frame_count_mp_us = frame_count_mp_us + 1;
    D_001D4C78_sda_005F9670 = D_L39_00240508_005F9670 + 1;
    if (play_time_counting_enabled_mp_us != 0 && D_001D9718_sda_005F9670 < 0x384) {
        level_play_time_frames_us[D_001D5BCC_sda_005F9670]++;
    }
    if (D_L39_0024C118 != D_L39_00240508_005F9670 - 1) {
        D_L39_002433A0 = -1;
    }
}
/* localdecomp:end func_L39_005F9670 */
