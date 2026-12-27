#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_moby_records.h"
#include "vu0.h"
#include "structs/hero.h"

/* localdecomp:start func_L03_00438870 */
extern u8 D_L03_001D66B0[] __attribute__((section(".sdata")));
extern struct Hero hero_us;
extern u8 cheat_big_clank_us;
extern s32 mem_equal(void *, void *, s32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern f32 vec_length_xy_us(void *);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 vec_length_us(void *);
extern s32 timer_tick_us(void *);
extern f32 rand_range_us(f32, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* Turns two joint layers so a moby looks somewhere: at the point in the look block when one is
   set, otherwise at the hero when he is close and in view, or in a random direction changed at
   random intervals. Yaw and pitch are clamped to the block's limits, and the point is cleared for
   the next frame. */
void moby_look_at_update_us(struct MobyLookRecord *m, struct AquatosActorLookRecord *s, s32 a2, s32 a3, s32 a4) {
    vu0_v4 delta, target, pos;
    f32 yaw, pitch;
    f32 rate1 = s->gain;
    f32 rate2 = s->damping;
    s->split_to_layers = a4;
    if (!mem_equal(D_L03_001D66B0, s, 16)) {
        __asm__("lqc2 $vf2, %2\n\tlqc2 $vf1, %1\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
            : "=m"(delta) : "m"(s->look), "m"(m->pos) : "vf1", "vf2");
        yaw = angle_sub_us(fast_atan2_us(delta.x, delta.y), m->angle);
        pitch = -fast_atan2_us(vec_length_xy_us(&delta), delta.z);
    } else {
        if (((s->unk_14C ^ 1) & 1) &&
            vec_distance_xy_us(&m->pos, &hero_us.pos) < s->unk_144 &&
            angle_between_us(m->angle, fast_atan2_us(hero_us.pickup_point.x - m->pos.x, hero_us.pickup_point.y - m->pos.y)) < s->unk_140) {
            if (vec_length_us(&hero_us.vel) > 0.01f)
                s->timer_15C = s->timer_15_c;
            else
                timer_tick_us(&s->timer_15C);
        } else if (s->timer_15C) {
            s->timer_15C = 0;
            target = *(vu0_v4 *)&hero_us.pickup_point;
        }
        if (timer_tick_us(&s->timer_158)) {
            s->timer_158 = (s32)rand_range_us((f32)s->unk_150, (f32)s->unk_154);
            s->yaw_164 = rand_range_us(s->yaw_118, s->yaw_11C);
            s->pitch = rand_range_us(s->unk_110, s->unk_114);
        }
        if (s->timer_15C && ((s->unk_14C ^ 1) & 1)) {
            target = *(vu0_v4 *)&hero_us.pickup_point;
            pos = m->pos;
            target.z += hero_us.pickup_point.z - hero_us.pos.z;
            pos.z += s->unk_128;
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                : "=m"(delta) : "m"(target), "m"(pos) : "vf1", "vf2");
            yaw = angle_sub_us(fast_atan2_us(delta.x, delta.y), m->angle);
            pitch = -fast_atan2_us(vec_length_xy_us(&delta), delta.z);
            s->yaw_164 = yaw;
            s->pitch = pitch;
            rate1 *= 3.0f;
            rate2 *= 3.0f;
        } else {
            yaw = s->yaw_164;
            pitch = s->pitch;
            if ((*(s32 *)&s->unk_14C & 2) == 0) yaw = pitch = 0.0f;
        }
    }
    if (yaw > s->yaw_11C) yaw = s->yaw_11C;
    else if (yaw < s->yaw_118) yaw = s->yaw_118;
    if (pitch > -s->unk_110) pitch = -s->unk_110;
    else if (pitch < -s->unk_114) pitch = -s->unk_114;
    if (s->split_to_layers) {
        f32 x1 = yaw * s->unk_138;
        f32 x2;
        if (m->mode_flags & 0x8000) x1 = -x1;
        s->unk_78 = x1;
        x2 = yaw * s->unk_13C;
        if (m->mode_flags & 0x8000) x2 = -x2;
        s->unk_F8 = x2;
        x1 = pitch * s->unk_13C;
        x2 = pitch * s->unk_138;
        s->unk_F4 = x1;
        s->unk_74 = x2;
    }
    if ((&cheat_big_clank_us)[1]) s->unk_80 = 2.75f;
    joint_layer_drive(m, s->layer, a2, rate1, rate2);
    joint_layer_drive(m, s->layer2, a3, rate1, rate2);
    qzero(s);
}
/* localdecomp:end func_L03_00438870 */
