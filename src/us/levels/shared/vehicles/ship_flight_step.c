#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_collision.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"
#include "common.h"

extern f32 angle_approach(void *, f32, void *, s32, f32, f32, f32);
extern f32 approach_eased_us(f32 *, void *, f32, f32, f32, f32);
#include "vu0.h"
#include "structs/globals_gameplay.h"
extern void vec_set_length_us(void *, void *, f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 vec3_dot_us(void *, void *);
extern f32 D_L01_001DECC8_003C64B8;
extern f32 D_L01_001DECD0_003C64B8;


/* localdecomp:start func_L01_003C64B8 */
extern f32 D_L01_001DECB4_003C64B8;
extern f32 D_L01_001DECBC_003C64B8;
extern f32 D_L01_001DECC0_003C64B8;
extern f32 D_L01_001DECC4_003C64B8;
extern f32 D_L01_001DECD4_003C64B8;
extern f32 D_L01_001DECD8_003C64B8;
extern f32 D_L01_001DECDC_003C64B8;
extern f32 D_L01_001DECE0_003C64B8;
extern f32 D_L01_001DECE4_003C64B8;
extern f32 D_L01_001DECE8_003C64B8;
extern f32 D_L01_001DECEC_003C64B8;
extern f32 D_L01_001DECF0_003C64B8;
extern f32 D_L01_001DECF4_003C64B8;
extern f32 D_L01_001DECF8_003C64B8;
extern f32 D_L01_001DECFC_003C64B8;
extern f32 D_L01_001DED00_003C64B8;
extern s32 D_L01_001DED14_003C64B8;
__asm__(".extern D_L01_001DECB4_003C64B8, 4");
__asm__(".extern D_L01_001DECBC_003C64B8, 4");
__asm__(".extern D_L01_001DECC0_003C64B8, 4");
__asm__(".extern D_L01_001DECC4_003C64B8, 4");
__asm__(".extern D_L01_001DECC8_003C64B8, 4");
__asm__(".extern D_L01_001DECD0_003C64B8, 4");
__asm__(".extern D_L01_001DECD4_003C64B8, 4");
__asm__(".extern D_L01_001DECD8_003C64B8, 4");
__asm__(".extern D_L01_001DECDC_003C64B8, 4");
__asm__(".extern D_L01_001DECE0_003C64B8, 4");
__asm__(".extern D_L01_001DECE4_003C64B8, 4");
__asm__(".extern D_L01_001DECE8_003C64B8, 4");
__asm__(".extern D_L01_001DECEC_003C64B8, 4");
__asm__(".extern D_L01_001DECF0_003C64B8, 4");
__asm__(".extern D_L01_001DECF4_003C64B8, 4");
__asm__(".extern D_L01_001DECF8_003C64B8, 4");
__asm__(".extern D_L01_001DECFC_003C64B8, 4");
__asm__(".extern D_L01_001DED00_003C64B8, 4");
__asm__(".extern D_L01_001DED14_003C64B8, 4");
extern f32 ship_path_distance_left(void *, struct TransportVars *, float);
extern f32 ship_path_advance(struct TransportVars *, struct MapPathTable *, s32 *, f32, f32);
extern void ship_path_point(struct TransportVars *, struct MapPathTable *, s32, u8 *, f32);
extern void func_L01_003C6400_003C64B8(struct Moby *, void *, vu0_v4, f32 *, f32 *);
extern struct MapPathTable *map_path_table_veldin_us[];
extern u8 *level_cuboids_l01_us;
extern f32 vec_length_xy_us(void *);
extern f32 angle_add_us(f32, f32);
extern f32 angle_between_us(f32, f32);

typedef struct {
    /* 0x000 */ u8 pad_00[0x6D0];
    /* 0x6D0 */ s32 unk_6D0;
} ShipFlightStepData;


/* Flies the ship one frame along its path. It is faster when the path runs the way the ship
   faces, slows to stop at the end, and eases roll, pitch and yaw, taking them from the
   destination cuboid near the end (state 3) and on the lead-in. Returns 0 while flying, 2 at the
   end once the rotation matches the cuboid's, and 1 at the end while still turning. */
s32 ship_flight_step_us(struct Moby *o, struct TransportVars *s) {
    vu0_v4 d;
    vu0_v4 pos;
    vu0_v4 tgt;
    vu0_v4 q;
    vu0_v4 d2;
    f32 unused;
    s32 idx;
    struct MapPathTable *path;
    struct ShipFlightStepCuboid *m;
    f32 k, t, t2, t3, v, frac, lim1, lim2, lim3, lim4, lim5, a, h;
    s32 r, clamped, off;
    ShipFlightStepData *e;

    e = (u8 *)s + s->unk_6BC * 4;
    off = e->unk_6D0 * 128;
    pos = o->position;
    path = map_path_table_veldin_us[s->spline_index];
    m = level_cuboids_l01_us + off;
    h = ship_path_distance_left(o, s, D_L01_001DECB4_003C64B8);
    t = s->spline_position;
    if (t < 0.0f) {
        vec_sub_ab(&d, &path->pts[0], &s->unk_140);
    } else {
        idx = (s32)t;
        if (idx == path->count - 1) {
            vec_sub_ab(&d, &s->unk_150, &path->pts[idx]);
        } else {
            vec_sub_ab(&d, &path->pts[idx + 1], &path->pts[idx]);
        }
    }
    vec_set_length_us(&d, &d, 1.0f);
    a = vec3_dot_us(&d, o->matrix);
    if (a <= 0.0f) {
        t3 = D_L01_001DECC8_003C64B8;
        a = D_L01_001DECC0_003C64B8;
    } else {
        a = a * D_L01_001DECBC_003C64B8;
        if (1.0f < a) {
            a = 1.0f;
        }
        k = D_L01_001DECC0_003C64B8 + (D_L01_001DECB4_003C64B8 - D_L01_001DECC0_003C64B8) * a;
        t3 = D_L01_001DECC8_003C64B8 + (D_L01_001DECC4_003C64B8 - D_L01_001DECC8_003C64B8) * a;
        a = k;
    }
    unused = 0.0f;
    r = 0;
    approach_eased_us(&unused, &s->dist, h, t3 * 0.000277777785f, t3 * 0.000277777785f, a * NTSC_FRAME_TIME);
    t2 = ship_path_advance(s, path, &idx, s->spline_position, s->dist);
    s->spline_position = t2;
    clamped = 0;
    if (!(idx < path->count - 1)) {
        idx = path->count - 1;
        clamped = 1;
    }
    frac = t2 - (f32)idx;
    if (clamped) {
        if (1.0f <= frac) {
            frac = 1.0f;
            r = 2;
            s->spline_position = t2 - s->dist / path->pts[idx].w;
        }
    }
    ship_path_point(s, path, idx, &o->position, frac);
    if (o->state == 3 && !(idx < path->count - D_L01_001DED14_003C64B8)) {
        func_L01_003C6400_003C64B8(o, s, pos, &tgt.x, &tgt.y);
        tgt.x = -tgt.x;
        tgt.y = -tgt.y;
        tgt.x = angle_add_us(tgt.x, m->unk_70.x);
        lim1 = D_L01_001DECE0_003C64B8 * DEG_TO_RAD(1.0f);
        if (lim1 < tgt.y) {
            tgt.y = lim1;
        } else if (tgt.y < -lim1) {
            tgt.y = -lim1;
        }
        tgt.y = angle_add_us(tgt.y, m->unk_70.y);
        tgt.z = m->unk_70.z;
    } else if ((s->unk_140.w > 0.0f && idx == -1) || (s->unk_140.w < 0.0f && idx == 0)) {
        func_L01_003C6400_003C64B8(o, s, pos, &tgt.x, &tgt.y);
        tgt.x = angle_add_us(tgt.x, m->unk_70.x);
        lim2 = D_L01_001DECE0_003C64B8 * DEG_TO_RAD(1.0f);
        if (lim2 < tgt.y) {
            tgt.y = lim2;
        } else if (tgt.y < -lim2) {
            tgt.y = -lim2;
        }
        tgt.y = angle_add_us(tgt.y, m->unk_70.y);
        tgt.z = o->rotation.z;
    } else {
        v = s->dist * D_L01_001DECD0_003C64B8;
        if (D_L01_001DECD4_003C64B8 < v) {
            v = D_L01_001DECD4_003C64B8;
        } else if (v < D_L01_001DECD8_003C64B8) {
            v = D_L01_001DECD8_003C64B8;
        }
        t3 = ship_path_advance(s, path, &idx, s->spline_position, v);
        idx = (s32)t3;
        ship_path_point(s, path, idx, (u8 *)&q, t3 - (f32)idx);
        vec_sub_ab(&d2, &q, &o->position);
        tgt.x = 0.0f;
        v = vec_length_xy_us(&d2);
        tgt.y = -fast_atan2_us(v, d2.z);
        lim3 = D_L01_001DECE0_003C64B8 * DEG_TO_RAD(1.0f);
        if (lim3 < tgt.y) {
            tgt.y = lim3;
        } else if (tgt.y < -lim3) {
            tgt.y = -lim3;
        }
        tgt.z = fast_atan2_us(d2.x, d2.y);
    }
#ifdef VERSION_KR
    angle_approach(&o->rotation.y, tgt.y, s->unk_134, 0, D_L01_001DECE4_003C64B8 * DEG_TO_RAD(1.0f) * 0.000277777785f,
                      D_L01_001DECE4_003C64B8 * DEG_TO_RAD(1.0f) * 0.000277777785f, D_L01_001DECE8_003C64B8 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
    angle_approach(&o->rotation.z, tgt.z, &s->goal_138, 0, D_L01_001DECEC_003C64B8 * DEG_TO_RAD(1.0f) * 0.000277777785f,
                      D_L01_001DECEC_003C64B8 * DEG_TO_RAD(1.0f) * 0.000277777785f, D_L01_001DECF0_003C64B8 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
#else
    lim4 = DEG_TO_RAD(1.0f);
    angle_approach(&o->rotation.y, tgt.y, s->unk_134, 0, D_L01_001DECE4_003C64B8 * lim4 * 0.000277777785f,
                      D_L01_001DECE4_003C64B8 * lim4 * 0.000277777785f, D_L01_001DECE8_003C64B8 * lim4 * NTSC_FRAME_TIME);
    angle_approach(&o->rotation.z, tgt.z, &s->goal_138, 0, D_L01_001DECEC_003C64B8 * lim4 * 0.000277777785f,
                      D_L01_001DECEC_003C64B8 * lim4 * 0.000277777785f, D_L01_001DECF0_003C64B8 * lim4 * NTSC_FRAME_TIME);
#endif
    tgt.x = angle_add_us(tgt.x, s->goal_138 * s->dist * D_L01_001DED00_003C64B8);
#ifdef VERSION_KR
    lim5 = D_L01_001DECF4_003C64B8 * DEG_TO_RAD(1.0f);
#else
    lim5 = D_L01_001DECF4_003C64B8 * lim4;
#endif
    if (lim5 < tgt.x) {
        tgt.x = lim5;
    } else if (tgt.x < -lim5) {
        tgt.x = -lim5;
    }
    angle_approach(&o->rotation, tgt.x, s->unk_130, 0, D_L01_001DECFC_003C64B8 * DEG_TO_RAD(1.0f) * 0.000277777785f,
                      D_L01_001DECFC_003C64B8 * DEG_TO_RAD(1.0f) * 0.000277777785f, D_L01_001DECF8_003C64B8 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
    tgt = m->unk_70;
    if (r == 2) {
        if (D_L01_001DECDC_003C64B8 < fabs_asm(angle_between_us(o->rotation.x, tgt.x))) {
            r = 1;
        } else if (D_L01_001DECDC_003C64B8 < fabs_asm(angle_between_us(o->rotation.y, tgt.y))) {
            r = 1;
        } else if (D_L01_001DECDC_003C64B8 < fabs_asm(angle_between_us(o->rotation.z, tgt.z))) {
            r = 1;
        }
    }
    return r;
}
/* localdecomp:end func_L01_003C64B8 */
