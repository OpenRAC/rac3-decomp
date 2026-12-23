#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L18_0038CDC8 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_38CDC8;
__asm__(".extern D_L18_001DDD50, 4");
__asm__(".extern D_L18_001DDD54, 4");
__asm__(".extern D_L18_001D6790, 4");
extern f32 D_L18_001DDD50;
extern f32 D_L18_001DDD54;
extern s32 D_L18_001D6790;
extern s32 D_L18_001D678C;
extern V4_38CDC8 D_L18_001EAAA0;
extern u8 *D_L18_001EAA98[];
extern u8 *D_L18_0021E8E0[];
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
} H_38CDC8;
extern H_38CDC8 D_001A4BE0;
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

/* Picks an auto-aim target near *yaw and *pitch as seen from the point `from`: one within 2.5
   units in front of the hero wins at once, otherwise the nearest one in range, inside the aim
   cone and in clear sight, preferring the shooter's current target (pvar +0x10). Writes the
   pitch and usually the yaw to it and returns it, or 0; 0 also when the line from the hero to
   the start point is blocked. */
u8 *func_L18_0038CDC8(u8 *shooter, V4_38CDC8 *from, f32 *yaw, f32 *pitch) {
    V4_38CDC8 pos;
    V4_38CDC8 *ray_origin = &pos;
    V4_38CDC8 eye_offset;
    V4_38CDC8 hero_eye;
    u8 *see_through[128];
    V4_38CDC8 target_pos;
    V4_38CDC8 aim_point;
    V4_38CDC8 probe;
    V4_38CDC8 up_part;
    u8 *pvars;
    u8 *best;
    u8 *moby;
    u8 *record;
    s32 i;
    s32 tries;
    s32 see_through_count;
    s32 state;
    s32 usable;
    f32 best_distance;
    f32 target_yaw;
    f32 target_pitch;
    f32 yaw_diff;
    f32 distance;
    f32 f;
    f32 a;
    f32 g;

    best_distance = D_L18_001DDD54;
    *ray_origin = *from;
    pvars = *(u8 **)(shooter + 0x68);
    best = 0;
    func_0038CE20(&eye_offset, D_001A4BE0.x25C0 + 0xE0, 0.5f);
    vec_add_ba(&hero_eye, D_001A4BE0.x25C0 + 0x10, &eye_offset);
    if (func_003D3CB0(&hero_eye, ray_origin, 6, D_001A4BE0.x25C0, 0) != 0) {
        *ray_origin = D_L18_001EAAA0;
        return 0;
    }
    see_through_count = 0;
    for (i = 0; (moby = D_L18_0021E8E0[i]) != 0; i++) {
        V4_38CDC8 *z = &D_L18_001EAAA0;

        state = moby[0x20];
        if (state == 0xFE) {
            continue;
        }
        if (state == 0xFD) {
            continue;
        }
        if (*(s16 *)(moby + 0xAA) == 0x1BC3 || *(s16 *)(moby + 0xAA) == 0x189B || *(s16 *)(moby + 0xAA) == 0x1D3E ||
            *(s16 *)(moby + 0xAA) == 0x1A90) {
            continue;
        }
        target_pos = *(V4_38CDC8 *)(moby + 0x10);
        record = func_00382348(moby);
        if (record == 0 || record[0xE] == 3) {
            continue;
        }
        func_0038CE20(&aim_point, moby + 0xE0, *(f32 *)(record + 0x10));
        vec_add_ab(&target_pos, &target_pos, &aim_point);
        if (moby == 0 || *(u8 **)(moby + 0x24) == 0 || (*(u8 **)(moby + 0x24))[0x46] != 5) {
            continue;
        }
        usable = 0;
        target_yaw = func_0038D160(target_pos.x - ray_origin->x, target_pos.y - ray_origin->y);
        target_pitch = func_0038D160(func_0038CF38(ray_origin, &target_pos), target_pos.z - ray_origin->z);
        yaw_diff = func_0038DBA0(*yaw, target_yaw);
        distance = func_0038CF00(ray_origin, &target_pos);
        if (D_L18_001D678C != 0 || D_001A4BE0.x368 != 0 || D_L18_001D6790 != 0) {
            if (distance < 2.5f) {
                f32 d0;
                vec_sub_ab(&probe, moby + 0x10, D_001A4BE0.x25C0 + 0x10);
                d0 = func_0038CE68(&probe, D_001A4BE0.x25C0 + 0xE0);
                if (__builtin_fabsf(d0) < 2.0f) {
                    func_0038CE20(&up_part, D_001A4BE0.x25C0 + 0xE0, d0);
                    vec_sub_ab(&probe, &probe, &up_part);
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
            a = func_0038D160(*(f32 *)(moby + 0x10) - D_001A4BE0.x80, *(f32 *)(moby + 0x14) - D_001A4BE0.x84);
            if (func_0038DBA0(*(f32 *)(c + 0xF8), a) < 1.0471976f && __builtin_fabsf(ray_origin->z - target_pos.z) < 2.0f) {
                usable = 1;
            }
        }
        if (usable != 0 && func_003D3CB0(ray_origin, &target_pos, 6, D_001A4BE0.x25C0, 0) == 0) {
            best = moby;
            *pitch = -target_pitch;
            *yaw = target_yaw;
            break;
        }
        if (best_distance < distance && moby != *(u8 **)(pvars + 0x10)) {
            continue;
        }
        if (D_L18_001DDD54 < distance) {
            continue;
        }
        func_00382760(&aim_point, distance, *yaw, *pitch + D_001A4BE0.x344 * 0.5f);
        vec_add_ab(&aim_point, &aim_point, ray_origin);
        a = func_0038D0C8(func_0038CF00(&aim_point, &target_pos) / (distance + distance));
        a = a + a;
        if (D_L18_001DDD50 * 0.017453292f < a) {
            record = func_00382348(moby);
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
        if (a < D_L18_001DDD50 * 0.017453292f) {
            usable = 1;
            probe = *ray_origin;
            for (tries = 0; func_003D3CB0(&probe, &target_pos, 6, shooter, 0) != 0; ) {
                if (++tries >= 7) {
                    break;
                }
                record = D_L18_001EAA98[0];
                if (record != 0) {
                    if (*(s16 *)(record + 0xAA) == 0x1BC3 || *(s16 *)(record + 0xAA) == 0x189B || *(s16 *)(record + 0xAA) == 0x1D3E) {
                        see_through[see_through_count++] = record;
                        *(s32 *)(record + 0x98) = 0;
                        if (see_through_count >= 0x80) {
                            break;
                        }
                        probe = *z;
                        continue;
                    }
                    if (record == moby) {
                        break;
                    }
                }
                usable = 0;
                break;
            }
            if (usable != 0) {
                *pitch = -target_pitch;
                best_distance = distance;
                if (yaw_diff < 0.17453292f) {
                    *yaw = target_yaw;
                }
                best = moby;
                if (moby == *(u8 **)(pvars + 0x10)) {
                    return best;
                }
            }
        }
    }
    {
        s32 k;
        for (k = 0; k < see_through_count; k++) {
            /* Give back the collision of the mobys the sight line was allowed to pass through. */
            *(s32 *)(see_through[k] + 0x98) = *(s32 *)(*(u8 **)(see_through[k] + 0x24) + 0x10);
        }
    }
    return best;
}
/* localdecomp:end func_L18_0038CDC8 */
