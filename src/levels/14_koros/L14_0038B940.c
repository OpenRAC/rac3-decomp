#include "common.h"

/* localdecomp:start func_L14_0038B940 */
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

__asm__(".extern D_L14_001DDF54, 4");
__asm__(".extern D_L14_001DDF50, 4");
extern u8 D_001A4BE0[];
extern f32 D_L14_001DDF54;
extern f32 D_L14_001DDF50;
extern s32 D_L14_001D673C;
extern s32 D_L14_001D6740;
extern S_372D20m *D_L14_0021D120[];
extern S_372D20m *D_L14_001E9158[];
extern vu0_v4 D_L14_001E9160[];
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
S_372D20m *func_L14_0038B940(S_372D20m *shooter, vu0_v4 *from, f32 *yaw, f32 *pitch) {
    vu0_v4 origin;
    vu0_v4 half_up;
    vu0_v4 hero_center;
    S_372D20m *ignored[0x80];
    vu0_v4 target_pos;
    vu0_v4 v240;
    vu0_v4 v250;
    vu0_v4 v260;
    f32 best_distance;
    void *pvars;
    S_372D20m *found;
    S_372D20m *candidate;
    S_372D20m *blocker;
    S_372D20r *record;
    s32 ignored_count;
    s32 i;
    s32 j;
    s32 k;
    s32 accept;
    f32 target_yaw;
    f32 target_pitch;
    f32 yaw_error;
    f32 distance;
    f32 d;
    f32 len;
    f32 angle;
    f32 w;
    f32 c;
    vu0_v4 *pp;
    u8 *h1;
    u8 *h2;
    u8 *h3;
    u8 *h4;
    u8 *h5;

    pp = &origin;
    h1 = D_001A4BE0;
    *pp = *from;
    best_distance = D_L14_001DDF54;
    pvars = shooter->x68;
    found = 0;
    func_0038CE20(&half_up, &(*(S_372D20m **)(h1 + 0x25C0))->xE0, 0.5f);
    vec_add_ba(&hero_center, &(*(S_372D20m **)(h1 + 0x25C0))->pos, &half_up);
    if (func_003D3CB0(&hero_center, pp, 6, *(S_372D20m **)(h1 + 0x25C0), 0) != 0) {
        *pp = D_L14_001E9160[0];
        return 0;
    }
    ignored_count = 0;
    for (i = 0; (candidate = D_L14_0021D120[i]) != 0; i++) {
        vu0_v4 *hit = D_L14_001E9160;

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
        record = func_00382348(candidate);
        if (record == 0 || record->xE == 3) {
            continue;
        }
        func_0038CE20(&v240, &candidate->xE0, record->x10);
        vec_add_ab(&target_pos, &target_pos, &v240);
        if (candidate == 0 || candidate->x24 == 0 || candidate->x24->x46 != 5) {
            continue;
        }
        accept = 0;
        target_yaw = func_0038D160(target_pos.x - pp->x, target_pos.y - pp->y);
        target_pitch = func_0038D160(func_0038CF38(pp, &target_pos), target_pos.z - pp->z);
        yaw_error = func_0038DBA0(*yaw, target_yaw);
        distance = func_0038CF00(pp, &target_pos);
        if (D_L14_001D673C != 0 || (h2 = D_001A4BE0, *(s16 *)(h2 + 0x368) != 0) || D_L14_001D6740 != 0) {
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
                            accept = 1;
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
                        accept = 1;
                    }
                }
            }
        }
        if (accept != 0 && (h4 = D_001A4BE0, func_003D3CB0(pp, &target_pos, 6, *(S_372D20m **)(h4 + 0x25C0), 0) == 0)) {
            *pitch = -target_pitch;
            found = candidate;
            *yaw = target_yaw;
            break;
        }
        if (best_distance < distance && candidate != ((S_372D20m **)pvars)[4]) {
            continue;
        }
        if (D_L14_001DDF54 < distance) {
            continue;
        }
        h5 = D_001A4BE0;
        func_00382760(&v240, distance, *yaw, *pitch + *(f32 *)(h5 + 0x344) * 0.5f);
        vec_add_ab(&v240, &v240, pp);
        angle = func_0038D0C8(func_0038CF00(&v240, &target_pos) / (distance + distance));
        angle = angle + angle;
        if (D_L14_001DDF50 * 0.017453292f < angle) {
            record = func_00382348(candidate);
            if (record != 0) {
                w = record->xA;
                w *= 0.125f;
                c = func_0038D0C8(w / distance);
                if (w < distance) {
                    angle -= c;
                    if (angle < 0.0f) {
                        angle = 0.0f;
                    }
                }
            }
        }
        if (!(angle < D_L14_001DDF50 * 0.017453292f)) {
            continue;
        }
        accept = 1;
        v250 = *pp;
        j = 0;
        while (func_003D3CB0(&v250, &target_pos, 6, shooter, 0) != 0 && ++j < 7) {
            blocker = D_L14_001E9158[0];
            if (blocker != 0) {
                if (blocker->xAA == 0x1BC3 || blocker->xAA == 0x189B || blocker->xAA == 0x1D3E) {
                    ignored[ignored_count++] = blocker;
                    blocker->x98 = 0;
                    if (ignored_count >= 0x80) {
                        break;
                    }
                    v250 = *hit;
                    continue;
                }
                if (blocker == candidate) {
                    break;
                }
            }
            accept = 0;
            break;
        }
        if (accept != 0) {
            *pitch = -target_pitch;
            best_distance = distance;
            if (yaw_error < 0.17453292f) {
                *yaw = target_yaw;
            }
            found = candidate;
            if (candidate == ((S_372D20m **)pvars)[4]) {
                return found;
            }
        }
    }
    for (k = 0; k < ignored_count; k++) {
        ignored[k]->x98 = ignored[k]->x24->x10;
    }
    return found;
}
/* localdecomp:end func_L14_0038B940 */
