#include "common.h"

/* localdecomp:start func_L31_0037DBE8 */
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

__asm__(".extern D_L31_001DDFA4, 4");
__asm__(".extern D_L31_001DDFA0, 4");
extern u8 D_001A4BE0[];
extern f32 D_L31_001DDFA4;
extern f32 D_L31_001DDFA0;
extern s32 D_L31_001D673C;
extern s32 D_L31_001D6740;
extern S_372D20m *D_L31_0021C8E0[];
extern S_372D20m *D_L31_001E9198[];
extern vu0_v4 D_L31_001E91A0[];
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
   front of the hero at once and otherwise the nearest visible one inside a narrow cone around
   the current aim. Writes the aim angles to *yaw and *pitch and returns the target, or 0. */
S_372D20m *func_L31_0037DBE8(S_372D20m *shooter, vu0_v4 *origin, f32 *yaw, f32 *pitch) {
    vu0_v4 eye;
    vu0_v4 hero_offset;
    vu0_v4 hero_point;
    S_372D20m *passed[0x80];
    vu0_v4 target_pos;
    vu0_v4 v240;
    vu0_v4 v250;
    vu0_v4 v260;
    f32 best_distance;
    void *x68;
    S_372D20m *target;
    S_372D20m *candidate;
    S_372D20m *blocker;
    S_372D20r *damage_record;
    s32 passed_count;
    s32 i;
    s32 tries;
    s32 k;
    s32 ok;
    f32 target_yaw;
    f32 target_pitch;
    f32 yaw_error;
    f32 distance;
    f32 d;
    f32 len;
    f32 cone_angle;
    f32 w;
    f32 c;
    vu0_v4 *pp;
    u8 *h1;
    u8 *h2;
    u8 *h3;
    u8 *h4;
    u8 *h5;

    pp = &eye;
    h1 = D_001A4BE0;
    *pp = *origin;
    best_distance = D_L31_001DDFA4;
    x68 = shooter->x68;
    target = 0;
    func_0038CE20(&hero_offset, &(*(S_372D20m **)(h1 + 0x25C0))->xE0, 0.5f);
    vec_add_ba(&hero_point, &(*(S_372D20m **)(h1 + 0x25C0))->pos, &hero_offset);
    if (func_003D3CB0(&hero_point, pp, 6, *(S_372D20m **)(h1 + 0x25C0), 0) != 0) {
        *pp = D_L31_001E91A0[0];
        return 0;
    }
    passed_count = 0;
    for (i = 0; (candidate = D_L31_0021C8E0[i]) != 0; i++) {
        vu0_v4 *hit = D_L31_001E91A0;

        if (candidate->x20 == 0xFE) {
            continue;
        }
        if (candidate->x20 == 0xFD) {
            continue;
        }
        if (candidate->xAA == 0x1BC3 || candidate->xAA == 0x189B || candidate->xAA == 0x1D3E || candidate->xAA == 0x1A90) {
            continue;
        }
        target_pos = candidate->pos;
        damage_record = func_00382348(candidate);
        if (damage_record == 0 || damage_record->xE == 3) {
            continue;
        }
        func_0038CE20(&v240, &candidate->xE0, damage_record->x10);
        vec_add_ab(&target_pos, &target_pos, &v240);
        if (candidate == 0 || candidate->x24 == 0 || candidate->x24->x46 != 5) {
            continue;
        }
        ok = 0;
        target_yaw = func_0038D160(target_pos.x - pp->x, target_pos.y - pp->y);
        target_pitch = func_0038D160(func_0038CF38(pp, &target_pos), target_pos.z - pp->z);
        yaw_error = func_0038DBA0(*yaw, target_yaw);
        distance = func_0038CF00(pp, &target_pos);
        if (D_L31_001D673C != 0 || (h2 = D_001A4BE0, *(s16 *)(h2 + 0x368) != 0) || D_L31_001D6740 != 0) {
            if (distance < 2.5f) {
                h3 = D_001A4BE0;
                vec_sub_ab(&v250, &candidate->pos, &(*(S_372D20m **)(h3 + 0x25C0))->pos);
                d = func_0038CE68(&v250, &(*(S_372D20m **)(h3 + 0x25C0))->xE0);
                if (__builtin_fabsf(d) < 2.0f) {
                    func_0038CE20(&v260, &(*(S_372D20m **)(h3 + 0x25C0))->xE0, d);
                    vec_sub_ab(&v250, &v250, &v260);
                    w = func_0038CE68(&v250, &(*(S_372D20m **)(h3 + 0x25C0))->xC0);
                    len = func_0038CEA8(&v250);
                    if (len != 0.0f) {
                        if (1.5707964f - func_0038D0C8(w / len) < 1.0471976f) {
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
                    if (__builtin_fabsf(pp->z - target_pos.z) < 2.0f) {
                        ok = 1;
                    }
                }
            }
        }
        if (ok != 0 && (h4 = D_001A4BE0, func_003D3CB0(pp, &target_pos, 6, *(S_372D20m **)(h4 + 0x25C0), 0) == 0)) {
            *pitch = -target_pitch;
            target = candidate;
            *yaw = target_yaw;
            break;
        }
        if (best_distance < distance && candidate != ((S_372D20m **)x68)[4]) {
            continue;
        }
        if (D_L31_001DDFA4 < distance) {
            continue;
        }
        h5 = D_001A4BE0;
        func_00382760(&v240, distance, *yaw, *pitch + *(f32 *)(h5 + 0x344) * 0.5f);
        vec_add_ab(&v240, &v240, pp);
        cone_angle = func_0038D0C8(func_0038CF00(&v240, &target_pos) / (distance + distance));
        cone_angle = cone_angle + cone_angle;
        if (D_L31_001DDFA0 * 0.017453292f < cone_angle) {
            damage_record = func_00382348(candidate);
            if (damage_record != 0) {
                w = damage_record->xA;
                w *= 0.125f;
                c = func_0038D0C8(w / distance);
                if (w < distance) {
                    cone_angle -= c;
                    if (cone_angle < 0.0f) {
                        cone_angle = 0.0f;
                    }
                }
            }
        }
        if (!(cone_angle < D_L31_001DDFA0 * 0.017453292f)) {
            continue;
        }
        ok = 1;
        v250 = *pp;
        tries = 0;
        while (func_003D3CB0(&v250, &target_pos, 6, shooter, 0) != 0 && ++tries < 7) {
            blocker = D_L31_001E9198[0];
            if (blocker != 0) {
                if (blocker->xAA == 0x1BC3 || blocker->xAA == 0x189B || blocker->xAA == 0x1D3E) {
                    passed[passed_count++] = blocker;
                    blocker->x98 = 0;
                    if (passed_count >= 0x80) {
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
            *pitch = -target_pitch;
            best_distance = distance;
            if (yaw_error < 0.17453292f) {
                *yaw = target_yaw;
            }
            target = candidate;
            if (candidate == ((S_372D20m **)x68)[4]) {
                return target;
            }
        }
    }
    /* Objects the line of sight passed through had their +0x98 field cleared; put it back. */
    for (k = 0; k < passed_count; k++) {
        passed[k]->x98 = passed[k]->x24->x10;
    }
    return target;
}
/* localdecomp:end func_L31_0037DBE8 */
