#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L04_0038F7E8 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_38F7E8;
__asm__(".extern D_L04_001DDD20, 4");
__asm__(".extern D_L04_001DDD24, 4");
__asm__(".extern D_L04_001D6740, 4");
extern f32 D_L04_001DDD20;
extern f32 D_L04_001DDD24;
extern s32 D_L04_001D6740;
extern s32 D_L04_001D673C;
extern V4_38F7E8 D_L04_001E95A0;
extern u8 *D_L04_001E9598[];
extern u8 *D_L04_0021D3E0[];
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
} H_38F7E8;
extern H_38F7E8 D_001A4BE0;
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

/* Auto-aim search: looks along the aim from a point for the best moby to shoot at among those
   with a damage record and class category 5, preferring one close in front of the hero and
   otherwise the nearest inside a narrow angle with a clear line. Updates yaw and pitch towards
   it and returns it, or 0. */
u8 *func_L04_0038F7E8(u8 *shooter, V4_38F7E8 *from, f32 *yaw, f32 *pitch) {
    V4_38F7E8 pos;
    V4_38F7E8 *origin = &pos;
    V4_38F7E8 ahead;
    V4_38F7E8 muzzle;
    u8 *ignored[128];
    V4_38F7E8 target;
    V4_38F7E8 offset;
    V4_38F7E8 probe;
    V4_38F7E8 along;
    u8 *pvars;
    u8 *best;
    u8 *other;
    u8 *record;
    s32 i;
    s32 n;
    s32 ignored_count;
    s32 state;
    s32 usable;
    f32 best_distance;
    f32 target_yaw;
    f32 target_pitch;
    f32 yaw_difference;
    f32 distance;
    f32 f;
    f32 angle;
    f32 g;

    best_distance = D_L04_001DDD24;
    *origin = *from;
    pvars = *(u8 **)(shooter + 0x68);
    best = 0;
    func_0038CE20(&ahead, D_001A4BE0.x25C0 + 0xE0, 0.5f);
    vec_add_ba(&muzzle, D_001A4BE0.x25C0 + 0x10, &ahead);
    if (func_003D3CB0(&muzzle, origin, 6, D_001A4BE0.x25C0, 0) != 0) {
        *origin = D_L04_001E95A0;
        return 0;
    }
    ignored_count = 0;
    for (i = 0; (other = D_L04_0021D3E0[i]) != 0; i++) {
        V4_38F7E8 *z = &D_L04_001E95A0;

        state = other[0x20];
        if (state == 0xFE) {
            continue;
        }
        if (state == 0xFD) {
            continue;
        }
        if (*(s16 *)(other + 0xAA) == 0x1BC3 || *(s16 *)(other + 0xAA) == 0x189B || *(s16 *)(other + 0xAA) == 0x1D3E ||
            *(s16 *)(other + 0xAA) == 0x1A90) {
            continue;
        }
        target = *(V4_38F7E8 *)(other + 0x10);
        record = func_00382348(other);
        if (record == 0 || record[0xE] == 3) {
            continue;
        }
        func_0038CE20(&offset, other + 0xE0, *(f32 *)(record + 0x10));
        vec_add_ab(&target, &target, &offset);
        if (other == 0 || *(u8 **)(other + 0x24) == 0 || (*(u8 **)(other + 0x24))[0x46] != 5) {
            continue;
        }
        usable = 0;
        target_yaw = func_0038D160(target.x - origin->x, target.y - origin->y);
        target_pitch = func_0038D160(func_0038CF38(origin, &target), target.z - origin->z);
        yaw_difference = func_0038DBA0(*yaw, target_yaw);
        distance = func_0038CF00(origin, &target);
        if (D_L04_001D673C != 0 || D_001A4BE0.x368 != 0 || D_L04_001D6740 != 0) {
            if (distance < 2.5f) {
                f32 d0;
                vec_sub_ab(&probe, other + 0x10, D_001A4BE0.x25C0 + 0x10);
                d0 = func_0038CE68(&probe, D_001A4BE0.x25C0 + 0xE0);
                if (__builtin_fabsf(d0) < 2.0f) {
                    func_0038CE20(&along, D_001A4BE0.x25C0 + 0xE0, d0);
                    vec_sub_ab(&probe, &probe, &along);
                    f = func_0038CE68(&probe, D_001A4BE0.x25C0 + 0xC0);
                    {
                        f32 d1 = func_0038CEA8(&probe);
                        if (d1 != 0.0f && 1.5707964f - func_0038D0C8(f / d1) < 1.0471976f) {
                            usable = 1;
                        }
                    }
                }
            }
        } else if (distance < 2.5f) {
            u8 *c = D_001A4BE0.x25C0;
            angle = func_0038D160(*(f32 *)(other + 0x10) - D_001A4BE0.x80, *(f32 *)(other + 0x14) - D_001A4BE0.x84);
            if (func_0038DBA0(*(f32 *)(c + 0xF8), angle) < 1.0471976f && __builtin_fabsf(origin->z - target.z) < 2.0f) {
                usable = 1;
            }
        }
        if (usable != 0 && func_003D3CB0(origin, &target, 6, D_001A4BE0.x25C0, 0) == 0) {
            best = other;
            *pitch = -target_pitch;
            *yaw = target_yaw;
            break;
        }
        if (best_distance < distance && other != *(u8 **)(pvars + 0x10)) {
            continue;
        }
        if (D_L04_001DDD24 < distance) {
            continue;
        }
        func_00382760(&offset, distance, *yaw, *pitch + D_001A4BE0.x344 * 0.5f);
        vec_add_ab(&offset, &offset, origin);
        angle = func_0038D0C8(func_0038CF00(&offset, &target) / (distance + distance));
        angle = angle + angle;
        if (D_L04_001DDD20 * 0.017453292f < angle) {
            record = func_00382348(other);
            if (record != 0) {
                f = (f32)record[0xA];
                f = f * 0.125f;
                g = func_0038D0C8(f / distance);
                if (f < distance) {
                    angle = angle - g;
                    if (angle < 0.0f) {
                        angle = 0.0f;
                    }
                }
            }
        }
        if (angle < D_L04_001DDD20 * 0.017453292f) {
            usable = 1;
            probe = *origin;
            /* Qwack-O-Ray ducks in the way are ignored: their collision is turned off until the
               search ends. */
            for (n = 0; func_003D3CB0(&probe, &target, 6, shooter, 0) != 0; ) {
                if (++n >= 7) {
                    break;
                }
                record = D_L04_001E9598[0];
                if (record != 0) {
                    if (*(s16 *)(record + 0xAA) == 0x1BC3 || *(s16 *)(record + 0xAA) == 0x189B || *(s16 *)(record + 0xAA) == 0x1D3E) {
                        ignored[ignored_count++] = record;
                        *(s32 *)(record + 0x98) = 0;
                        if (ignored_count >= 0x80) {
                            break;
                        }
                        probe = *z;
                        continue;
                    }
                    if (record == other) {
                        break;
                    }
                }
                usable = 0;
                break;
            }
            if (usable != 0) {
                *pitch = -target_pitch;
                best_distance = distance;
                if (yaw_difference < 0.17453292f) {
                    *yaw = target_yaw;
                }
                best = other;
                if (other == *(u8 **)(pvars + 0x10)) {
                    return best;
                }
            }
        }
    }
    {
        s32 k;
        for (k = 0; k < ignored_count; k++) {
            *(s32 *)(ignored[k] + 0x98) = *(s32 *)(*(u8 **)(ignored[k] + 0x24) + 0x10);
        }
    }
    return best;
}
/* localdecomp:end func_L04_0038F7E8 */
