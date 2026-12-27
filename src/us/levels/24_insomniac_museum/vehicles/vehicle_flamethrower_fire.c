#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "vu0.h"
extern vu0_q D_L24_001E8F60_0034EF08;
extern void vec_set_length_us(void *, void *, f32);
#include "vu0.h"
extern void vec_scale_us(f32 *, void *, f32);
#include "vu0.h"
#include "vu0.h"
extern f32 vec_distance_xy_us(void *, void *);
#include "vu0.h"
extern void moby_point_position_us(void *, s32, void *);
#include "vu0.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/insomniac_museum_records.h"

/* localdecomp:start func_L24_0034EF08 */
#include "vu0.h"
extern void moby_joint_matrix_us(void *, s32, void *);
extern s32 ball_damage_pushed(void *, void *, f32, s32, f32, f32, s32, s32, s32);
extern s32 damage_line_test(u8 *, void *, void *, void *, s32, s32, s32, f32, f32);
extern u8 *particle_spawn_tuned_puff_us(void *, void *, f32, u8);
extern void vec_jitter_us(f32 *, f32);
extern f32 rand_range_us(f32, f32);
extern u8 D_L24_001D66B0_0034EF08;
__asm__(".extern D_L24_001D66B0_0034EF08, 16");
__asm__(".extern D_L24_001DD4F4_0034EF08, 4");
__asm__(".extern D_L24_001DD504, 4");
__asm__(".extern D_L24_001DD508_0034EF08, 4");
__asm__(".extern D_L24_001DD50C_0034EF08, 4");
extern f32 D_L24_001DD4F4_0034EF08;
extern f32 museum_hover_flame_speed_us;
extern s32 D_L24_001DD508_0034EF08;
extern f32 D_L24_001DD50C_0034EF08;

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ f32 unk_0C;
} VehicleFlamethrowerFireData;


/* Fires the vehicle's short-range stream, probably a flamethrower: damages along the nozzle
   direction, adds an impact effect where the line hits, and emits particles with extra damage
   balls along the way. */
void vehicle_flamethrower_fire_us(void *o) {
    struct Moby *obj = o;
    u8 *s = obj->pvar;
    f32 m[16];
    f32 d[4];
    f32 p[4];
    f32 a[4];
    f32 b[4];
    f32 e[4];
    f32 c[4];
    f32 t[4];
    f32 len;
    f32 k;
    struct VehicleFlamethrowerFireRecord *q;
    VehicleFlamethrowerFireData *fx;
    s32 i;
    vu0_q acc;

    moby_joint_matrix_us(obj, 2, m);
    *(vu0_q *)d = *(vu0_q *)m;
    moby_point_position_us(obj, 2, p);
    vec_set_length_us(a, d, D_L24_001DD50C_0034EF08);
    len = D_L24_001DD50C_0034EF08;
    vec_set_length_us(b, d, museum_hover_flame_speed_us * 0.016666668f);
    vec_add_ba(b, b, s + 0x100);
    ball_damage_pushed(obj, p, 0.3f, 0x8110000, D_L24_001DD4F4_0034EF08, 1.0f, 9, 1, 0);
    vec_add_ab(e, a, p);
    ball_damage_pushed(obj, e, 0.6f, 0x8110000, D_L24_001DD4F4_0034EF08, 1.0f, 9, 1, 0);
    if (((s32 (*)(u8 *, void *, void *, s32, s32, s32, s32, f32, f32))damage_line_test)(obj, p, e, 0x8110000, 9, 1, 0, D_L24_001DD4F4_0034EF08, 1.0f) != 0) {
        *(vu0_q *)a = D_L24_001E8F60_0034EF08;
        len = vec_distance_xy_us(p, a);
        fx = particle_spawn_tuned_puff_us(a, &D_L24_001D66B0_0034EF08, 0.2f, 0);
        if (fx != 0) {
            fx->unk_0C *= 4.0f;
        }
    }
    vec_scale_us(c, b, 1.0f / (f32)D_L24_001DD508_0034EF08);
    for (i = 0; i < D_L24_001DD508_0034EF08; i++) {
        vec_jitter_us(p, (f32)i * 0.02f);
        q = particle_spawn_tuned_puff_us(p, b, len, i);
        if (q != 0) {
            q->unk_0A = (s32)(len / (museum_hover_flame_speed_us * 0.016666668f)) + 7;
            q->unk_3D = q->unk_0A;
        }
        {
            vu0_q tmp;
            __asm__("lqc2 %0, %1" : "=j"(tmp) : "m"(*(vu0_v4 *)c));
            __asm__("lqc2 %0, %1" : "=j"(acc) : "m"(*(vu0_v4 *)p));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(acc) : "j"(acc), "j"(tmp));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)p) : "j"(acc));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)t) : "j"(acc));
        }
        k = rand_range_us(0.1f, 0.9f);
        vec_scale_us(e, a, k);
        {
            vu0_q tmp;
            __asm__("lqc2 %0, %1" : "=j"(acc) : "m"(*(vu0_v4 *)e));
            __asm__("lqc2 %0, %1" : "=j"(tmp) : "m"(*(vu0_v4 *)p));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(acc) : "j"(acc), "j"(tmp));
            __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)e) : "j"(acc));
        }
        {
            f32 size = 0.3f;
            size *= k + 1.0f;
            ball_damage_pushed(obj, e, size, 0x8110000, D_L24_001DD4F4_0034EF08, 1.0f, 9, 1, 0);
        }
    }
}
/* localdecomp:end func_L24_0034EF08 */
