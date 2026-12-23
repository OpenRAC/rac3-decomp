#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L10_003831C8 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3831C8;
__asm__(".extern D_L10_001DDDA0, 4");
__asm__(".extern D_L10_001DDDA4, 4");
__asm__(".extern D_L10_001D6740, 4");
extern f32 D_L10_001DDDA0;
extern f32 D_L10_001DDDA4;
extern s32 D_L10_001D6740;
extern s32 D_L10_001D673C;
extern V4_3831C8 D_L10_001E8920;
extern u8 *D_L10_001E8918[];
extern u8 *D_L10_0021C360[];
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
} H_3831C8;
extern H_3831C8 D_001A4BE0;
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

/* Picks the moby to aim at from aim_origin, starting from the angles in yaw and pitch. A visible
   target within 2.5 units in front of the hero wins at once; otherwise it takes the nearest one
   within a small angle of the aim. Returns it, updating the angles, or 0; if the hero cannot see
   aim_origin, the origin is moved to the obstruction and 0 is returned. */
u8 *func_L10_003831C8(u8 *shooter, V4_3831C8 *aim_origin, f32 *yaw, f32 *pitch) {
    V4_3831C8 origin;
    V4_3831C8 *origin_ptr = &origin;
    V4_3831C8 up_offset;
    V4_3831C8 eye_position;
    u8 *passed_mobys[128];
    V4_3831C8 target_point;
    V4_3831C8 offset;
    V4_3831C8 u;
    V4_3831C8 up_part;
    u8 *pvars;
    u8 *target;
    u8 *candidate;
    u8 *t;
    s32 i;
    s32 n;
    s32 passed_count;
    s32 state;
    s32 accepted;
    f32 best_distance;
    f32 target_yaw;
    f32 target_pitch;
    f32 yaw_error;
    f32 distance;
    f32 f;
    f32 angle;
    f32 angular_radius;

    best_distance = D_L10_001DDDA4;
    *origin_ptr = *aim_origin;
    pvars = *(u8 **)(shooter + 0x68);
    target = 0;
    func_0038CE20(&up_offset, D_001A4BE0.x25C0 + 0xE0, 0.5f);
    vec_add_ba(&eye_position, D_001A4BE0.x25C0 + 0x10, &up_offset);
    if (func_003D3CB0(&eye_position, origin_ptr, 6, D_001A4BE0.x25C0, 0) != 0) {
        *origin_ptr = D_L10_001E8920;
        return 0;
    }
    passed_count = 0;
    for (i = 0; (candidate = D_L10_0021C360[i]) != 0; i++) {
        V4_3831C8 *hit_point = &D_L10_001E8920;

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
        target_point = *(V4_3831C8 *)(candidate + 0x10);
        t = func_00382348(candidate);
        if (t == 0 || t[0xE] == 3) {
            continue;
        }
        func_0038CE20(&offset, candidate + 0xE0, *(f32 *)(t + 0x10));
        vec_add_ab(&target_point, &target_point, &offset);
        if (candidate == 0 || *(u8 **)(candidate + 0x24) == 0 || (*(u8 **)(candidate + 0x24))[0x46] != 5) {
            continue;
        }
        accepted = 0;
        target_yaw = func_0038D160(target_point.x - origin_ptr->x, target_point.y - origin_ptr->y);
        target_pitch = func_0038D160(func_0038CF38(origin_ptr, &target_point), target_point.z - origin_ptr->z);
        yaw_error = func_0038DBA0(*yaw, target_yaw);
        distance = func_0038CF00(origin_ptr, &target_point);
        if (D_L10_001D673C != 0 || D_001A4BE0.x368 != 0 || D_L10_001D6740 != 0) {
            if (distance < 2.5f) {
                f32 up_distance;
                vec_sub_ab(&u, candidate + 0x10, D_001A4BE0.x25C0 + 0x10);
                up_distance = func_0038CE68(&u, D_001A4BE0.x25C0 + 0xE0);
                if (__builtin_fabsf(up_distance) < 2.0f) {
                    func_0038CE20(&up_part, D_001A4BE0.x25C0 + 0xE0, up_distance);
                    vec_sub_ab(&u, &u, &up_part);
                    f = func_0038CE68(&u, D_001A4BE0.x25C0 + 0xC0);
                    {
                        f32 length = func_0038CEA8(&u);
                        if (length != 0.0f && 1.5707964f - func_0038D0C8(f / length) < 1.0471976f) {
                            accepted = 1;
                        }
                    }
                }
            }
        } else if (distance < 2.5f) {
            u8 *hero_moby = D_001A4BE0.x25C0;
            angle = func_0038D160(*(f32 *)(candidate + 0x10) - D_001A4BE0.x80, *(f32 *)(candidate + 0x14) - D_001A4BE0.x84);
            if (func_0038DBA0(*(f32 *)(hero_moby + 0xF8), angle) < 1.0471976f && __builtin_fabsf(origin_ptr->z - target_point.z) < 2.0f) {
                accepted = 1;
            }
        }
        if (accepted != 0 && func_003D3CB0(origin_ptr, &target_point, 6, D_001A4BE0.x25C0, 0) == 0) {
            target = candidate;
            *pitch = -target_pitch;
            *yaw = target_yaw;
            break;
        }
        if (best_distance < distance && candidate != *(u8 **)(pvars + 0x10)) {
            continue;
        }
        if (D_L10_001DDDA4 < distance) {
            continue;
        }
        func_00382760(&offset, distance, *yaw, *pitch + D_001A4BE0.x344 * 0.5f);
        vec_add_ab(&offset, &offset, origin_ptr);
        angle = func_0038D0C8(func_0038CF00(&offset, &target_point) / (distance + distance));
        angle = angle + angle;
        if (D_L10_001DDDA0 * 0.017453292f < angle) {
            t = func_00382348(candidate);
            if (t != 0) {
                f = (f32)t[0xA];
                f = f * 0.125f;
                angular_radius = func_0038D0C8(f / distance);
                if (f < distance) {
                    angle = angle - angular_radius;
                    if (angle < 0.0f) {
                        angle = 0.0f;
                    }
                }
            }
        }
        if (angle < D_L10_001DDDA0 * 0.017453292f) {
            accepted = 1;
            u = *origin_ptr;
            /* Sight check that looks past up to a few mobys of three classes, switching off
               their +0x98 (probably collision) until the search ends. */
            for (n = 0; func_003D3CB0(&u, &target_point, 6, shooter, 0) != 0; ) {
                if (++n >= 7) {
                    break;
                }
                t = D_L10_001E8918[0];
                if (t != 0) {
                    if (*(s16 *)(t + 0xAA) == 0x1BC3 || *(s16 *)(t + 0xAA) == 0x189B || *(s16 *)(t + 0xAA) == 0x1D3E) {
                        passed_mobys[passed_count++] = t;
                        *(s32 *)(t + 0x98) = 0;
                        if (passed_count >= 0x80) {
                            break;
                        }
                        u = *hit_point;
                        continue;
                    }
                    if (t == candidate) {
                        break;
                    }
                }
                accepted = 0;
                break;
            }
            if (accepted != 0) {
                *pitch = -target_pitch;
                best_distance = distance;
                if (yaw_error < 0.17453292f) {
                    *yaw = target_yaw;
                }
                target = candidate;
                /* The current target is taken at once; returning here skips the restore below. */
                if (candidate == *(u8 **)(pvars + 0x10)) {
                    return target;
                }
            }
        }
    }
    {
        s32 k;
        for (k = 0; k < passed_count; k++) {
            *(s32 *)(passed_mobys[k] + 0x98) = *(s32 *)(*(u8 **)(passed_mobys[k] + 0x24) + 0x10);
        }
    }
    return target;
}
/* localdecomp:end func_L10_003831C8 */
