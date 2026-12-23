#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L20_003FB120 */
void moby_remove(s32);
void moby_killed(void *, s32, s32);
s32 class_sound_play(s32, s32, s32, s32);

/* Death of the two-moby enemy: plays a sound of class 0x1E00, removes the partner moby and
   awards the kill. */
void enemy_pair_killed(void *moby) {
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    class_sound_play(0, 0, moby, 0x1E00);
    moby_remove((*(s32 *)((u8 *)pvars + 0x2EC)));
    *(s32 *)((u8 *)pvars + 0x240) = 0;
    moby_killed(moby, 0, 3);
}
/* localdecomp:end func_L20_003FB120 */

/* localdecomp:start func_L20_003FB180 */
extern void timer_tick(void *);
extern void timer_tick_short(void *);
extern void joint_layer_target_scale_by_flag(u8 *, void *, s32, s32, f32);

/* Ticks the enemy's two timers and frame counter and updates one of its joint layers. */
void enemy_pair_frame_end(u8 *moby) {
    u8 *pvars;
    u32 frames;

    pvars = *(u8 **)(moby + 0x68);
    timer_tick(pvars + 0x2E0);
    timer_tick_short(pvars + 0x2E4);
    frames = *(u16 *)(moby + 0x96);
    if (frames <= 0xFFFE) {
        *(u16 *)(moby + 0x96) = frames + 1;
    }
    joint_layer_target_scale_by_flag(moby, pvars + 0x250, 0, 1, 2.5f);
}
/* localdecomp:end func_L20_003FB180 */
