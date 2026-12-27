#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_effects_records.h"

/*
 * NTSC-U version of `debris_ball_step` in src/levels/shared/effects/debris_init.c. Constants
 * changed from PAL to NTSC-U: 0.04 -> 0.0333333; 0.0028 -> 0.00194444.
 */
#include "vu0.h"
#include "structs/moby.h"
#include "structs/effects_types.h"
extern s32 debris_ball_step_us(struct Moby *self);
extern void vec_set_length_us(void *a, void *b, f32 s);
extern void vec3_cross_us(void *out, void *m, void *v);
extern void gravity_direction_us(void *a, void *b, s32 c);
extern s32 moby_play_sound_us(s32 a, s32 b, u8 *c);

/* localdecomp:start func_L01_003F6060 */
#include "vu0.h"


extern void func_L01_003F63A8_003F6060(u8 *a0);
extern s32 func_L01_003F68E8_003F6060(u8 *self);
extern void func_L01_003F6CD0_003F6060(u8 *self, void *a, void *b);
extern f32 vec3_dot_us(void *, f32 *);
extern f32 vec_length_us(void *);
extern void approach_float_us(f32 *, f32, f32);
extern void quaternion_from_axis_sine_us(u8 *a0, void *a1, f32 f12);
extern void quat_nlerp_shortest_us(void *, void *, void *, f32);
extern s32 level_sound_play_us(s32, s32, s32);
extern void func_L01_004A75E0_003F6060(s32 a, void *b);
extern void func_L01_0040C260_003F6060(void *, void *, void *);
extern u8 D_L01_001EAAC0_003F6060[];

/* One frame of a piece that collides as a single sphere at its pivot. On floor it bounces with
   half its speed, or, once the bounce is small, rolls and slows; off anything steeper it
   reflects. Always returns 0. */
s32 debris_ball_step_us(struct Moby *self) {
    DebrisInitView a;
    DebrisInitView b;
    DebrisInitView c;
    DebrisInitView d;
    f32 len;
    struct DebrisBallStepRecord *v;
    f32 dist;
    f32 half;
    s32 h;

    v = self->pvar;
    func_L01_003F63A8_003F6060(self);
    if (func_L01_003F68E8_003F6060(self) != 0) {
        vec_set_length_us(D_L01_001EAAC0_003F6060, D_L01_001EAAC0_003F6060, 1.0f);
        vec3_cross_us(&a, D_L01_001EAAC0_003F6060, v);
        func_L01_003F6CD0_003F6060(self, v->unk_10, &a);
        gravity_direction_us(&self->position, &b, 1);
        if (vec3_dot_us(&b, D_L01_001EAAC0_003F6060) > 0.7f) {
            dist = vec3_dot_us(v, D_L01_001EAAC0_003F6060);
            half = dist * 0.5f;
            if (fabs_asm(half) < 0.0333333351f) {
                half = 0.0f;
            }
            vec_set_length_us(&c, D_L01_001EAAC0_003F6060, dist + half);
            vec_sub_ab(v, v, &c);
            if (half == 0.0f) {
                len = vec_length_us(v);
                approach_float_us(&len, 0.0333333351f, 0.00194444449f);
                vec_set_length_us(v, v, len);
                vec3_cross_us(&d, v, D_L01_001EAAC0_003F6060);
                quaternion_from_axis_sine_us(&d, &d, (vec_length_us(&d) * -0.5f) / v->unk_2C);
                quat_nlerp_shortest_us(v->unk_10, v->unk_10, &d, 0.1f);
            }
            if (fabs_asm(dist) >= 0.0333333351f) {
                if (v->unk_5E != 255) {
                    h = moby_play_sound_us(v->unk_5E, 0, self);
                } else {
                    h = level_sound_play_us(8, 0, (s32)self);
                }
                if (h != -1) {
                    func_L01_004A75E0_003F6060(h, v->unk_20);
                }
            }
        } else {
            func_L01_0040C260_003F6060(v, v, D_L01_001EAAC0_003F6060);
        }
    }
    return 0;
}
/* localdecomp:end func_L01_003F6060 */
