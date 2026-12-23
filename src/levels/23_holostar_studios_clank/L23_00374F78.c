#include "common.h"

/* localdecomp:start func_L23_00374F78 */
#include "vu0.h"
typedef struct {
    u8 pad0[0xA];
    u8 xA;
    u8 padB[0xE - 0xB];
    u8 xE;
    u8 padF;
    f32 x10;
} S_372D20r;

typedef struct {
    u8 pad0[0x10];
    void *x10;
    u8 pad14[0x46 - 0x14];
    u8 x46;
} S_372D20c;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 x20;
    u8 pad21[0x24 - 0x21];
    S_372D20c *x24;
    u8 pad28[0x68 - 0x28];
    void *x68;
    u8 pad6C[0x98 - 0x6C];
    void *x98;
    u8 pad9C[0xAA - 0x9C];
    s16 xAA;
    u8 padAC[0xC0 - 0xAC];
    vu0_v4 xC0;
    vu0_v4 xD0;
    vu0_v4 xE0;
    f32 xF0;
    f32 xF4;
    f32 xF8;
} S_372D20m;

__asm__(".extern D_L23_001DD794, 4");
__asm__(".extern D_L23_001DD790, 4");
extern u8 D_001A4BE0[];
extern f32 D_L23_001DD794;
extern f32 D_L23_001DD790;
extern s32 D_L23_001D673C;
extern s32 D_L23_001D6740;
extern S_372D20m *D_L23_0021C520[];
extern S_372D20m *D_L23_001E8798[];
extern vu0_v4 D_L23_001E87A0[];
extern void func_0038CE20(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern S_372D20r *func_00382348(void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038CF00(void *, void *);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038CEA8(void *);
extern f32 func_0038D0C8(f32);
extern void func_00382760(void *, f32, f32, f32);

/* from this repo's func_L36_00384358 (its twin) */
/* Auto-aim search: picks the damageable moby to aim at from a point, taking a very close one in
   front of the hero at once, otherwise the nearest one inside the aim cone with a clear line.
   Writes the aim angles to *yaw and *pitch and returns the target, or 0. */
S_372D20m *func_L23_00374F78(S_372D20m *shooter, vu0_v4 *from, f32 *yaw, f32 *pitch) {
    vu0_v4 origin;
    vu0_v4 off;
    vu0_v4 to;
    S_372D20m *hidden[0x80];
    vu0_v4 aim_point;
    vu0_v4 v240;
    vu0_v4 v250;
    vu0_v4 v260;
    f32 best_distance;
    void *x68;
    S_372D20m *target;
    S_372D20m *candidate;
    S_372D20m *blocker;
    S_372D20r *record;
    s32 hidden_count;
    s32 i;
    s32 j;
    s32 k;
    s32 ok;
    f32 yaw_to;
    f32 pitch_to;
    f32 yaw_difference;
    f32 distance;
    f32 d;
    f32 len;
    f32 aim_error;
    f32 radius;
    f32 c;
    vu0_v4 *origin_ptr;
    u8 *h1;
    u8 *h2;
    u8 *h3;
    u8 *h4;
    u8 *h5;

    origin_ptr = &origin;
    h1 = D_001A4BE0;
    *origin_ptr = *from;
    best_distance = D_L23_001DD794;
    x68 = shooter->x68;
    target = 0;
    func_0038CE20(&off, &(*(S_372D20m **)(h1 + 0x25C0))->xE0, 0.5f);
    vec_add_ba(&to, &(*(S_372D20m **)(h1 + 0x25C0))->pos, &off);
    if (func_003D3CB0(&to, origin_ptr, 6, *(S_372D20m **)(h1 + 0x25C0), 0) != 0) {
        *origin_ptr = D_L23_001E87A0[0];
        return 0;
    }
    hidden_count = 0;
    for (i = 0; (candidate = D_L23_0021C520[i]) != 0; i++) {
        vu0_v4 *hit = D_L23_001E87A0;

        if (candidate->x20 == 0xFE) {
            continue;
        }
        if (candidate->x20 == 0xFD) {
            continue;
        }
        if (candidate->xAA == 0x1BC3 || candidate->xAA == 0x189B || candidate->xAA == 0x1D3E || candidate->xAA == 0x1A90) {
            continue;
        }
        aim_point = candidate->pos;
        record = func_00382348(candidate);
        if (record == 0 || record->xE == 3) {
            continue;
        }
        func_0038CE20(&v240, &candidate->xE0, record->x10);
        vec_add_ab(&aim_point, &aim_point, &v240);
        if (candidate == 0 || candidate->x24 == 0 || candidate->x24->x46 != 5) {
            continue;
        }
        ok = 0;
        yaw_to = func_0038D160(aim_point.x - origin_ptr->x, aim_point.y - origin_ptr->y);
        pitch_to = func_0038D160(func_0038CF38(origin_ptr, &aim_point), aim_point.z - origin_ptr->z);
        yaw_difference = func_0038DBA0(*yaw, yaw_to);
        distance = func_0038CF00(origin_ptr, &aim_point);
        if (D_L23_001D673C != 0 || (h2 = D_001A4BE0, *(s16 *)(h2 + 0x368) != 0) || D_L23_001D6740 != 0) {
            if (distance < 2.5f) {
                h3 = D_001A4BE0;
                vec_sub_ab(&v250, &candidate->pos, &(*(S_372D20m **)(h3 + 0x25C0))->pos);
                d = func_0038CE68(&v250, &(*(S_372D20m **)(h3 + 0x25C0))->xE0);
                if (__builtin_fabsf(d) < 2.0f) {
                    func_0038CE20(&v260, &(*(S_372D20m **)(h3 + 0x25C0))->xE0, d);
                    vec_sub_ab(&v250, &v250, &v260);
                    radius = func_0038CE68(&v250, &(*(S_372D20m **)(h3 + 0x25C0))->xC0);
                    len = func_0038CEA8(&v250);
                    if (len != 0.0f) {
                        if (1.5707964f - func_0038D0C8(radius / len) < 1.0471976f) {
                            ok = 1;
                        }
                    }
                }
            }
        } else {
            if (distance < 2.5f) {
                if (func_0038DBA0((*(S_372D20m **)(h2 + 0x25C0))->xF8,
                                  func_0038D160(candidate->pos.x - *(f32 *)(h2 + 0x80),
                                                candidate->pos.y - *(f32 *)(h2 + 0x84))) < 1.0471976f) {
                    if (__builtin_fabsf(origin_ptr->z - aim_point.z) < 2.0f) {
                        ok = 1;
                    }
                }
            }
        }
        if (ok != 0 && (h4 = D_001A4BE0, func_003D3CB0(origin_ptr, &aim_point, 6, *(S_372D20m **)(h4 + 0x25C0), 0) == 0)) {
            *pitch = -pitch_to;
            target = candidate;
            *yaw = yaw_to;
            break;
        }
        if (best_distance < distance && candidate != ((S_372D20m **)x68)[4]) {
            continue;
        }
        if (D_L23_001DD794 < distance) {
            continue;
        }
        h5 = D_001A4BE0;
        func_00382760(&v240, distance, *yaw, *pitch + *(f32 *)(h5 + 0x344) * 0.5f);
        vec_add_ab(&v240, &v240, origin_ptr);
        aim_error = func_0038D0C8(func_0038CF00(&v240, &aim_point) / (distance + distance));
        aim_error = aim_error + aim_error;
        if (D_L23_001DD790 * 0.017453292f < aim_error) {
            record = func_00382348(candidate);
            if (record != 0) {
                radius = record->xA;
                radius *= 0.125f;
                c = func_0038D0C8(radius / distance);
                if (radius < distance) {
                    aim_error -= c;
                    if (aim_error < 0.0f) {
                        aim_error = 0.0f;
                    }
                }
            }
        }
        if (!(aim_error < D_L23_001DD790 * 0.017453292f)) {
            continue;
        }
        ok = 1;
        v250 = *origin_ptr;
        j = 0;
        while (func_003D3CB0(&v250, &aim_point, 6, shooter, 0) != 0 && ++j < 7) {
            blocker = D_L23_001E8798[0];
            if (blocker != 0) {
                if (blocker->xAA == 0x1BC3 || blocker->xAA == 0x189B || blocker->xAA == 0x1D3E) {
                    /* Turn off the blocker's collision so the line test can be retried past it;
                       it is restored after the loop. */
                    hidden[hidden_count++] = blocker;
                    blocker->x98 = 0;
                    if (hidden_count >= 0x80) {
                        break;
                    }
                    v250 = *hit;
                    continue;
                }
                if (blocker == candidate) {
                    break;
                }
            }
            ok = 0;
            break;
        }
        if (ok != 0) {
            *pitch = -pitch_to;
            best_distance = distance;
            if (yaw_difference < 0.17453292f) {
                *yaw = yaw_to;
            }
            target = candidate;
            if (candidate == ((S_372D20m **)x68)[4]) {
                return target;
            }
        }
    }
    for (k = 0; k < hidden_count; k++) {
        hidden[k]->x98 = hidden[k]->x24->x10;
    }
    return target;
}
/* localdecomp:end func_L23_00374F78 */
