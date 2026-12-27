#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/shared_hero_records.h"
#include "vu0.h"

/* localdecomp:start func_L39_00637D38 */

extern s32 timer_tick_short(void *);
extern void hero_face_camera_mp(void *);

/*
 * Saves the previous move vector and angle, ticks the two strafe timers, scales the hero's speed
 * by the result for the current strafe side, turns him towards the camera's yaw
 * (`hero_face_camera_mp`) and clears the turn rate and error. The integer divisions make the scale
 * 0 while the other side's timer is running.
 */
void hero_strafe_update_mp(struct HeroStrafeRecord *hero) {
    s32 side;
    s32 right_timer;
    f32 speed_scale;

    hero->unk_3D0 = hero->unk_FC0;
    hero->unk_3E8 = hero->unk_FD0;
    timer_tick_short(&hero->timer);
    timer_tick_short(&hero->right_timer);
    side = hero->side;
    speed_scale = 1.0f;
    if (side == 0) {
        hero->right_timer = 3;
        if (hero->timer != 0) {
            speed_scale = (f32)(side / 3);
        }
    } else if (side == 1) {
        hero->timer = 3;
        right_timer = hero->right_timer;
        if (right_timer != 0) {
            speed_scale = (f32)((3 - right_timer) / 3);
        }
    }
    hero->unk_FB4 *= speed_scale;
    hero_face_camera_mp(hero);
    hero->unk_FD8 = 0;
    hero->unk_FD4 = 0;
}
/* localdecomp:end func_L39_00637D38 */
