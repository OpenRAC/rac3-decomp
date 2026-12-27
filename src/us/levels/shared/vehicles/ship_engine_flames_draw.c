#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_vehicles_records.h"
#include "common.h"

typedef struct {
    /* 0x000 */ char unk_00[0xC8];
    /* 0x0C8 */ f32 timer;
    /* 0x0CC */ char p1[0x5F0];
    /* 0x6BC */ s32 index;
    /* 0x6C0 */ char p2[0x10];
    /* 0x6D0 */ s32 a[8];
    /* 0x6F0 */ s32 b[8];
    /* 0x710 */ s32 c[4];
    /* 0x720 */ s32 d[8];
} ShipEngineFlamesDrawShipDestinationVars;
#include "vu0.h"
#include "structs/vector.h"
#include "structs/hero.h"
#include "structs/vehicles_types.h"
extern void random_point_near_us(s32, unsigned long);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void vec_scale_us(f32 *, void *, f32);
extern s32 colour_lerp_us(s32, s32, f32);


/* localdecomp:start func_L01_003C7060 */
extern f32 ship_flight_top_speed_us;
__asm__(".extern D_L01_001DECB4, 4");
extern f32 D_L01_001DEDF0_003C7060;
__asm__(".extern D_L01_001DEDF0_003C7060, 4");
extern f32 ship_flame_view_range_us;
__asm__(".extern D_L01_001DEDF4, 4");
extern f32 ship_flame_thrust_low_us;
__asm__(".extern D_L01_001DEFA8, 4");
extern f32 ship_flame_thrust_high_us;
__asm__(".extern D_L01_001DEFAC, 4");
extern f32 ship_flame_front_length_start_us;
__asm__(".extern D_L01_001DEF80, 4");
extern f32 ship_flame_front_length_end_us;
__asm__(".extern D_L01_001DEF84, 4");
extern f32 ship_flame_front_width_start_us;
__asm__(".extern D_L01_001DEF88, 4");
extern f32 ship_flame_front_width_end_us;
__asm__(".extern D_L01_001DEF8C, 4");
extern f32 ship_flame_rear_length_start_us;
__asm__(".extern D_L01_001DEF98, 4");
extern f32 ship_flame_rear_length_end_us;
__asm__(".extern D_L01_001DEF9C, 4");
extern f32 ship_flame_rear_width_start_us;
__asm__(".extern D_L01_001DEFA0, 4");
extern f32 ship_flame_rear_width_end_us;
__asm__(".extern D_L01_001DEFA4, 4");
extern s32 ship_flame_spin_period_frames_us;
__asm__(".extern D_L01_001DEF74, 4");
extern s32 ship_flame_ring_period_frames_us;
__asm__(".extern D_L01_001DEF78, 4");
extern s32 ship_flame_ring_count_us;
__asm__(".extern D_L01_001DEF7C, 4");
extern s32 ship_flame_colour_start_us;
__asm__(".extern D_L01_001DEF90, 4");
extern s32 ship_flame_colour_end_us;
__asm__(".extern D_L01_001DEF94, 4");
extern s32 ship_flame_texture_l01_us;
__asm__(".extern D_L01_001DEF70, 4");
extern s32 D_L01_001DEDE0_003C7060;
__asm__(".extern D_L01_001DEDE0_003C7060, 4");
extern s32 ship_flame_view_centre;
__asm__(".extern D_L01_001DEDA0, 4");
extern s32 D_L01_001DBCE0_001DBCA0;
__asm__(".extern D_L01_001DBCE0_001DBCA0, 4");
extern s32 D_L01_001DFBC0_003C7060;
extern s32 D_L01_001DBCE0;
__asm__(".extern D_L01_001DBCE0, 16");
extern s32 rand_below_us(s32);
extern s32 sphere_frustum_classify_us(f32, void *);
extern void fx_ring_fan_us(void *, s32, s32, s32, s32, f32);
/* Draws four engine flames as animated ring fans when their point is in view. Their length grows
   with the ship's speed against its top speed; the first pair and the second pair use their own
   sizes. */
