#include "common.h"

/* localdecomp:start func_L24_00383038 */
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

__asm__(".extern D_L24_001DDBA4, 4");
__asm__(".extern D_L24_001DDBA0, 4");
extern u8 D_001A4BE0[];
extern f32 D_L24_001DDBA4;
extern f32 D_L24_001DDBA0;
extern s32 D_L24_001D673C;
extern s32 D_L24_001D6740;
extern S_372D20m *D_L24_0021C7A0[];
extern S_372D20m *D_L24_001E8F58[];
extern vu0_v4 D_L24_001E8F60[];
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
/* Picks the moby to aim at from a point: a targetable one (class category 5) either right in
   front of the hero within 2.5 units, or else the nearest within range and within a cone around
   the given yaw and pitch, with a clear line. Writes the pitch, and the yaw when close to it,
   and returns the moby, or 0 (moving the start point to the obstruction if the line from the
   hero's body to it is blocked). */
S_372D20m *func_L24_00383038(S_372D20m *shooter, vu0_v4 *from, f32 *yaw, f32 *pitch) {
    vu0_v4 pos;
    vu0_v4 off;
    vu0_v4 to;
    S_372D20m *skipped[0x80];
    vu0_v4 target_pos;
    vu0_v4 v240;
    vu0_v4 v250;
    vu0_v4 v260;
    f32 best_dist;
    void *pvars;
    S_372D20m *target;
    S_372D20m *moby;
    S_372D20m *blocker;
    S_372D20r *damage_record;
    s32 skipped_count;
    s32 i;
    s32 j;
    s32 k;
    s32 flag;
    f32 target_yaw;
    f32 target_pitch;
    f32 yaw_offset;
    f32 dist;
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

    pp = &pos;
    h1 = D_001A4BE0;
    *pp = *from;
    best_dist = D_L24_001DDBA4;
    pvars = shooter->x68;
    target = 0;
    func_0038CE20(&off, &(*(S_372D20m **)(h1 + 0x25C0))->xE0, 0.5f);
    vec_add_ba(&to, &(*(S_372D20m **)(h1 + 0x25C0))->pos, &off);
    if (func_003D3CB0(&to, pp, 6, *(S_372D20m **)(h1 + 0x25C0), 0) != 0) {
        *pp = D_L24_001E8F60[0];
        return 0;
    }
    skipped_count = 0;
    for (i = 0; (moby = D_L24_0021C7A0[i]) != 0; i++) {
        vu0_v4 *hit = D_L24_001E8F60;

        if (moby->x20 == 0xFE) {
            continue;
        }
        if (moby->x20 == 0xFD) {
            continue;
        }
        if (moby->xAA == 0x1BC3 || moby->xAA == 0x189B || moby->xAA == 0x1D3E || moby->xAA == 0x1A90) {
            continue;
        }
        target_pos = moby->pos;
        damage_record = func_00382348(moby);
        if (damage_record == 0 || damage_record->xE == 3) {
            continue;
        }
        func_0038CE20(&v240, &moby->xE0, damage_record->x10);
        vec_add_ab(&target_pos, &target_pos, &v240);
        if (moby == 0 || moby->x24 == 0 || moby->x24->x46 != 5) {
            continue;
        }
        flag = 0;
        target_yaw = func_0038D160(target_pos.x - pp->x, target_pos.y - pp->y);
        target_pitch = func_0038D160(func_0038CF38(pp, &target_pos), target_pos.z - pp->z);
        yaw_offset = func_0038DBA0(*yaw, target_yaw);
        dist = func_0038CF00(pp, &target_pos);
        if (D_L24_001D673C != 0 || (h2 = D_001A4BE0, *(s16 *)(h2 + 0x368) != 0) || D_L24_001D6740 != 0) {
            if (dist < 2.5f) {
                h3 = D_001A4BE0;
                vec_sub_ab(&v250, &moby->pos, &(*(S_372D20m **)(h3 + 0x25C0))->pos);
                d = func_0038CE68(&v250, &(*(S_372D20m **)(h3 + 0x25C0))->xE0);
                if (__builtin_fabsf(d) < 2.0f) {
                    func_0038CE20(&v260, &(*(S_372D20m **)(h3 + 0x25C0))->xE0, d);
                    vec_sub_ab(&v250, &v250, &v260);
                    w = func_0038CE68(&v250, &(*(S_372D20m **)(h3 + 0x25C0))->xC0);
                    len = func_0038CEA8(&v250);
                    if (len != 0.0f) {
                        if (1.5707964f - func_0038D0C8(w / len) < 1.0471976f) {
                            flag = 1;
                        }
                    }
                }
            }
        } else {
            if (dist < 2.5f) {
                if (func_0038DBA0((*(S_372D20m **)(h2 + 0x25C0))->xF8,
                                  func_0038D160(moby->pos.x - *(f32 *)(h2 + 0x80),
                                                moby->pos.y - *(f32 *)(h2 + 0x84))) < 1.0471976f) {
                    if (__builtin_fabsf(pp->z - target_pos.z) < 2.0f) {
                        flag = 1;
                    }
                }
            }
        }
        if (flag != 0 && (h4 = D_001A4BE0, func_003D3CB0(pp, &target_pos, 6, *(S_372D20m **)(h4 + 0x25C0), 0) == 0)) {
            *pitch = -target_pitch;
            target = moby;
            *yaw = target_yaw;
            break;
        }
        if (best_dist < dist && moby != ((S_372D20m **)pvars)[4]) {
            continue;
        }
        if (D_L24_001DDBA4 < dist) {
            continue;
        }
        h5 = D_001A4BE0;
        func_00382760(&v240, dist, *yaw, *pitch + *(f32 *)(h5 + 0x344) * 0.5f);
        vec_add_ab(&v240, &v240, pp);
        cone_angle = func_0038D0C8(func_0038CF00(&v240, &target_pos) / (dist + dist));
        cone_angle = cone_angle + cone_angle;
        if (D_L24_001DDBA0 * 0.017453292f < cone_angle) {
            damage_record = func_00382348(moby);
            if (damage_record != 0) {
                w = damage_record->xA;
                w *= 0.125f;
                c = func_0038D0C8(w / dist);
                if (w < dist) {
                    cone_angle -= c;
                    if (cone_angle < 0.0f) {
                        cone_angle = 0.0f;
                    }
                }
            }
        }
        if (!(cone_angle < D_L24_001DDBA0 * 0.017453292f)) {
            continue;
        }
        flag = 1;
        v250 = *pp;
        j = 0;
        while (func_003D3CB0(&v250, &target_pos, 6, shooter, 0) != 0 && ++j < 7) {
            blocker = D_L24_001E8F58[0];
            if (blocker != 0) {
                if (blocker->xAA == 0x1BC3 || blocker->xAA == 0x189B || blocker->xAA == 0x1D3E) {
                    skipped[skipped_count++] = blocker;
                    blocker->x98 = 0;
                    if (skipped_count >= 0x80) {
                        break;
                    }
                    v250 = *hit;
                    continue;
                }
                if (blocker == moby) {
                    break;
                }
            }
            flag = 0;
            break;
        }
        if (flag != 0) {
            *pitch = -target_pitch;
            best_dist = dist;
            if (yaw_offset < 0.17453292f) {
                *yaw = target_yaw;
            }
            target = moby;
            if (moby == ((S_372D20m **)pvars)[4]) {
                return target;
            }
        }
    }
    /* Give the mobys taken out of the line test their collision back. */
    for (k = 0; k < skipped_count; k++) {
        skipped[k]->x98 = skipped[k]->x24->x10;
    }
    return target;
}
/* localdecomp:end func_L24_00383038 */
