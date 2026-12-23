#include "common.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L24_0035A970 */
extern f32 moby_anim_frame_number(void *);
extern void mover_step(void *, void *, s32, f32);
void mover_stop_and_fall(u8 *a0, u8 *a1);

/* Steers the enemy toward the target point only between animation frames 10 and 23; otherwise
   lets it settle without steering. */
void hover_enemy_steer_by_anim_frame(void *moby, s32 target) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);

    if (moby_anim_frame_number(moby) > 10.0f && moby_anim_frame_number(moby) < 23.0f) {
        mover_step(pvars + 0x1C0, moby, target, -9999999827968.0f);
    } else {
        mover_stop_and_fall(pvars + 0x1C0, moby);
    }
}
/* localdecomp:end func_L24_0035A970 */

/* localdecomp:start func_L24_0035AA18 */
/* Returns the enemy's target search radius for its current behavior: pvars +0x18C in modes 2 and
   3, otherwise +0x184. */
f32 hover_enemy_search_radius(void *moby) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);
    s32 mode = *((u8 *)moby + 0x95);

    if (mode != 1) {
        if (mode != 0) {
            if (mode < 4) {
                return *(f32 *)(pvars + 0x18C);
            }
        }
    }
    return *(f32 *)(pvars + 0x184);
}
/* localdecomp:end func_L24_0035AA18 */

/* localdecomp:start func_L24_0035AA48 */
extern f32 moby_anim_frame_number(void *);

/* Returns whether the current animation can be interrupted to change behavior, judged by the
   animation and the frame it is on. */
s32 hover_enemy_can_change_mode(u8 *moby)
{
    f32 frame = moby_anim_frame_number(moby);

    switch (moby[0x42]) {
    case 0:
    case 11:
        return 1;
    case 2:
        return frame < 8.0f || 82.0f < frame;
    case 3:
        return frame < 5.0f || 26.0f < frame;
    case 5:
        return moby[0x95] != 3;
    case 6:
        return 20.0f < frame;
    case 9:
        return frame < 5.0f;
    default:
        return 1;
    }
}
/* localdecomp:end func_L24_0035AA48 */
