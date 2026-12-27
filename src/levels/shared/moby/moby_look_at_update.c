#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_moby_records.h"
#include "vu0.h"
#include "structs/hero.h"

/* localdecomp:start func_L03_0043BE98 */
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern struct Hero hero;
extern u8 cheat_big_clank;
extern s32 mem_equal(void *, void *, s32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 vec_length_xy(void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 vec_length(void *);
extern s32 timer_tick(void *);
extern f32 rand_range(f32, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* Turns two joint layers so a moby looks somewhere: at the point in the look block when one is
   set, otherwise at the hero when he is close and in view, or in a random direction changed at
   random intervals. Yaw and pitch are clamped to the block's limits, and the point is cleared
   for the next frame. */
void moby_look_at_update(struct Moby *moby, struct AquatosActorLookRecord *look, s32 first_joint, s32 second_joint, s32 split_to_layers) {
    vu0_v4 delta, target, pos;
    f32 yaw, pitch;
    f32 gain = look->gain;
    f32 damping = look->damping;
    look->split_to_layers = split_to_layers;
    if (!mem_equal(zero_vector, look, 16)) {
        __asm__("lqc2 $vf2, %2\n\tlqc2 $vf1, %1\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
            : "=m"(delta) : "m"(look->look), "m"(moby->position) : "vf1", "vf2");
        yaw = angle_sub(fast_atan2(delta.x, delta.y), moby->rotation.z);
        pitch = -fast_atan2(vec_length_xy(&delta), delta.z);
    } else {
        if (((look->unk_14C ^ 1) & 1) &&
            vec_distance_xy(&moby->position, &hero.pos) < look->unk_144 &&
            angle_between(moby->rotation.z, fast_atan2(hero.pickup_point.x - moby->position.x, hero.pickup_point.y - moby->position.y)) < look->unk_140) {
            if (vec_length(&hero.vel) > 0.01f)
                look->timer_15C = look->timer_15_c;
            else
                timer_tick(&look->timer_15C);
        } else if (look->timer_15C) {
            look->timer_15C = 0;
            target = *(vu0_v4 *)&hero.pickup_point;
        }
        if (timer_tick(&look->timer_158)) {
            look->timer_158 = (s32)((rand_range((f32)look->unk_150, (f32)look->unk_154) * 5.0f + 2.0f) / 6.0f);
            look->yaw_164 = rand_range(look->yaw_118, look->yaw_11C);
            look->pitch = rand_range(look->unk_110, look->unk_114);
        }
        if (look->timer_15C && ((look->unk_14C ^ 1) & 1)) {
            target = *(vu0_v4 *)&hero.pickup_point;
            pos = moby->position;
            target.z += hero.pickup_point.z - hero.pos.z;
            pos.z += look->unk_128;
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                : "=m"(delta) : "m"(target), "m"(pos) : "vf1", "vf2");
            yaw = angle_sub(fast_atan2(delta.x, delta.y), moby->rotation.z);
            pitch = -fast_atan2(vec_length_xy(&delta), delta.z);
            look->yaw_164 = yaw;
            look->pitch = pitch;
            gain *= 3.0f;
            damping *= 3.0f;
        } else {
            yaw = look->yaw_164;
            pitch = look->pitch;
            if ((*(s32 *)&look->unk_14C & 2) == 0) yaw = pitch = 0.0f;
        }
    }
    if (yaw > look->yaw_11C) yaw = look->yaw_11C;
    else if (yaw < look->yaw_118) yaw = look->yaw_118;
    if (pitch > -look->unk_110) pitch = -look->unk_110;
    else if (pitch < -look->unk_114) pitch = -look->unk_114;
    if (look->split_to_layers) {
        f32 x1 = yaw * look->unk_138;
        f32 x2;
        if (moby->mode_flags & 0x8000) x1 = -x1;
        look->unk_78 = x1;
        x2 = yaw * look->unk_13C;
        if (moby->mode_flags & 0x8000) x2 = -x2;
        look->unk_F8 = x2;
        x1 = pitch * look->unk_13C;
        x2 = pitch * look->unk_138;
        look->unk_F4 = x1;
        look->unk_74 = x2;
    }
    if ((&cheat_big_clank)[1]) look->unk_80 = 2.75f;
    joint_layer_drive(moby, look->layer, first_joint, gain * 1.44f, damping * 1.44f);
    joint_layer_drive(moby, look->layer2, second_joint, gain * 1.44f, damping * 1.44f);
    qzero(look);
}
/* localdecomp:end func_L03_0043BE98 */
