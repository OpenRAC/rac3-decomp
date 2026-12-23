#include "common.h"

/* localdecomp:start func_L09_003861F8 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003861F8;

typedef struct M_003861F8 {
    u8 pad0[0x10];
    V4_003861F8 pos;            /* 0x10 */
    u8 f20;                     /* 0x20 */
    u8 pad21[3];
    u8 *f24;                    /* 0x24 */
    u8 pad28[0x98 - 0x28];
    s32 f98;                    /* 0x98 */
    u8 pad9C[0xAA - 0x9C];
    s16 fAA;                    /* 0xAA */
    u8 padAC[0xC0 - 0xAC];
    V4_003861F8 fC0;            /* 0xC0 */
    u8 padD0[0x10];
    V4_003861F8 fE0;            /* 0xE0 */
    u8 padF0[8];
    f32 fF8;                    /* 0xF8 */
} M_003861F8;

typedef struct {
    u8 pad0[0x80];
    f32 f80;                    /* 0x80 */
    f32 f84;                    /* 0x84 */
    u8 pad88[0x344 - 0x88];
    f32 f344;                   /* 0x344 */
    u8 pad348[0x368 - 0x348];
    s16 f368;                   /* 0x368 */
    u8 pad36A[0x25C0 - 0x36A];
    M_003861F8 *f25C0;          /* 0x25C0 */
} H_003861F8;

extern H_003861F8 D_001A4BE0;
extern M_003861F8 *D_L09_0021D7E0[];
extern M_003861F8 *D_L09_001E98D8 __attribute__((section(".data")));
extern V4_003861F8 D_L09_001E98E0;
extern s32 D_L09_001D673C;
__asm__(".extern D_L09_001D673C, 16");
extern s32 D_L09_001D6740;
__asm__(".extern D_L09_001D6740, 4");
extern f32 D_L09_001DDD24;
__asm__(".extern D_L09_001DDD24, 4");
extern f32 D_L09_001DDD20;
__asm__(".extern D_L09_001DDD20, 4");

extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern u8 *func_00382348(void *);
extern void func_00382760(void *, f32, f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038CEA8(void *);
extern f32 func_0038D0C8(f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038CF00(void *, void *);

/* Picks a target to aim at from the level's target list: anything close in front of the hero,
   else the nearest visible one within a cone around the current aim, favoring the previous
   target. Returns it or 0, and writes the aim angles toward it. */
M_003861F8 *func_L09_003861F8(M_003861F8 *self, V4_003861F8 origin, f32 *aim_yaw, f32 *aim_pitch) {
    V4_003861F8 a;
    V4_003861F8 b;
    M_003861F8 *see_through[128];
    V4_003861F8 target_point;
    V4_003861F8 temp;
    V4_003861F8 v;
    V4_003861F8 t260;
    M_003861F8 *candidate;
    M_003861F8 *gun_pvars;
    M_003861F8 *best;
    M_003861F8 *blocker;
    u8 *damage_record;
    s32 see_through_count;
    s32 i;
    s32 j;
    s32 k;
    s32 accept;
    f32 best_distance;
    f32 yaw, pitch, yaw_change, distance, angle_off, r, d, c;

    best_distance = D_L09_001DDD24;
    gun_pvars = *(M_003861F8 **)((u8 *)self + 0x68);
    best = 0;
    func_0038CE20(&a, &D_001A4BE0.f25C0->fE0, 0.5f);
    vec_add_ba(&b, &D_001A4BE0.f25C0->pos, &a);
    if (func_003D3CB0(&b, &origin, 6, D_001A4BE0.f25C0, 0) != 0) {
        origin = D_L09_001E98E0;
        return 0;
    }
    see_through_count = 0;
    for (i = 0; (candidate = D_L09_0021D7E0[i]) != 0; i++) {
        V4_003861F8 *hitPos = &D_L09_001E98E0;

        if (candidate->f20 == 0xFE) continue;
        if (candidate->f20 == 0xFD) continue;
        if (candidate->fAA == 0x1BC3 || candidate->fAA == 0x189B || candidate->fAA == 0x1D3E || candidate->fAA == 0x1A90) continue;
        target_point = candidate->pos;
        damage_record = func_00382348(candidate);
        if (damage_record == 0 || damage_record[0xE] == 3) continue;
        func_0038CE20(&temp, &candidate->fE0, *(f32 *)(damage_record + 0x10));
        vec_add_ab(&target_point, &target_point, &temp);
        if (candidate == 0 || candidate->f24 == 0 || candidate->f24[0x46] != 5) continue;
        accept = 0;
        yaw = func_0038D160(target_point.x - origin.x, target_point.y - origin.y);
        pitch = func_0038D160(func_0038CF38(&origin, &target_point), target_point.z - origin.z);
        yaw_change = func_0038DBA0(*aim_yaw, yaw);
        distance = func_0038CF00(&origin, &target_point);
        if (D_L09_001D673C != 0 || D_001A4BE0.f368 != 0 || D_L09_001D6740 != 0) {
            if (distance < 2.5f) {
                vec_sub_ab(&v, &candidate->pos, &D_001A4BE0.f25C0->pos);
                d = func_0038CE68(&v, &D_001A4BE0.f25C0->fE0);
                if (fabs_asm(d) < 2.0f) {
                    func_0038CE20(&t260, &D_001A4BE0.f25C0->fE0, d);
                    vec_sub_ab(&v, &v, &t260);
                    c = func_0038CE68(&v, &D_001A4BE0.f25C0->fC0);
                    r = func_0038CEA8(&v);
                    if (r != 0.0f) {
                        if (1.5707964f - func_0038D0C8(c / r) < 1.0471976f) accept = 1;
                    }
                }
            }
        } else {
            if (distance < 2.5f) {
                if (func_0038DBA0(D_001A4BE0.f25C0->fF8,
                                  func_0038D160(candidate->pos.x - D_001A4BE0.f80, candidate->pos.y - D_001A4BE0.f84)) < 1.0471976f) {
                    if (fabs_asm(origin.z - target_point.z) < 2.0f) accept = 1;
                }
            }
        }
        if (accept) {
            if (func_003D3CB0(&origin, &target_point, 6, D_001A4BE0.f25C0, 0) == 0) {
                best = candidate;
                *aim_pitch = -pitch;
                *aim_yaw = yaw;
                break;
            }
        }
        if (best_distance < distance && candidate != *(M_003861F8 **)((u8 *)gun_pvars + 0x10)) continue;
        if (D_L09_001DDD24 < distance) continue;
        func_00382760(&temp, distance, *aim_yaw, *aim_pitch + D_001A4BE0.f344 * 0.5f);
        vec_add_ab(&temp, &temp, &origin);
        angle_off = func_0038D0C8(func_0038CF00(&temp, &target_point) / (distance + distance));
        angle_off = angle_off + angle_off;
        if (D_L09_001DDD20 * 0.017453292f < angle_off) {
            damage_record = func_00382348(candidate);
            if (damage_record != 0) {
                f32 rad = (f32)damage_record[0xA] * 0.125f;
                f32 t = func_0038D0C8(rad / distance);
                if (rad < distance) {
                    angle_off -= t;
                    if (angle_off < 0.0f) angle_off = 0.0f;
                }
            }
        }
        if (!(angle_off < D_L09_001DDD20 * 0.017453292f)) continue;
        accept = 1;
        v = origin;
        j = 0;
        while (func_003D3CB0(&v, &target_point, 6, self, 0) != 0 && ++j < 7) {
            blocker = D_L09_001E98D8;
            if (blocker != 0) {
                if (blocker->fAA == 0x1BC3 || blocker->fAA == 0x189B || blocker->fAA == 0x1D3E) {
                    see_through[see_through_count++] = blocker;
                    blocker->f98 = 0;
                    if (see_through_count >= 0x80) break;
                    v = *hitPos;
                    continue;
                }
                if (blocker == candidate) break;
            }
            accept = 0;
            break;
        }
        if (accept) {
            *aim_pitch = -pitch;
            best_distance = distance;
            if (yaw_change < 0.17453292f) *aim_yaw = yaw;
            best = candidate;
            if (candidate == *(M_003861F8 **)((u8 *)gun_pvars + 0x10)) return best;
        }
    }
    /* Restores the collision of the mobys that were switched off so the line test could see past
       them. */
    for (k = 0; k < see_through_count; k++) {
        see_through[k]->f98 = *(s32 *)(see_through[k]->f24 + 0x10);
    }
    return best;
}
/* localdecomp:end func_L09_003861F8 */