void ship_engine_flames_draw_us(struct ShipRecord2 *cam, struct ShipRecord *o) {
    vu0_v4 q;
    vu0_v4 m0[3];
    vu0_v4 m30;
    vu0_v4 m40[3];
    vu0_v4 m70;
    f32 k, ph, t, s, w;
    s32 i, j, n, col, al, lo;
    u8 ob;
    for (i = 0; i < 4; i++) {
        if (((ShipFlameVars *)o)->a[i] != 0) ((ShipFlameVars *)o)->a[i][8] = rand_below_us(0xFF);
        if (((ShipFlameVars *)o)->b[i] != 0) ((ShipFlameVars *)o)->b[i][8] = rand_below_us(0xFF);
    }
    k = o->unk_C8 / (ship_flight_top_speed_us * 0.0166666675f);
    vec_rotate_by_matrix_us(&q, &D_L01_001DEDE0_003C7060, &cam->unk_C0);
    vec_add_ab(&q, &q, &cam->unk_10);
    q.w = D_L01_001DEDF0_003C7060;
    if (sphere_frustum_classify_us(ship_flame_view_range_us, &q) != -1) {
        k = (k - ship_flame_thrust_low_us) / (ship_flame_thrust_high_us - ship_flame_thrust_low_us);
        D_L01_001DBCE0_001DBCA0 = D_L01_001DBCE0 | 1;
        if (1.0f < k) k = 1.0f;
        else if (k < 0.1f) k = 0.1f;
        ph = (f32)(D_L01_001DFBC0_003C7060 % ship_flame_spin_period_frames_us) / (f32)ship_flame_spin_period_frames_us;
        random_point_near_us(8, 0);
        random_point_near_us(0x47, 0x513F1);
        for (i = 0; i < 4; i++) {
            if (((ShipFlameVars *)o)->a[i] != 0) ((ShipFlameVars *)o)->a[i][8] = rand_below_us(0xFF);
            if (((ShipFlameVars *)o)->b[i] != 0) ((ShipFlameVars *)o)->b[i][8] = rand_below_us(0xFF);
            m0[0] = *(vu0_v4 *)&cam->unk_D0;
            m0[1] = *(vu0_v4 *)&cam->unk_E0;
            m0[2] = *(vu0_v4 *)&cam->unk_C0;
            vec_rotate_by_matrix_us(&m30, &((vu0_v4 *)&ship_flame_view_centre)[i], &cam->unk_C0);
            vec_add_ab(&m30, &m30, &cam->unk_10);
            for (j = 0; j < ship_flame_ring_count_us; j++) {
                n = ship_flame_ring_period_frames_us;
                t = (f32)((D_L01_001DFBC0_003C7060 + n / ship_flame_ring_count_us * j) % n) / (f32)n;
                ob = i & 1;
                if (ob) {
                    t += 0.5f;
                    if (1.0f < t) t -= 1.0f;
                }
                t = t * t;
                if (i < 2) {
                    w = (ship_flame_front_length_end_us - ship_flame_front_length_start_us) * t * k + ship_flame_front_length_start_us;
                    s = (ship_flame_front_width_end_us - ship_flame_front_width_start_us) * t + ship_flame_front_width_start_us;
                } else {
                    w = (ship_flame_rear_length_end_us - ship_flame_rear_length_start_us) * t * k + ship_flame_rear_length_start_us;
                    s = (ship_flame_rear_width_end_us - ship_flame_rear_width_start_us) * t + ship_flame_rear_width_start_us;
                }
                col = colour_lerp_us(ship_flame_colour_start_us, ship_flame_colour_end_us, t);
                lo = col & 0xFFFFFF;
                al = (s32)((f32)((u32)(col & 0xFF000000) >> 24) * k);
                col = lo | (al << 24);
                vec_scale_us(&m40[0], &m0[0], s);
                vec_scale_us(&m40[1], &m0[1], s);
                vec_scale_us(&m40[2], &m0[2], w);
                vec_sub_ab(&m70, &m30, &m40[2]);
                fx_ring_fan_us(m40, ship_flame_texture_l01_us, col, 4, 1, ph + t + (f32)(i & 1) * 0.5f);
            }
        }
    }
}
/* localdecomp:end func_L01_003C7060 */
