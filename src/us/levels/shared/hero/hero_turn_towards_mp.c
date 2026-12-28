#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/shared_hero_records.h"

#include "vu0.h"
#include "structs/mp_hero.h"
extern s32 pad_pressed_within(s32, s32, void *, void *);
extern s32 hero_held_item_mp(void *);
extern f32 angle_spring(f32 *out, void *a, void *b, f32 f0, f32 f1, f32 f2, f32 f3);

/* localdecomp:start func_L39_00630AC0 */
extern void hero_turn_towards_local_mp(u8 *self, void *arg, f32 a, f32 b, f32 c);

/*
 * Smooths the camera angle: raises minimum a and c when the hero is in a special view, then either
 * calls `hero_turn_towards_local_mp` or stores the result of angle_spring (current angle, rate and
 * the limits a, b, c).
 */
void hero_turn_towards_mp_us(struct MpHero *v, s32 arg, f32 a, f32 b, f32 c) {
    struct HeroTurnTowardsRecord *s = (struct HeroTurnTowardsRecord *)v;

    if (s->look_cam_mode != 0) {
        if (v->firing != 0 || pad_pressed_within(0x28, 2, 0, s->unk_2534) != 0) {
            if (hero_held_item_mp(v) != 10) {
                if (a < 0.200000003f) {
                    a = 0.200000003f;
                }
                if (c < (DEG_TO_RAD(3000.0f) * NTSC_FRAME_TIME)) {
                    c = DEG_TO_RAD(3000.0f) * NTSC_FRAME_TIME;
                }
            }
        }
    }
    if (s->gravity_mode != 0) {
        ((void (*)(u8 *, f32, f32, f32, void *))hero_turn_towards_local_mp)(s, a, b, c, (void *)arg);
    } else {
        s->yaw_error = ((f32 (*)(f32 *, f32, void *, f32, f32, f32, void *))angle_spring)((f32 *)&s->unk_00[184], s->move_yaw, s->unk_FD4, a, b, c, (void *)arg);
    }
}
/* localdecomp:end func_L39_00630AC0 */
