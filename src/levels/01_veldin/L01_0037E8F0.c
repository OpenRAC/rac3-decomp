#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_0037E8F0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_37E8F0;
__asm__(".extern D_L01_001DDB80, 4");
__asm__(".extern D_L01_001DDB84, 4");
__asm__(".extern D_L01_001D6740, 4");
extern f32 D_L01_001DDB80;
extern f32 D_L01_001DDB84;
extern s32 D_L01_001D6740;
extern s32 D_L01_001D673C;
extern V4_37E8F0 D_L01_001EAA20;
extern u8 *D_L01_001EAA18[];
extern u8 *D_L01_0021E860[];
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
} H_37E8F0;
extern H_37E8F0 D_001A4BE0;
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

/* Picks the Qwack-O-Ray's target for this frame: an enemy within 2.5 units in front of the hero,
   else the one closest to the aim that has a clear line of sight. Returns it and updates the yaw
   and pitch to aim at it, or returns 0. */
u8 *func_L01_0037E8F0(u8 *moby, V4_37E8F0 *muzzle, f32 *yaw, f32 *pitch) {
    V4_37E8F0 origin;
    V4_37E8F0 *origin_ptr = &origin;
    V4_37E8F0 offset;
    V4_37E8F0 chest_pos;
    u8 *blockers[128];
    V4_37E8F0 center;
    V4_37E8F0 work;
    V4_37E8F0 scratch;
    V4_37E8F0 vertical;
    u8 *pvars;
    u8 *best;
    u8 *enemy;
    u8 *record;
    s32 i;
    s32 casts;
    s32 blocker_count;
    s32 state;
    s32 valid;
    f32 best_distance;
    f32 target_yaw;
    f32 target_pitch;
    f32 yaw_change;
    f32 distance;
    f32 f;
    f32 angle;
    f32 radius_angle;

    best_distance = D_L01_001DDB84;
    *origin_ptr = *muzzle;
    pvars = *(u8 **)(moby + 0x68);
    best = 0;
    func_0038CE20(&offset, D_001A4BE0.x25C0 + 0xE0, 0.5f);
    vec_add_ba(&chest_pos, D_001A4BE0.x25C0 + 0x10, &offset);
    if (func_003D3CB0(&chest_pos, origin_ptr, 6, D_001A4BE0.x25C0, 0) != 0) {
        *origin_ptr = D_L01_001EAA20;
        return 0;
    }
    blocker_count = 0;
    for (i = 0; (enemy = D_L01_0021E860[i]) != 0; i++) {
        V4_37E8F0 *z = &D_L01_001EAA20;

        state = enemy[0x20];
        if (state == 0xFE) {
            continue;
        }
        if (state == 0xFD) {
            continue;
        }
        if (*(s16 *)(enemy + 0xAA) == 0x1BC3 || *(s16 *)(enemy + 0xAA) == 0x189B || *(s16 *)(enemy + 0xAA) == 0x1D3E ||
            *(s16 *)(enemy + 0xAA) == 0x1A90) {
            continue;
        }
        center = *(V4_37E8F0 *)(enemy + 0x10);
        record = func_00382348(enemy);
        if (record == 0 || record[0xE] == 3) {
            continue;
        }
        func_0038CE20(&work, enemy + 0xE0, *(f32 *)(record + 0x10));
        vec_add_ab(&center, &center, &work);
        if (enemy == 0 || *(u8 **)(enemy + 0x24) == 0 || (*(u8 **)(enemy + 0x24))[0x46] != 5) {
            continue;
        }
        valid = 0;
        target_yaw = func_0038D160(center.x - origin_ptr->x, center.y - origin_ptr->y);
        target_pitch = func_0038D160(func_0038CF38(origin_ptr, &center), center.z - origin_ptr->z);
        yaw_change = func_0038DBA0(*yaw, target_yaw);
        distance = func_0038CF00(origin_ptr, &center);
        if (D_L01_001D673C != 0 || D_001A4BE0.x368 != 0 || D_L01_001D6740 != 0) {
            if (distance < 2.5f) {
                f32 height;
                vec_sub_ab(&scratch, enemy + 0x10, D_001A4BE0.x25C0 + 0x10);
                height = func_0038CE68(&scratch, D_001A4BE0.x25C0 + 0xE0);
                if (__builtin_fabsf(height) < 2.0f) {
                    func_0038CE20(&vertical, D_001A4BE0.x25C0 + 0xE0, height);
                    vec_sub_ab(&scratch, &scratch, &vertical);
                    f = func_0038CE68(&scratch, D_001A4BE0.x25C0 + 0xC0);
                    {
                        f32 flat_distance = func_0038CEA8(&scratch);
                        if (flat_distance != 0.0f && 1.5707964f - func_0038D0C8(f / flat_distance) < 1.0471976f) {
                            valid = 1;
                        }
                    }
                }
            }
        } else if (distance < 2.5f) {
            u8 *hero_moby = D_001A4BE0.x25C0;
            angle = func_0038D160(*(f32 *)(enemy + 0x10) - D_001A4BE0.x80, *(f32 *)(enemy + 0x14) - D_001A4BE0.x84);
            if (func_0038DBA0(*(f32 *)(hero_moby + 0xF8), angle) < 1.0471976f && __builtin_fabsf(origin_ptr->z - center.z) < 2.0f) {
                valid = 1;
            }
        }
        if (valid != 0 && func_003D3CB0(origin_ptr, &center, 6, D_001A4BE0.x25C0, 0) == 0) {
            best = enemy;
            *pitch = -target_pitch;
            *yaw = target_yaw;
            break;
        }
        /* The current target is kept in the running even when something nearer exists. */
        if (best_distance < distance && enemy != *(u8 **)(pvars + 0x10)) {
            continue;
        }
        if (D_L01_001DDB84 < distance) {
            continue;
        }
        func_00382760(&work, distance, *yaw, *pitch + D_001A4BE0.x344 * 0.5f);
        vec_add_ab(&work, &work, origin_ptr);
        angle = func_0038D0C8(func_0038CF00(&work, &center) / (distance + distance));
        angle = angle + angle;
        if (D_L01_001DDB80 * 0.017453292f < angle) {
            record = func_00382348(enemy);
            if (record != 0) {
                f = (f32)record[0xA];
                f = f * 0.125f;
                radius_angle = func_0038D0C8(f / distance);
                if (f < distance) {
                    angle = angle - radius_angle;
                    if (angle < 0.0f) {
                        angle = 0.0f;
                    }
                }
            }
        }
        if (angle < D_L01_001DDB80 * 0.017453292f) {
            valid = 1;
            scratch = *origin_ptr;
            /* Look past certain blocking classes by switching off their collision, restored
               after the search. */
            for (casts = 0; func_003D3CB0(&scratch, &center, 6, moby, 0) != 0; ) {
                if (++casts >= 7) {
                    break;
                }
                record = D_L01_001EAA18[0];
                if (record != 0) {
                    if (*(s16 *)(record + 0xAA) == 0x1BC3 || *(s16 *)(record + 0xAA) == 0x189B || *(s16 *)(record + 0xAA) == 0x1D3E) {
                        blockers[blocker_count++] = record;
                        *(s32 *)(record + 0x98) = 0;
                        if (blocker_count >= 0x80) {
                            break;
                        }
                        scratch = *z;
                        continue;
                    }
                    if (record == enemy) {
                        break;
                    }
                }
                valid = 0;
                break;
            }
            if (valid != 0) {
                *pitch = -target_pitch;
                best_distance = distance;
                if (yaw_change < 0.17453292f) {
                    *yaw = target_yaw;
                }
                best = enemy;
                if (enemy == *(u8 **)(pvars + 0x10)) {
                    return best;
                }
            }
        }
    }
    {
        s32 k;
        for (k = 0; k < blocker_count; k++) {
            *(s32 *)(blockers[k] + 0x98) = *(s32 *)(*(u8 **)(blockers[k] + 0x24) + 0x10);
        }
    }
    return best;
}
/* localdecomp:end func_L01_0037E8F0 */
