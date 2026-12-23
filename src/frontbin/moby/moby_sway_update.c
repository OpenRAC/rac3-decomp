#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/moby/moby_sway_update.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern void moby_sway_update();
extern s32 moby_play_sound();
/* --- end of declarations from other files --- */

typedef int Q_3C1440 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3C1440;
typedef struct { u8 p0[0x10]; V_3C1440 pos; u8 p20[0xA0]; u8 fC0[0x30]; V_3C1440 fF0; } SwayingMoby;
typedef struct {
    V_3C1440 f0; V_3C1440 f10; u8 f20[0x10]; f32 f30[3]; f32 f3C[3]; f32 f48[3]; f32 f54[3];
    f32 f60; f32 f64; f32 f68; f32 f6C; f32 f70; f32 f74; f32 f78[3]; f32 f84[3]; f32 f90[3]; f32 f9C[3]; s32 fA8; s32 fAC;
} MobySway;
typedef struct { u8 p0[0x80]; V_3C1440 f80; u8 p90[0x2CC]; SwayingMoby *f35C; s32 f360; } SwayHeroView;
extern SwayHeroView hero;
extern s32 func_0011A264(void *, s32, s32);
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
#define VSUB_3C1440(d, a, b) { Q_3C1440 p, q; __asm__("lqc2 %0, %1" : "=j"(p) : "m"(a)); __asm__("lqc2 %0, %1" : "=j"(q) : "m"(b)); __asm__("vsub.xyz %0, %1, %2" : "=j"(p) : "j"(p), "j"(q)); __asm__("sqc2 %1, %0" : "=m"(d) : "j"(p)); }
/* localdecomp:start func_003C6990 */
#include "vu0.h"
/* Updates a swaying moby each frame: a damped spring pushed by a given point, or by the hero
   standing on it, plus a sine wobble. It tilts the moby about its pivot, sinks it along gravity
   and records the motion for moving collision. */
void moby_sway_update(SwayingMoby *moby, MobySway *sway, V_3C1440 *push_point) {
    V_3C1440 old_pos, old_angles;
    f32 push[4] __attribute__((aligned(16)));
    V_3C1440 offset, tilt, f, tilt_matrix[3], pivot_now, correction, movement;
    s32 n;
    f32 *wobble;
    s32 motion_record;
    s32 m;
    old_pos = moby->pos;
    old_angles = moby->fF0;
    func_0011A264(push, 0, 0x10);
    if (push_point != 0 || (hero.f35C == moby && hero.f360 >= 2)) {
        if (push_point != 0) vec_sub_ab(&offset, push_point, &moby->pos);
        else vec_sub_ab(&offset, &hero.f80, &moby->pos);
        vec_to_moby_space(moby, &offset, &offset, 0);
        vec_sub_ab(&offset, &offset, &sway->f10);
        push[0] = -offset.y * sway->f6C;
        push[1] = offset.x * sway->f70;
        push[2] = -sway->f74;
        if (sway->fAC == 0) {
            for (m = 0; m < 3; m++) sway->f3C[m] += push[m] * sway->f78[m];
            sway->fAC = 8;
        }
    } else {
        timer_tick(&sway->fAC);
    }
    wobble = &offset.x;
    for (n = 0; n < 3; n++) {
        sway->f3C[n] += sway->f48[n] * (push[n] - sway->f30[n]);
        sway->f3C[n] -= sway->f54[n] * sway->f3C[n];
        sway->f30[n] += sway->f3C[n];
        sway->f84[n] = angle_add(sway->f84[n], sway->f90[n]);
        wobble[n] = sway->f9C[n] * fast_sin(sway->f84[n]);
    }
    *(Q_3C1440 *)&f = 0;
    f.x = sway->f30[0] + offset.x;
    f.y = sway->f30[1] + offset.y;
    tilt = f;
    if (sway->f60 < tilt.x) tilt.x = sway->f60;
    else if (tilt.x < -sway->f60) tilt.x = -sway->f60;
    if (tilt.y > sway->f64) tilt.y = sway->f64;
    else if (tilt.y < -sway->f64) tilt.y = -sway->f64;
    mat3_from_euler_vu0(tilt_matrix, &tilt);
    mat3_from_euler_vu0(moby->fC0, sway->f20);
    matrix_multiply(moby->fC0, moby->fC0, tilt_matrix);
    f = sway->f10;
    f.z = f.z + offset.z;
    vec_rotate_by_matrix(&pivot_now, &f, moby->fC0);
    {
        Q_3C1440 t1, t2, t3, t4, w, t5, t6, t7, t8;
        __asm__("lqc2 %0, %1" : "=j"(t1) : "m"(pivot_now));
        __asm__("lqc2 %0, %1" : "=j"(t2) : "m"(moby->pos));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(t3) : "j"(t1), "j"(t2));
        __asm__("sqc2 %1, %0" : "=m"(pivot_now) : "j"(t3));
        __asm__("lqc2 %0, %1" : "=j"(w) : "m"(moby->pos));
        __asm__("lqc2 %0, %1" : "=j"(t4) : "m"(sway->f0));
        __asm__("lqc2 %0, %1" : "=j"(t5) : "m"(pivot_now));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(t6) : "j"(t4), "j"(t5));
        __asm__("sqc2 %1, %0" : "=m"(correction) : "j"(t6));
        __asm__("lqc2 %0, %1" : "=j"(t7) : "m"(correction));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(t8) : "j"(w), "j"(t7));
        __asm__("sqc2 %1, %0" : "=m"(moby->pos) : "j"(t8));
    }
    {
        f32 v = -sway->f30[2];
        if (sway->f68 < v) v = sway->f68;
        else if (v < -sway->f68) v = -sway->f68;
        moby_offset_down_gravity(moby, &moby->pos, &moby->pos, v);
    }
    motion_record = moby_moving_collision(moby);
    if (motion_record != 0) {
        vec_sub_ba(&movement, &moby->pos, &old_pos);
        moby_record_motion(motion_record, &movement, &old_angles, &moby->fF0);
    }
}
/* localdecomp:end func_003C6990 */

LINKER_REMNANT("asm/remnants", func_003C6E48);

/* localdecomp:start func_003C6EA0 */
typedef struct { u16 id; u16 t; } AnimSoundTrigger;
typedef struct { u8 p0[0x10]; u8 k; u8 p11; u8 n; u8 p13[9]; AnimSoundTrigger e[1]; } AnimSoundSequence;
typedef struct { u8 p0[0xC]; u8 cnt; u8 pD[0x3B]; AnimSoundSequence *y[1]; } AnimSoundClass;
typedef struct { u8 p0[0x24]; AnimSoundClass *x; } AnimSoundMoby;
/* Plays the trigger sounds of a moby's animation sequence that lie at or before the keyframe. */
void moby_play_triggers_until(AnimSoundMoby *moby, s32 sequence, u16 keyframe) {
    AnimSoundClass *moby_class = moby->x;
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
/* Packs four fields into one 64-bit word (a in the top half; b, c shifted by 8 and d shifted by
   16 below), stores it at +0x38 and returns it. */
unsigned long moby_pack_render_fields(u8 *p, unsigned long a, unsigned long b, unsigned long c, unsigned long d) {
    register unsigned long shifted __asm__("$5") = a << 32;
    __asm__ volatile("" : "+r"(shifted));
    c <<= 8;
    d <<= 16;
    __asm__ volatile("" : "+r"(d));
    return *(unsigned long *)(p + 0x38) = shifted | b | c | d;
}
/* localdecomp:end func_003C6F90 */
