#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_003AC000 (src/levels/shared/L01_003A4970.c): the speed's step is
 * the target times 1/60 where PAL's is times 0.02, and the acceleration's factor 1/3600 (a 60 Hz
 * frame squared) where PAL's is 0.0004 */
/* localdecomp:start func_L01_003AA878 */
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4_003AB448;
typedef struct {
    s32 count;
    u8 pad4[12];
    Vec4_003AB448 pts[1];
} CarrierPath;
typedef struct { s32 count; u8 pad[12]; Vec4_003AB448 a[1]; Vec4_003AB448 b[1]; } CarrierPathPoints;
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
extern void fe_func_0038CF68(u8 *, Vec4 *, f32);
extern f32 fe_func_0038CE68(Vec4 *, u8 *);
extern f32 fe_func_0038D160(f32, f32);
extern f32 fe_func_0038DBA0(f32, f32);
extern f32 fe_func_0038DAB8(f32, f32);
extern void fe_func_003C41A0(void *, void *, f32, f32, f32, f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern f32 rider_carrier_path_speed(u8 *object, u8 *state, f32 value);
extern f32 spline_l01_advance(u8 *object, CarrierPath *path, s32 *index, f32 position, f32 distance);
extern void rider_carrier_path_point(u8 *object, CarrierPathPoints *points, s32 index, void *out, f32 t);
extern void func_L01_003AA7C0_003AA878(u8 *obj, s32 unused, Vec4 *a2, f32 *out1, f32 *out2);

typedef struct {
    u8 pad0[0xC80];
    s32 xC80[4];
    u8 padC90[0x10];
    s32 xCA0[4];
    u8 padCB0[0xD0C - 0xCB0];
    s32 xD0C;
} CarrierMoveState;
s32 rider_carrier_move(u8 *o, u8 *s) {
    extern f32 fe_func_0038CED8(void *);
    extern f32 fe_func_0038CF00(void *, void *);
    Vec4 dir;
    Vec4 pos;
    Vec4 rot;
    Vec4 tgt;
    Vec4 d2;
    f32 tmp;
    s32 seg;
    CarrierPath *path;
    u8 *t;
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

    path = (CarrierPath *)map_path_table_veldin_us[*(s32 *)(s + 0xD10)];
    t = D_L01_001E0180_003AA878 + (((CarrierMoveState *)s)->xC80[((CarrierMoveState *)s)->xD0C] << 7);
    pos.q = *(u128_t *)(o + 0x10);
    f = rider_carrier_path_speed(o, s, D_L01_001DE408_003AA878 * *(f32 *)(s + 0xC6C));
    if (*(f32 *)(s + 0xD14) < 0.0f) {
        vec_sub_ba(&dir, &path->pts[0], s + 0xD60);
    } else {
        seg = *(f32 *)(s + 0xD14);
        if (seg == path->count - 1) {
            vec_sub_ba(&dir, s + 0xD70, &path->pts[seg]);
        } else {
            vec_sub_ba(&dir, &path->pts[seg + 1], &path->pts[seg]);
        }
    }
    fe_func_0038CF68((u8 *)&dir, &dir, 1.0f);
    dot = fe_func_0038CE68(&dir, o + 0xC0);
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
     * the use that shapes allocation) and the sibling `shuttle_fly_path` (dead clamp of the call
     * result). The bound is arbitrary: 1.0f, 0.0f and -1.0f fail only because cse/gcse share the
     * constant with later code (k + 1.0f, tmp = 0.0f, -1.0f). */
    dot = (2.0f < dot) ? 2.0f : dot;
    k = *(f32 *)(s + 0xC6C);
    sp = sp * k;
    ac = ac * (((k + 1.0f) + k) * 0.33333334f);
    tmp = 0.0f;
    fe_func_003C41A0(&tmp, s + 0xD18, f, ac * 0.000277777785f, ac * 0.000277777785f, sp * 0.0166666675f);
    r = 0;
    u = spline_l01_advance(s, path, &seg, *(f32 *)(s + 0xD14), *(f32 *)(s + 0xD18));
    *(f32 *)(s + 0xD14) = u;
    end = 0;
    if (seg >= path->count - 1) {
        seg = path->count - 1;
        end = 1;
    }
    g = u;
    u = u - seg;
    if (end && 1.0f <= u) {
        if (o[0x20] == 5 && *(s32 *)(s + 0xC54) != 0) {
            if (fe_func_0038CF00(o + 0x10, &path->pts[0]) < D_L01_001DE404_003AA878) {
                *(f32 *)(s + 0xD14) = *(f32 *)(s + 0xD14) - (f32)(path->count - 1);
                *(u128_t *)(s + 0xD60) = *(u128_t *)&path->pts[0];
                *(f32 *)(s + 0xD6C) = -1.0f;
            } else {
                *(f32 *)(s + 0xD14) = *(f32 *)(s + 0xD14) - (f32)path->count;
                *(u128_t *)(s + 0xD60) = *(u128_t *)(o + 0x10);
                *(f32 *)(s + 0xD6C) = fe_func_0038CF00(o + 0x10, &path->pts[0]);
            }
            seg = *(f32 *)(s + 0xD14);
            u = *(f32 *)(s + 0xD14) - seg;
        } else {
            r = 2;
            u = 1.0f;
            *(f32 *)(s + 0xD14) = g - *(f32 *)(s + 0xD18) / path->pts[seg].v[3];
        }
    }
    rider_carrier_path_point(s, (CarrierPathPoints *)path, seg, o + 0x10, u);
    if (*(s32 *)(s + 0xC4C) != 0 && *(s16 *)(s + 0x44) == 1) {
        vec_sub_ba(&dir, s + 0x30, o + 0x10);
        func_L01_003AA7C0_003AA878(o, (s32)s, &pos, &rot.f[0], &rot.f[1]);
        rot.f[1] = fe_func_0038DAB8(rot.f[1], -fe_func_0038D160(fe_func_0038CED8(&dir), dir.f[2]));
        if (rider_carrier_pitch_limit_us * 0.017453292f < rot.f[1]) {
            rot.f[1] = rider_carrier_pitch_limit_us * 0.017453292f;
        } else if (rot.f[1] < -(rider_carrier_pitch_limit_us * 0.017453292f)) {
            rot.f[1] = -(rider_carrier_pitch_limit_us * 0.017453292f);
        }
        rot.f[2] = fe_func_0038D160(dir.f[0], dir.f[1]);
    } else {
        if (o[0x20] == 5 && *(s32 *)(s + 0xC58) != 0) {
            func_L01_003AA7C0_003AA878(o, (s32)s, &pos, &rot.f[0], &rot.f[1]);
            rot.f[0] = fe_func_0038DAB8(rot.f[0], *(f32 *)(t + 0x70));
            if (rider_carrier_pitch_limit_us * 0.017453292f < rot.f[1]) {
                rot.f[1] = rider_carrier_pitch_limit_us * 0.017453292f;
            } else if (rot.f[1] < -(rider_carrier_pitch_limit_us * 0.017453292f)) {
                rot.f[1] = -(rider_carrier_pitch_limit_us * 0.017453292f);
            }
            rot.f[1] = fe_func_0038DAB8(rot.f[1], *(f32 *)(t + 0x74));
            rot.f[2] = *(f32 *)(o + 0xF8);
        } else if (o[0x20] != 5 && seg >= path->count - ((CarrierMoveState *)s)->xCA0[((CarrierMoveState *)s)->xD0C]) {
            func_L01_003AA7C0_003AA878(o, (s32)s, &pos, &rot.f[0], &rot.f[1]);
            rot.f[0] = -rot.f[0];
            rot.f[1] = -rot.f[1];
            rot.f[0] = fe_func_0038DAB8(rot.f[0], *(f32 *)(t + 0x70));
            if (rider_carrier_pitch_limit_us * 0.017453292f < rot.f[1]) {
                rot.f[1] = rider_carrier_pitch_limit_us * 0.017453292f;
            } else if (rot.f[1] < -(rider_carrier_pitch_limit_us * 0.017453292f)) {
                rot.f[1] = -(rider_carrier_pitch_limit_us * 0.017453292f);
            }
            rot.f[1] = fe_func_0038DAB8(rot.f[1], *(f32 *)(t + 0x74));
            rot.f[2] = *(f32 *)(t + 0x78);
        } else if (((0.0f < *(f32 *)(s + 0xD6C) && seg == -1) || (*(f32 *)(s + 0xD6C) < 0.0f && seg == 0)) && !(o[0x20] == 5 && *(s32 *)(s + 0xC70) == -1 && seg == -1)) {
            func_L01_003AA7C0_003AA878(o, (s32)s, &pos, &rot.f[0], &rot.f[1]);
            rot.f[0] = fe_func_0038DAB8(rot.f[0], *(f32 *)(t + 0x70));
            if (rider_carrier_pitch_limit_us * 0.017453292f < rot.f[1]) {
                rot.f[1] = rider_carrier_pitch_limit_us * 0.017453292f;
            } else if (rot.f[1] < -(rider_carrier_pitch_limit_us * 0.017453292f)) {
                rot.f[1] = -(rider_carrier_pitch_limit_us * 0.017453292f);
            }
            rot.f[1] = fe_func_0038DAB8(rot.f[1], *(f32 *)(t + 0x74));
            rot.f[2] = *(f32 *)(o + 0xF8);
        } else {
            lim = *(f32 *)(s + 0xD18) * D_L01_001DE420_003AA878;
            if (rider_carrier_look_ahead_max_us < lim) {
                lim = rider_carrier_look_ahead_max_us;
            } else if (lim < rider_carrier_look_ahead_min_us) {
                lim = rider_carrier_look_ahead_min_us;
            }
            h = spline_l01_advance(s, path, &seg, *(f32 *)(s + 0xD14), lim);
            seg = h;
            rider_carrier_path_point(s, (CarrierPathPoints *)path, seg, &tgt, h - seg);
            vec_sub_ab(&d2, &tgt, o + 0x10);
            rot.f[0] = 0.0f;
            rot.f[1] = -fe_func_0038D160(fe_func_0038CED8(&d2), d2.f[2]);
            if (rider_carrier_pitch_limit_us * 0.017453292f < rot.f[1]) {
                rot.f[1] = rider_carrier_pitch_limit_us * 0.017453292f;
            } else if (rot.f[1] < -(rider_carrier_pitch_limit_us * 0.017453292f)) {
                rot.f[1] = -(rider_carrier_pitch_limit_us * 0.017453292f);
            }
            rot.f[2] = fe_func_0038D160(d2.f[0], d2.f[1]);
        }
    }
    angle_approach(o + 0xF4, rot.f[1], s + 0xD54, rider_carrier_pitch_accel_us * 0.017453292f * 0.000277777785f,
                      rider_carrier_pitch_accel_us * 0.017453292f * 0.000277777785f, rider_carrier_pitch_speed_us * 0.017453292f * 0.0166666675f, 0);
    angle_approach(o + 0xF8, rot.f[2], s + 0xD58, D_L01_001DE43C_003AA878 * 0.017453292f * 0.000277777785f,
                      D_L01_001DE43C_003AA878 * 0.017453292f * 0.000277777785f, D_L01_001DE440_003AA878 * 0.017453292f * 0.0166666675f, 0);
    rot.f[0] = fe_func_0038DAB8(rot.f[0], *(f32 *)(s + 0xD58) * *(f32 *)(s + 0xD18) * D_L01_001DE450_003AA878);
    if (D_L01_001DE444_003AA878 * 0.017453292f < rot.f[0]) {
        rot.f[0] = D_L01_001DE444_003AA878 * 0.017453292f;
    } else if (rot.f[0] < -(D_L01_001DE444_003AA878 * 0.017453292f)) {
        rot.f[0] = -(D_L01_001DE444_003AA878 * 0.017453292f);
    }
    angle_approach(o + 0xF0, rot.f[0], s + 0xD50, D_L01_001DE44C_003AA878 * 0.017453292f * 0.000277777785f,
                      D_L01_001DE44C_003AA878 * 0.017453292f * 0.000277777785f, D_L01_001DE448_003AA878 * 0.017453292f * 0.0166666675f, 0);
    rot.q = *(u128_t *)(t + 0x70);
    if (r == 2) {
        if (rider_carrier_aim_tolerance_us < fabs_asm(fe_func_0038DBA0(*(f32 *)(o + 0xF0), rot.f[0]))
            || rider_carrier_aim_tolerance_us < fabs_asm(fe_func_0038DBA0(*(f32 *)(o + 0xF4), rot.f[1]))
            || rider_carrier_aim_tolerance_us < fabs_asm(fe_func_0038DBA0(*(f32 *)(o + 0xF8), rot.f[2]))) {
            r = 1;
        }
    }
    return r;
}
/* localdecomp:end func_L01_003AA878 */
