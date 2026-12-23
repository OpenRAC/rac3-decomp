#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L13_00379178 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_379178;
__asm__(".extern D_L13_001DDA80, 4");
__asm__(".extern D_L13_001DDA84, 4");
__asm__(".extern D_L13_001D6740, 4");
extern f32 D_L13_001DDA80;
extern f32 D_L13_001DDA84;
extern s32 D_L13_001D6740;
extern s32 D_L13_001D673C;
extern V4_379178 D_L13_001E8EA0;
extern u8 *D_L13_001E8E98[];
extern u8 *D_L13_0021C6E0[];
typedef struct {
    u8 pad0[0x80];
    f32 x80;
    f32 x84;
    u8 pad88[0x344 - 0x88];
    f32 x344;
    u8 pad348[0x368 - 0x348];
    s16 x368;
    u8 pad36A[0x25C0 - 0x36A];
    u8 *x25C0;
} H_379178;
extern H_379178 D_001A4BE0;
extern void func_0038CE20(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern u8 *func_00382348(void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038CF00(void *, void *);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038CEA8(void *);
extern f32 func_0038D0C8(f32);
extern void func_00382760(void *, f32, f32, f32);

/* Aim assist: picks a target near the aim line or close in front of the hero, keeping the
   previous one where it can, writes the aim yaw and pitch to it and returns it, or 0. Returns 0
   at once when the line from the hero to the aim origin is blocked. */
u8 *func_L13_00379178(u8 *weapon, V4_379178 *origin, f32 *yaw, f32 *pitch) {
    V4_379178 pos;
    V4_379178 *pp = &pos;
    V4_379178 dir;
    V4_379178 eye;
    u8 *passed_blockers[128];
    V4_379178 target_point;
    V4_379178 offset;
    V4_379178 u;
    V4_379178 w;
    u8 *vars;
    u8 *best;
    u8 *candidate;
    u8 *record;
    s32 i;
    s32 hits;
    s32 blocker_count;
    s32 state;
    s32 ok;
    f32 best_distance;
    f32 target_yaw;
    f32 target_pitch;
    f32 yaw_error;
    f32 dist;
    f32 f;
    f32 a;
    f32 g;

    best_distance = D_L13_001DDA84;
    *pp = *origin;
    vars = *(u8 **)(weapon + 0x68);
    best = 0;
    func_0038CE20(&dir, D_001A4BE0.x25C0 + 0xE0, 0.5f);
    vec_add_ba(&eye, D_001A4BE0.x25C0 + 0x10, &dir);
    if (func_003D3CB0(&eye, pp, 6, D_001A4BE0.x25C0, 0) != 0) {
        *pp = D_L13_001E8EA0;
        return 0;
    }
    blocker_count = 0;
    for (i = 0; (candidate = D_L13_0021C6E0[i]) != 0; i++) {
        V4_379178 *z = &D_L13_001E8EA0;

        state = candidate[0x20];
        if (state == 0xFE) {
            continue;
        }
        if (state == 0xFD) {
            continue;
        }
        if (*(s16 *)(candidate + 0xAA) == 0x1BC3 || *(s16 *)(candidate + 0xAA) == 0x189B || *(s16 *)(candidate + 0xAA) == 0x1D3E ||
            *(s16 *)(candidate + 0xAA) == 0x1A90) {
            continue;
        }
        target_point = *(V4_379178 *)(candidate + 0x10);
        record = func_00382348(candidate);
        if (record == 0 || record[0xE] == 3) {
            continue;
        }
        func_0038CE20(&offset, candidate + 0xE0, *(f32 *)(record + 0x10));
        vec_add_ab(&target_point, &target_point, &offset);
        if (candidate == 0 || *(u8 **)(candidate + 0x24) == 0 || (*(u8 **)(candidate + 0x24))[0x46] != 5) {
            continue;
        }
        ok = 0;
        target_yaw = func_0038D160(target_point.x - pp->x, target_point.y - pp->y);
        target_pitch = func_0038D160(func_0038CF38(pp, &target_point), target_point.z - pp->z);
        yaw_error = func_0038DBA0(*yaw, target_yaw);
        dist = func_0038CF00(pp, &target_point);
        if (D_L13_001D673C != 0 || D_001A4BE0.x368 != 0 || D_L13_001D6740 != 0) {
            if (dist < 2.5f) {
                f32 d0;
                vec_sub_ab(&u, candidate + 0x10, D_001A4BE0.x25C0 + 0x10);
                d0 = func_0038CE68(&u, D_001A4BE0.x25C0 + 0xE0);
                if (__builtin_fabsf(d0) < 2.0f) {
                    func_0038CE20(&w, D_001A4BE0.x25C0 + 0xE0, d0);
                    vec_sub_ab(&u, &u, &w);
                    f = func_0038CE68(&u, D_001A4BE0.x25C0 + 0xC0);
                    {
                        f32 d1 = func_0038CEA8(&u);
                        if (d1 != 0.0f && 1.5707964f - func_0038D0C8(f / d1) < 1.0471976f) {
                            ok = 1;
                        }
                    }
                }
            }
        } else if (dist < 2.5f) {
            u8 *c = D_001A4BE0.x25C0;
            a = func_0038D160(*(f32 *)(candidate + 0x10) - D_001A4BE0.x80, *(f32 *)(candidate + 0x14) - D_001A4BE0.x84);
            if (func_0038DBA0(*(f32 *)(c + 0xF8), a) < 1.0471976f && __builtin_fabsf(pp->z - target_point.z) < 2.0f) {
                ok = 1;
            }
        }
        if (ok != 0 && func_003D3CB0(pp, &target_point, 6, D_001A4BE0.x25C0, 0) == 0) {
            best = candidate;
            *pitch = -target_pitch;
            *yaw = target_yaw;
            break;
        }
        if (best_distance < dist && candidate != *(u8 **)(vars + 0x10)) {
            continue;
        }
        if (D_L13_001DDA84 < dist) {
            continue;
        }
        func_00382760(&offset, dist, *yaw, *pitch + D_001A4BE0.x344 * 0.5f);
        vec_add_ab(&offset, &offset, pp);
        a = func_0038D0C8(func_0038CF00(&offset, &target_point) / (dist + dist));
        a = a + a;
        if (D_L13_001DDA80 * 0.017453292f < a) {
            record = func_00382348(candidate);
            if (record != 0) {
                f = (f32)record[0xA];
                f = f * 0.125f;
                g = func_0038D0C8(f / dist);
                if (f < dist) {
                    a = a - g;
                    if (a < 0.0f) {
                        a = 0.0f;
                    }
                }
            }
        }
        if (a < D_L13_001DDA80 * 0.017453292f) {
            ok = 1;
            u = *pp;
            for (hits = 0; func_003D3CB0(&u, &target_point, 6, weapon, 0) != 0; ) {
                if (++hits >= 7) {
                    break;
                }
                record = D_L13_001E8E98[0];
                if (record != 0) {
                    if (*(s16 *)(record + 0xAA) == 0x1BC3 || *(s16 *)(record + 0xAA) == 0x189B || *(s16 *)(record + 0xAA) == 0x1D3E) {
                        passed_blockers[blocker_count++] = record;
                        *(s32 *)(record + 0x98) = 0;
                        if (blocker_count >= 0x80) {
                            break;
                        }
                        u = *z;
                        continue;
                    }
                    if (record == candidate) {
                        break;
                    }
                }
                ok = 0;
                break;
            }
            if (ok != 0) {
                *pitch = -target_pitch;
                best_distance = dist;
                if (yaw_error < 0.17453292f) {
                    *yaw = target_yaw;
                }
                best = candidate;
                if (candidate == *(u8 **)(vars + 0x10)) {
                    return best;
                }
            }
        }
    }
    {
        s32 k;
        for (k = 0; k < blocker_count; k++) {
            *(s32 *)(passed_blockers[k] + 0x98) = *(s32 *)(*(u8 **)(passed_blockers[k] + 0x24) + 0x10);
        }
    }
    return best;
}
/* localdecomp:end func_L13_00379178 */
