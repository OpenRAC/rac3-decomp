#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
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
void moby_look_at_update(u8 *moby, u8 *look, s32 first_joint, s32 second_joint, s32 split_to_layers) {
    vu0_v4 delta, target, pos;
    f32 yaw, pitch;
    f32 gain = *(f32 *)(look + 0x120);
    f32 damping = *(f32 *)(look + 0x124);
    *(s32 *)(look + 0x12C) = split_to_layers;
    if (!mem_equal(zero_vector, look, 16)) {
        __asm__("lqc2 $vf2, %2\n\tlqc2 $vf1, %1\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
            : "=m"(delta) : "m"(*(vu0_v4 *)look), "m"(*(vu0_v4 *)(moby + 0x10)) : "vf1", "vf2");
        yaw = angle_sub(fast_atan2(delta.x, delta.y), *(f32 *)(moby + 0xF8));
        pitch = -fast_atan2(vec_length_xy(&delta), delta.z);
    } else {
        if (((*(u8 *)(look + 0x14C) ^ 1) & 1) &&
            vec_distance_xy(moby + 0x10, &hero.pos) < *(f32 *)(look + 0x144) &&
            angle_between(*(f32 *)(moby + 0xF8), fast_atan2(hero.pickup_point.x - *(f32 *)(moby + 0x10), hero.pickup_point.y - *(f32 *)(moby + 0x14))) < *(f32 *)(look + 0x140)) {
            if (vec_length(&hero.vel) > 0.01f)
                *(s32 *)(look + 0x15C) = *(s32 *)(look + 0x148);
            else
                timer_tick(look + 0x15C);
        } else if (*(s32 *)(look + 0x15C)) {
            *(s32 *)(look + 0x15C) = 0;
            target = *(vu0_v4 *)&hero.pickup_point;
        }
        if (timer_tick(look + 0x158)) {
            *(s32 *)(look + 0x158) = (s32)((rand_range((f32)*(s32 *)(look + 0x150), (f32)*(s32 *)(look + 0x154)) * 5.0f + 2.0f) / 6.0f);
            *(f32 *)(look + 0x164) = rand_range(*(f32 *)(look + 0x118), *(f32 *)(look + 0x11C));
            *(f32 *)(look + 0x160) = rand_range(*(f32 *)(look + 0x110), *(f32 *)(look + 0x114));
        }
        if (*(s32 *)(look + 0x15C) && ((*(u8 *)(look + 0x14C) ^ 1) & 1)) {
            target = *(vu0_v4 *)&hero.pickup_point;
            pos = *(vu0_v4 *)(moby + 0x10);
            target.z += hero.pickup_point.z - hero.pos.z;
            pos.z += *(f32 *)(look + 0x128);
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                : "=m"(delta) : "m"(target), "m"(pos) : "vf1", "vf2");
            yaw = angle_sub(fast_atan2(delta.x, delta.y), *(f32 *)(moby + 0xF8));
            pitch = -fast_atan2(vec_length_xy(&delta), delta.z);
            *(f32 *)(look + 0x164) = yaw;
            *(f32 *)(look + 0x160) = pitch;
            gain *= 3.0f;
            damping *= 3.0f;
        } else {
            yaw = *(f32 *)(look + 0x164);
            pitch = *(f32 *)(look + 0x160);
            if ((*(s32 *)(look + 0x14C) & 2) == 0) yaw = pitch = 0.0f;
        }
    }
    if (yaw > *(f32 *)(look + 0x11C)) yaw = *(f32 *)(look + 0x11C);
    else if (yaw < *(f32 *)(look + 0x118)) yaw = *(f32 *)(look + 0x118);
    if (pitch > -*(f32 *)(look + 0x110)) pitch = -*(f32 *)(look + 0x110);
    else if (pitch < -*(f32 *)(look + 0x114)) pitch = -*(f32 *)(look + 0x114);
    if (*(s32 *)(look + 0x12C)) {
        f32 x1 = yaw * *(f32 *)(look + 0x138);
        f32 x2;
        if (*(u16 *)(moby + 0x34) & 0x8000) x1 = -x1;
        *(f32 *)(look + 0x78) = x1;
        x2 = yaw * *(f32 *)(look + 0x13C);
        if (*(u16 *)(moby + 0x34) & 0x8000) x2 = -x2;
        *(f32 *)(look + 0xF8) = x2;
        x1 = pitch * *(f32 *)(look + 0x13C);
        x2 = pitch * *(f32 *)(look + 0x138);
        *(f32 *)(look + 0xF4) = x1;
        *(f32 *)(look + 0x74) = x2;
    }
    if ((&cheat_big_clank)[1]) *(f32 *)(look + 0x80) = 2.75f;
    joint_layer_drive(moby, look + 0x10, first_joint, gain * 1.44f, damping * 1.44f);
    joint_layer_drive(moby, look + 0x90, second_joint, gain * 1.44f, damping * 1.44f);
    qzero(look);
}
/* localdecomp:end func_L03_0043BE98 */
