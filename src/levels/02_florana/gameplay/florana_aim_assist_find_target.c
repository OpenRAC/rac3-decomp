#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L02_0037A910 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_37A910;
__asm__(".extern D_L02_001DD530, 4");
__asm__(".extern D_L02_001DD534, 4");
__asm__(".extern D_L02_001D6740, 4");
extern f32 D_L02_001DD530;
extern f32 D_L02_001DD534;
extern s32 D_L02_001D6740;
extern s32 D_L02_001D673C;
extern V4_37A910 D_L02_001E8060;
extern u8 *D_L02_001E8058[];
extern u8 *D_L02_0021B8A0[];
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
} H_37A910;
extern H_37A910 D_001A4BE0;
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

/* Aim assist: searches the level's targetable mobys for the one to aim at from `from`, inside a
   cone around the given yaw and pitch (or close in front of the hero) with a clear line of fire.
   Writes the yaw and pitch to it and returns it, or returns 0. */
u8 *func_L02_0037A910(u8 *shooter, V4_37A910 *from, f32 *yaw, f32 *pitch) {
    V4_37A910 pos;
    V4_37A910 *pp = &pos;
    V4_37A910 dir;
    V4_37A910 eye;
    u8 *skipped[128];
    V4_37A910 aim_point;
    V4_37A910 o;
    V4_37A910 u;
    V4_37A910 w;
    u8 *pvars;
    u8 *best;
    u8 *candidate;
    u8 *record;
    s32 i;
    s32 tries;
    s32 skipped_count;
    s32 state;
    s32 aimable;
    f32 best_distance;
    f32 candidate_yaw;
    f32 candidate_pitch;
    f32 yaw_error;
    f32 distance;
    f32 f;
    f32 a;
    f32 g;

    best_distance = D_L02_001DD534;
    *pp = *from;
    pvars = *(u8 **)(shooter + 0x68);
    best = 0;
    func_0038CE20(&dir, D_001A4BE0.x25C0 + 0xE0, 0.5f);
    vec_add_ba(&eye, D_001A4BE0.x25C0 + 0x10, &dir);
    if (func_003D3CB0(&eye, pp, 6, D_001A4BE0.x25C0, 0) != 0) {
        *pp = D_L02_001E8060;
        return 0;
    }
    skipped_count = 0;
    for (i = 0; (candidate = D_L02_0021B8A0[i]) != 0; i++) {
        V4_37A910 *z = &D_L02_001E8060;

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
        aim_point = *(V4_37A910 *)(candidate + 0x10);
        record = func_00382348(candidate);
        if (record == 0 || record[0xE] == 3) {
            continue;
        }
        func_0038CE20(&o, candidate + 0xE0, *(f32 *)(record + 0x10));
        vec_add_ab(&aim_point, &aim_point, &o);
        if (candidate == 0 || *(u8 **)(candidate + 0x24) == 0 || (*(u8 **)(candidate + 0x24))[0x46] != 5) {
            continue;
        }
        aimable = 0;
        candidate_yaw = func_0038D160(aim_point.x - pp->x, aim_point.y - pp->y);
        candidate_pitch = func_0038D160(func_0038CF38(pp, &aim_point), aim_point.z - pp->z);
        yaw_error = func_0038DBA0(*yaw, candidate_yaw);
        distance = func_0038CF00(pp, &aim_point);
        if (D_L02_001D673C != 0 || D_001A4BE0.x368 != 0 || D_L02_001D6740 != 0) {
            if (distance < 2.5f) {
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
                            aimable = 1;
                        }
                    }
                }
            }
        } else if (distance < 2.5f) {
            u8 *c = D_001A4BE0.x25C0;
            a = func_0038D160(*(f32 *)(candidate + 0x10) - D_001A4BE0.x80, *(f32 *)(candidate + 0x14) - D_001A4BE0.x84);
            if (func_0038DBA0(*(f32 *)(c + 0xF8), a) < 1.0471976f && __builtin_fabsf(pp->z - aim_point.z) < 2.0f) {
                aimable = 1;
            }
        }
        if (aimable != 0 && func_003D3CB0(pp, &aim_point, 6, D_001A4BE0.x25C0, 0) == 0) {
            best = candidate;
            *pitch = -candidate_pitch;
            *yaw = candidate_yaw;
            break;
        }
        if (best_distance < distance && candidate != *(u8 **)(pvars + 0x10)) {
            continue;
        }
        if (D_L02_001DD534 < distance) {
            continue;
        }
        func_00382760(&o, distance, *yaw, *pitch + D_001A4BE0.x344 * 0.5f);
        vec_add_ab(&o, &o, pp);
        a = func_0038D0C8(func_0038CF00(&o, &aim_point) / (distance + distance));
        a = a + a;
        if (D_L02_001DD530 * 0.017453292f < a) {
            record = func_00382348(candidate);
            if (record != 0) {
                f = (f32)record[0xA];
                f = f * 0.125f;
                g = func_0038D0C8(f / distance);
                if (f < distance) {
                    a = a - g;
                    if (a < 0.0f) {
                        a = 0.0f;
                    }
                }
            }
        }
        if (a < D_L02_001DD530 * 0.017453292f) {
            aimable = 1;
            u = *pp;
            for (tries = 0; func_003D3CB0(&u, &aim_point, 6, shooter, 0) != 0; ) {
                if (++tries >= 7) {
                    break;
                }
                record = D_L02_001E8058[0];
                if (record != 0) {
                    if (*(s16 *)(record + 0xAA) == 0x1BC3 || *(s16 *)(record + 0xAA) == 0x189B || *(s16 *)(record + 0xAA) == 0x1D3E) {
                        skipped[skipped_count++] = record;
                        *(s32 *)(record + 0x98) = 0;
                        if (skipped_count >= 0x80) {
                            break;
                        }
                        u = *z;
                        continue;
                    }
                    if (record == candidate) {
                        break;
                    }
                }
                aimable = 0;
                break;
            }
            if (aimable != 0) {
                *pitch = -candidate_pitch;
                best_distance = distance;
                if (yaw_error < 0.17453292f) {
                    *yaw = candidate_yaw;
                }
                best = candidate;
                if (candidate == *(u8 **)(pvars + 0x10)) {
                    return best;
                }
            }
        }
    }
    {
        s32 k;
        /* Give back the collision of the ducks that were switched off to see past them. */
        for (k = 0; k < skipped_count; k++) {
            *(s32 *)(skipped[k] + 0x98) = *(s32 *)(*(u8 **)(skipped[k] + 0x24) + 0x10);
        }
    }
    return best;
}
/* localdecomp:end func_L02_0037A910 */
