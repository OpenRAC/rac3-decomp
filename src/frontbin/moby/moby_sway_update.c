#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/moby/moby_sway_update.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/moby_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void moby_sway_update();
extern s32 moby_play_sound();
/* --- end of declarations from other files --- */

extern struct Hero hero;
extern s32 mem_set(void *, s32, s32);
extern void vec_to_moby_space();
extern s32 timer_tick(void *);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern void mat3_from_euler_vu0();
extern void matrix_multiply();
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void moby_offset_down_gravity(void *, void *, void *, f32);
extern s32 moby_moving_collision();
extern void moby_record_motion();
#define VSUB_3C1440(d, a, b) { vu0_q p, q; __asm__("lqc2 %0, %1" : "=j"(p) : "m"(a)); __asm__("lqc2 %0, %1" : "=j"(q) : "m"(b)); __asm__("vsub.xyz %0, %1, %2" : "=j"(p) : "j"(p), "j"(q)); __asm__("sqc2 %1, %0" : "=m"(d) : "j"(p)); }
/* localdecomp:start func_003C6990 */
#include "vu0.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ unsigned long unk_38;
} MobySwayUpdateData;

/* Updates a swaying moby each frame: a damped spring pushed by a given point, or by the hero
   standing on it, plus a sine wobble. It tilts the moby about its pivot, sinks it along gravity
   and records the motion for moving collision. */
void moby_sway_update(struct Moby *moby, MobySway *sway, vu0_v4 *push_point) {
    vu0_v4 old_pos, old_angles;
    f32 push[4] __attribute__((aligned(16)));
    vu0_v4 offset, tilt, f, tilt_matrix[3], pivot_now, correction, movement;
    s32 n;
    f32 *wobble;
    s32 motion_record;
    s32 m;
    old_pos = moby->position;
    old_angles = moby->rotation;
    mem_set(push, 0, 0x10);
    if (push_point != 0 || (hero.ground_moby == moby && hero.ground_frames >= 2)) {
        if (push_point != 0) vec_sub_ab(&offset, push_point, &moby->position);
        else vec_sub_ab(&offset, &hero.pos, &moby->position);
        vec_to_moby_space(moby, &offset, &offset, 0);
        vec_sub_ab(&offset, &offset, &sway->position);
        push[0] = -offset.y * sway->unk_6C;
        push[1] = offset.x * sway->ground_offset;
        push[2] = -sway->shadow_depth;
        if (sway->pose_key == 0) {
            for (m = 0; m < 3; m++) sway->tilt_rate[m] += push[m] * sway->unk_78[m];
            sway->pose_key = 8;
        }
    } else {
        timer_tick(&sway->pose_key);
    }
    wobble = &offset.x;
    for (n = 0; n < 3; n++) {
        sway->tilt_rate[n] += sway->tilt_stiffness[n] * (push[n] - sway->tilt[n]);
        sway->tilt_rate[n] -= sway->unk_54[n] * sway->tilt_rate[n];
        sway->tilt[n] += sway->tilt_rate[n];
        sway->bob_angle[n] = angle_add(sway->bob_angle[n], sway->bob_rate[n]);
        wobble[n] = sway->bob_size[n] * fast_sin(sway->bob_angle[n]);
    }
    *(vu0_q *)&f = 0;
    f.x = sway->tilt[0] + offset.x;
    f.y = sway->tilt[1] + offset.y;
    tilt = f;
    if (sway->max_tilt_x < tilt.x) tilt.x = sway->max_tilt_x;
    else if (tilt.x < -sway->max_tilt_x) tilt.x = -sway->max_tilt_x;
    if (tilt.y > sway->max_tilt_y) tilt.y = sway->max_tilt_y;
    else if (tilt.y < -sway->max_tilt_y) tilt.y = -sway->max_tilt_y;
    mat3_from_euler_vu0(tilt_matrix, &tilt);
    mat3_from_euler_vu0(moby->matrix, sway->unk_20);
    matrix_multiply(moby->matrix, moby->matrix, tilt_matrix);
    f = sway->position;
    f.z = f.z + offset.z;
    vec_rotate_by_matrix(&pivot_now, &f, moby->matrix);
    {
        vu0_q t1, t2, t3, t4, w, t5, t6, t7, t8;
        __asm__("lqc2 %0, %1" : "=j"(t1) : "m"(pivot_now));
        __asm__("lqc2 %0, %1" : "=j"(t2) : "m"(moby->position));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(t3) : "j"(t1), "j"(t2));
        __asm__("sqc2 %1, %0" : "=m"(pivot_now) : "j"(t3));
        __asm__("lqc2 %0, %1" : "=j"(w) : "m"(moby->position));
        __asm__("lqc2 %0, %1" : "=j"(t4) : "m"(sway->bsphere));
        __asm__("lqc2 %0, %1" : "=j"(t5) : "m"(pivot_now));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(t6) : "j"(t4), "j"(t5));
        __asm__("sqc2 %1, %0" : "=m"(correction) : "j"(t6));
        __asm__("lqc2 %0, %1" : "=j"(t7) : "m"(correction));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(t8) : "j"(w), "j"(t7));
        __asm__("sqc2 %1, %0" : "=m"(moby->position) : "j"(t8));
    }
    {
        f32 v = -sway->tilt[2];
        if (sway->max_tilt_z < v) v = sway->max_tilt_z;
        else if (v < -sway->max_tilt_z) v = -sway->max_tilt_z;
        moby_offset_down_gravity(moby, &moby->position, &moby->position, v);
    }
    motion_record = moby_moving_collision(moby);
    if (motion_record != 0) {
        vec_sub_ba(&movement, &moby->position, &old_pos);
        moby_record_motion(motion_record, &movement, &old_angles, &moby->rotation);
    }
}
/* localdecomp:end func_003C6990 */

LINKER_REMNANT("asm/remnants", func_003C6E48);

/* localdecomp:start func_003C6EA0 */
/* Plays the trigger sounds of a moby's animation sequence that lie at or before the keyframe. */
void moby_play_triggers_until(struct Moby *moby, s32 sequence, u16 keyframe) {
    AnimSoundClass *moby_class = moby->pclass;
    AnimSoundSequence *anim;
    AnimSoundTrigger *triggers;
    s32 i;
    if (moby_class != 0 && sequence < moby_class->cnt) {
        anim = moby_class->y[sequence];
        if (anim->n != 0) {
            triggers = (AnimSoundTrigger *)((u8 *)anim + (anim->k * 4 + 0x1C));
            for (i = 0; i < anim->n && (keyframe << 4) >= triggers[i].t; i++) {
                moby_play_sound(triggers[i].id, 0, moby);
            }
        }
    }
}
/* localdecomp:end func_003C6EA0 */

LINKER_REMNANT("asm/remnants", func_003C6F78);

/* localdecomp:start func_003C6F90 */
/*
 * Packs four fields into one 64-bit word (a in the top half; b, c shifted by 8 and d shifted by 16
 * below), stores it and returns it.
 */
unsigned long moby_pack_render_fields(MobySwayUpdateData *p, unsigned long a, unsigned long b, unsigned long c, unsigned long d) {
    register unsigned long shifted __asm__("$5") = a << 32;
    __asm__ volatile("" : "+r"(shifted));
    c <<= 8;
    d <<= 16;
    __asm__ volatile("" : "+r"(d));
    return p->unk_38 = shifted | b | c | d;
}
/* localdecomp:end func_003C6F90 */
