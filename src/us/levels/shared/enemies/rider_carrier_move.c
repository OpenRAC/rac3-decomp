#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "structs/shared_enemies_records.h"
#include "structs/effects_types.h"
#include "structs/enemies_types.h"
#include "structs/hero_types.h"

/*
 * NTSC-U version of `rider_carrier_move` in src/levels/shared/enemies/tyhrranoid_saucer_update.c:
 * the speed's step is the target times 1/60 where PAL's is times 0.02, and the acceleration's
 * factor 1/3600 (a 60 Hz frame squared) where PAL's is 0.0004.
 */
/* localdecomp:start func_L01_003AA878 */
#include "vu0.h"
extern u8 *map_path_table_veldin_us[];
extern u8 *D_L01_001E0180_003AA878;
extern f32 D_L01_001DE404_003AA878 __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE404_003AA878, 4");
__asm__(".extern D_L01_001DE408_003AA878, 4");
extern f32 D_L01_001DE408_003AA878;
__asm__(".extern D_L01_001DE410_003AA878, 4");
extern f32 D_L01_001DE410_003AA878;
__asm__(".extern D_L01_001DE414, 4");
extern f32 rider_carrier_turn_speed_us;
__asm__(".extern D_L01_001DE418_003AA878, 4");
extern f32 D_L01_001DE418_003AA878;
__asm__(".extern D_L01_001DE41C_003AA878, 4");
extern f32 D_L01_001DE41C_003AA878;
__asm__(".extern D_L01_001DE420_003AA878, 4");
extern f32 D_L01_001DE420_003AA878;
__asm__(".extern D_L01_001DE424, 4");
extern f32 rider_carrier_look_ahead_max_us;
__asm__(".extern D_L01_001DE428, 4");
extern f32 rider_carrier_look_ahead_min_us;
__asm__(".extern D_L01_001DE42C, 4");
extern f32 rider_carrier_aim_tolerance_us;
__asm__(".extern D_L01_001DE430, 4");
extern f32 rider_carrier_pitch_limit_us;
__asm__(".extern D_L01_001DE434, 4");
extern f32 rider_carrier_pitch_accel_us;
__asm__(".extern D_L01_001DE438, 4");
extern f32 rider_carrier_pitch_speed_us;
__asm__(".extern D_L01_001DE43C_003AA878, 4");
extern f32 D_L01_001DE43C_003AA878;
__asm__(".extern D_L01_001DE440_003AA878, 4");
extern f32 D_L01_001DE440_003AA878;
__asm__(".extern D_L01_001DE444_003AA878, 4");
extern f32 D_L01_001DE444_003AA878;
__asm__(".extern D_L01_001DE448_003AA878, 4");
extern f32 D_L01_001DE448_003AA878;
__asm__(".extern D_L01_001DE44C_003AA878, 4");
extern f32 D_L01_001DE44C_003AA878;
__asm__(".extern D_L01_001DE450_003AA878, 4");
extern f32 D_L01_001DE450_003AA878;
extern void vec_set_length_us(u8 *, GatlingVec4 *, f32);
extern f32 fe_func_0038CE68(GatlingVec4 *, u8 *);
extern f32 fe_func_0038D160(f32, f32);
extern f32 angle_between_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern void approach_eased_us(void *, void *, f32, f32, f32, f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern f32 rider_carrier_path_speed(struct Moby *object, struct RiderCarrierVars *state, f32 value);
extern f32 spline_l01_advance(struct RiderCarrierVars *object, CarrierPath *path, s32 *index, f32 position, f32 distance);
extern void rider_carrier_path_point(struct RiderCarrierVars *object, CarrierPathPoints *points, s32 index, void *out, f32 t);
extern void func_L01_003AA7C0_003AA878(struct Moby *obj, s32 unused, GatlingVec4 *a2, f32 *out1, f32 *out2);

/* Moves the carrier along its path with eased speed and steers its rotation. Returns 0 while on
   the way, 1 at the end but not yet turned to match the waypoint cuboid, and 2 once arrived and
   aligned. */
s32 rider_carrier_move_us(struct Moby *o, struct RiderCarrierVars *s) {
    extern f32 vec_length_xy_us(void *);
    extern f32 vec_distance_us(void *, void *);
    GatlingVec4 dir;
    GatlingVec4 pos;
    GatlingVec4 rot;
    GatlingVec4 tgt;
    GatlingVec4 d2;
    f32 tmp;
    s32 seg;
    CarrierPath *path;
    struct RiderCarrierCuboid *t;
    f32 f;
    f32 g;
    f32 h;
    f32 dot;
    f32 lim;
    f32 sp;
    f32 ac;
    f32 k;
    f32 u;
    s32 r;
    s32 end;

    path = (CarrierPath *)map_path_table_veldin_us[s->path_index];
    t = D_L01_001E0180_003AA878 + (((CarrierMoveState *)s)->unk_C80[s->x_d0_c] << 7);
    pos.q = *(vu0_q *)&o->position;
    f = rider_carrier_path_speed(o, s, D_L01_001DE408_003AA878 * s->scale2);
    if (s->seg < 0.0f) {
        vec_sub_ba(&dir, &path->pts[0], &s->unk_D60);
    } else {
        seg = s->seg;
        if (seg == path->count - 1) {
            vec_sub_ba(&dir, &s->unk_D70, &path->pts[seg]);
        } else {
            vec_sub_ba(&dir, &path->pts[seg + 1], &path->pts[seg]);
        }
    }
    vec_set_length_us((u8 *)&dir, &dir, 1.0f);
    dot = fe_func_0038CE68(&dir, o->matrix);
    if (dot <= 0.0f) {
        sp = rider_carrier_turn_speed_us;
        ac = D_L01_001DE41C_003AA878;
    } else {
        dot = dot * D_L01_001DE410_003AA878;
        if (1.0f < dot) {
            dot = 1.0f;
        }
        sp = rider_carrier_turn_speed_us + (D_L01_001DE408_003AA878 - rider_carrier_turn_speed_us) * dot;
        ac = D_L01_001DE41C_003AA878 + (D_L01_001DE418_003AA878 - D_L01_001DE41C_003AA878) * dot;
    }
    /* Dead clamp: dot is not read again, so flow deletes both stores, jump2 the empty branch and
     * flow2 the compare (all after register allocation). Until then the compare keeps dot live
     * across the dot <= 0 arm, so dot conflicts with sp there and global.c gives sp $f5 (retail);
     * without it sp shares dot's $f4. Its two extra insns also lengthen path's life, which puts
     * the C54 arm's path + 0x10 ahead of path in priority (retail's $s1/$s2). No live form gives
     * either: retail reads $f4 nowhere after this point, and with the default loaded before the
     * test cse1 reuses it for the else arm's `rider_carrier_turn_speed_us` (retail reloads it). Precedents: rac2
     * src/pal/levels/06_notak/L06_00405FA8-hz.c (velocity[2] = 0.0f, a dead store giving a value
     * the use that shapes allocation) and the sibling `shuttle_fly_path_us` (dead clamp of the call
     * result). The bound is arbitrary: 1.0f, 0.0f and -1.0f fail only because cse/gcse share the
     * constant with later code (k + 1.0f, tmp = 0.0f, -1.0f). */
    if (2.0f < dot) {
        dot = 2.0f;
    } else {
        dot = dot;
    }
    k = s->scale2;
    sp = sp * k;
    ac = ac * (((k + 1.0f) + k) * 0.33333334f);
    tmp = 0.0f;
    approach_eased_us(&tmp, &s->distance, f, ac * 0.000277777785f, ac * 0.000277777785f, sp * NTSC_FRAME_TIME);
    r = 0;
    u = spline_l01_advance(s, path, &seg, s->seg, s->distance);
    s->seg = u;
    end = 0;
    if (seg >= path->count - 1) {
        seg = path->count - 1;
        end = 1;
    }
    g = u;
    u = u - seg;
    if (end && 1.0f <= u) {
        if (o->state == 5 && s->unk_C54 != 0) {
            if (vec_distance_us(&o->position, &path->pts[0]) < D_L01_001DE404_003AA878) {
                s->seg = s->seg - (f32)(path->count - 1);
                *(vu0_q *)&s->unk_D60 = *(vu0_q *)&path->pts[0];
                s->unk_D60.w = -1.0f;
            } else {
                s->seg = s->seg - (f32)path->count;
                s->unk_D60 = o->position;
                s->unk_D60.w = vec_distance_us(&o->position, &path->pts[0]);
            }
            seg = s->seg;
            u = s->seg - seg;
        } else {
            r = 2;
            u = 1.0f;
            s->seg = g - s->distance / path->pts[seg].v[3];
        }
    }
    rider_carrier_path_point(s, (CarrierPathPoints *)path, seg, &o->position, u);
    if (s->unk_C4C != 0 && s->target_info.valid == 1) {
        vec_sub_ba(&dir, &s->target_info.position, &o->position);
        func_L01_003AA7C0_003AA878(o, (s32)s, &pos, &rot.f[0], &rot.f[1]);
        rot.f[1] = angle_add_us(rot.f[1], -fe_func_0038D160(vec_length_xy_us(&dir), dir.f[2]));
        if (rider_carrier_pitch_limit_us * DEG_TO_RAD(1.0f) < rot.f[1]) {
            rot.f[1] = rider_carrier_pitch_limit_us * DEG_TO_RAD(1.0f);
        } else if (rot.f[1] < -(rider_carrier_pitch_limit_us * DEG_TO_RAD(1.0f))) {
            rot.f[1] = -(rider_carrier_pitch_limit_us * DEG_TO_RAD(1.0f));
        }
        rot.f[2] = fe_func_0038D160(dir.f[0], dir.f[1]);
    } else {
        if (o->state == 5 && s->unk_C58 != 0) {
            func_L01_003AA7C0_003AA878(o, (s32)s, &pos, &rot.f[0], &rot.f[1]);
            rot.f[0] = angle_add_us(rot.f[0], t->angles.x);
            if (rider_carrier_pitch_limit_us * DEG_TO_RAD(1.0f) < rot.f[1]) {
                rot.f[1] = rider_carrier_pitch_limit_us * DEG_TO_RAD(1.0f);
            } else if (rot.f[1] < -(rider_carrier_pitch_limit_us * DEG_TO_RAD(1.0f))) {
                rot.f[1] = -(rider_carrier_pitch_limit_us * DEG_TO_RAD(1.0f));
            }
            rot.f[1] = angle_add_us(rot.f[1], t->angles.y);
            rot.f[2] = o->rotation.z;
        } else if (o->state != 5 && seg >= path->count - ((CarrierMoveState *)s)->unk_CA0[s->x_d0_c]) {
            func_L01_003AA7C0_003AA878(o, (s32)s, &pos, &rot.f[0], &rot.f[1]);
            rot.f[0] = -rot.f[0];
            rot.f[1] = -rot.f[1];
            rot.f[0] = angle_add_us(rot.f[0], t->angles.x);
            if (rider_carrier_pitch_limit_us * DEG_TO_RAD(1.0f) < rot.f[1]) {
                rot.f[1] = rider_carrier_pitch_limit_us * DEG_TO_RAD(1.0f);
            } else if (rot.f[1] < -(rider_carrier_pitch_limit_us * DEG_TO_RAD(1.0f))) {
                rot.f[1] = -(rider_carrier_pitch_limit_us * DEG_TO_RAD(1.0f));
            }
            rot.f[1] = angle_add_us(rot.f[1], t->angles.y);
            rot.f[2] = t->angles.z;
        } else if (((0.0f < s->unk_D60.w && seg == -1) || (s->unk_D60.w < 0.0f && seg == 0)) && !(o->state == 5 && s->path == -1 && seg == -1)) {
            func_L01_003AA7C0_003AA878(o, (s32)s, &pos, &rot.f[0], &rot.f[1]);
            rot.f[0] = angle_add_us(rot.f[0], t->angles.x);
            if (rider_carrier_pitch_limit_us * DEG_TO_RAD(1.0f) < rot.f[1]) {
                rot.f[1] = rider_carrier_pitch_limit_us * DEG_TO_RAD(1.0f);
            } else if (rot.f[1] < -(rider_carrier_pitch_limit_us * DEG_TO_RAD(1.0f))) {
                rot.f[1] = -(rider_carrier_pitch_limit_us * DEG_TO_RAD(1.0f));
            }
            rot.f[1] = angle_add_us(rot.f[1], t->angles.y);
            rot.f[2] = o->rotation.z;
        } else {
            lim = s->distance * D_L01_001DE420_003AA878;
            if (rider_carrier_look_ahead_max_us < lim) {
                lim = rider_carrier_look_ahead_max_us;
            } else if (lim < rider_carrier_look_ahead_min_us) {
                lim = rider_carrier_look_ahead_min_us;
            }
            h = spline_l01_advance(s, path, &seg, s->seg, lim);
            seg = h;
            rider_carrier_path_point(s, (CarrierPathPoints *)path, seg, &tgt, h - seg);
            vec_sub_ab(&d2, &tgt, &o->position);
            rot.f[0] = 0.0f;
            rot.f[1] = -fe_func_0038D160(vec_length_xy_us(&d2), d2.f[2]);
            if (rider_carrier_pitch_limit_us * DEG_TO_RAD(1.0f) < rot.f[1]) {
                rot.f[1] = rider_carrier_pitch_limit_us * DEG_TO_RAD(1.0f);
            } else if (rot.f[1] < -(rider_carrier_pitch_limit_us * DEG_TO_RAD(1.0f))) {
                rot.f[1] = -(rider_carrier_pitch_limit_us * DEG_TO_RAD(1.0f));
            }
            rot.f[2] = fe_func_0038D160(d2.f[0], d2.f[1]);
        }
    }
    angle_approach(&o->rotation.y, rot.f[1], &s->goal.y, rider_carrier_pitch_accel_us * DEG_TO_RAD(1.0f) * 0.000277777785f,
                      rider_carrier_pitch_accel_us * DEG_TO_RAD(1.0f) * 0.000277777785f, rider_carrier_pitch_speed_us * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME, 0);
    angle_approach(&o->rotation.z, rot.f[2], &s->goal.z, D_L01_001DE43C_003AA878 * DEG_TO_RAD(1.0f) * 0.000277777785f,
                      D_L01_001DE43C_003AA878 * DEG_TO_RAD(1.0f) * 0.000277777785f, D_L01_001DE440_003AA878 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME, 0);
    rot.f[0] = angle_add_us(rot.f[0], s->goal.z * s->distance * D_L01_001DE450_003AA878);
    if (D_L01_001DE444_003AA878 * DEG_TO_RAD(1.0f) < rot.f[0]) {
        rot.f[0] = D_L01_001DE444_003AA878 * DEG_TO_RAD(1.0f);
    } else if (rot.f[0] < -(D_L01_001DE444_003AA878 * DEG_TO_RAD(1.0f))) {
        rot.f[0] = -(D_L01_001DE444_003AA878 * DEG_TO_RAD(1.0f));
    }
    angle_approach(&o->rotation, rot.f[0], &s->goal, D_L01_001DE44C_003AA878 * DEG_TO_RAD(1.0f) * 0.000277777785f,
                      D_L01_001DE44C_003AA878 * DEG_TO_RAD(1.0f) * 0.000277777785f, D_L01_001DE448_003AA878 * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME, 0);
    rot.q = *(vu0_q *)&t->angles;
    if (r == 2) {
        if (rider_carrier_aim_tolerance_us < fabs_asm(angle_between_us(o->rotation.x, rot.f[0]))
            || rider_carrier_aim_tolerance_us < fabs_asm(angle_between_us(o->rotation.y, rot.f[1]))
            || rider_carrier_aim_tolerance_us < fabs_asm(angle_between_us(o->rotation.z, rot.f[2]))) {
            r = 1;
        }
    }
    return r;
}
/* localdecomp:end func_L01_003AA878 */
