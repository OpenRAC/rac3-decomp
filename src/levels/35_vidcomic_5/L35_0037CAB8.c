#include "common.h"

/* localdecomp:start func_L35_0037CAB8 */
#include "vu0.h"
typedef struct {
    u8 pad0[0xA];
    u8 xA;
    u8 padB[0xE - 0xB];
    u8 xE;
    u8 padF;
    f32 x10;
} S_37CAB8r;

typedef struct {
    u8 pad0[0x10];
    void *x10;
    u8 pad14[0x46 - 0x14];
    u8 x46;
} S_37CAB8c;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 x20;
    u8 pad21[0x24 - 0x21];
    S_37CAB8c *x24;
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
} S_37CAB8m;

__asm__(".extern D_L35_001DE084, 4");
__asm__(".extern D_L35_001DE080, 4");
extern u8 D_001A4BE0[];
extern f32 D_L35_001DE084;
extern f32 D_L35_001DE080;
extern s32 D_L35_001D673C;
extern s32 D_L35_001D6740;
extern S_37CAB8m *D_L35_0021CA20[];
extern S_37CAB8m *D_L35_001E92D8[];
extern vu0_v4 D_L35_001E92E0[];
extern void func_0038CE20(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern S_37CAB8r *func_00382348(void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038CF00(void *, void *);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038CEA8(void *);
extern f32 func_0038D0C8(f32);
extern void func_00382760(void *, f32, f32, f32);

/* from its matched twin func_L36_00384358 (itself from the draft of func_L28_0036CF48) */
S_37CAB8m *func_L35_0037CAB8(S_37CAB8m *shooter, vu0_v4 *origin, f32 *yaw, f32 *pitch) {
    vu0_v4 pos;
    vu0_v4 off;
    vu0_v4 to;
    S_37CAB8m *passed[0x80];
    vu0_v4 moby_pos;
    vu0_v4 v240;
    vu0_v4 v250;
    vu0_v4 v260;
    f32 best_distance;
    void *pvars;
    S_37CAB8m *target;
    S_37CAB8m *moby;
    S_37CAB8m *blocker;
    S_37CAB8r *record;
    s32 passed_count;
    s32 i;
    s32 tries;
    s32 k;
    s32 accept;
    f32 moby_yaw;
    f32 moby_pitch;
    f32 yaw_offset;
    f32 distance;
    f32 d;
    f32 len;
    f32 off_angle;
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
    *pp = *origin;
    best_distance = D_L35_001DE084;
    pvars = shooter->x68;
    target = 0;
    func_0038CE20(&off, &(*(S_37CAB8m **)(h1 + 0x25C0))->xE0, 0.5f);
    vec_add_ba(&to, &(*(S_37CAB8m **)(h1 + 0x25C0))->pos, &off);
    if (func_003D3CB0(&to, pp, 6, *(S_37CAB8m **)(h1 + 0x25C0), 0) != 0) {
        *pp = D_L35_001E92E0[0];
        return 0;
    }
    passed_count = 0;
    for (i = 0; (moby = D_L35_0021CA20[i]) != 0; i++) {
        vu0_v4 *hit = D_L35_001E92E0;

        if (moby->x20 == 0xFE) {
            continue;
        }
        if (moby->x20 == 0xFD) {
            continue;
        }
        if (moby->xAA == 0x1BC3 || moby->xAA == 0x189B || moby->xAA == 0x1D3E || moby->xAA == 0x1A90) {
            continue;
        }
        moby_pos = moby->pos;
        record = func_00382348(moby);
        if (record == 0 || record->xE == 3) {
            continue;
        }
        func_0038CE20(&v240, &moby->xE0, record->x10);
        vec_add_ab(&moby_pos, &moby_pos, &v240);
        if (moby == 0 || moby->x24 == 0 || moby->x24->x46 != 5) {
            continue;
        }
        accept = 0;
        moby_yaw = func_0038D160(moby_pos.x - pp->x, moby_pos.y - pp->y);
        moby_pitch = func_0038D160(func_0038CF38(pp, &moby_pos), moby_pos.z - pp->z);
        yaw_offset = func_0038DBA0(*yaw, moby_yaw);
        distance = func_0038CF00(pp, &moby_pos);
        if (D_L35_001D673C != 0 || (h2 = D_001A4BE0, *(s16 *)(h2 + 0x368) != 0) || D_L35_001D6740 != 0) {
            if (distance < 2.5f) {
                h3 = D_001A4BE0;
                vec_sub_ab(&v250, &moby->pos, &(*(S_37CAB8m **)(h3 + 0x25C0))->pos);
                d = func_0038CE68(&v250, &(*(S_37CAB8m **)(h3 + 0x25C0))->xE0);
                if (__builtin_fabsf(d) < 2.0f) {
                    func_0038CE20(&v260, &(*(S_37CAB8m **)(h3 + 0x25C0))->xE0, d);
                    vec_sub_ab(&v250, &v250, &v260);
                    w = func_0038CE68(&v250, &(*(S_37CAB8m **)(h3 + 0x25C0))->xC0);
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
                if (func_0038DBA0((*(S_37CAB8m **)(h2 + 0x25C0))->xF8,
                                  func_0038D160(moby->pos.x - *(f32 *)(h2 + 0x80),
                                                moby->pos.y - *(f32 *)(h2 + 0x84))) < 1.0471976f) {
                    if (__builtin_fabsf(pp->z - moby_pos.z) < 2.0f) {
                        accept = 1;
                    }
                }
            }
        }
        if (accept != 0 && (h4 = D_001A4BE0, func_003D3CB0(pp, &moby_pos, 6, *(S_37CAB8m **)(h4 + 0x25C0), 0) == 0)) {
            *pitch = -moby_pitch;
            target = moby;
            *yaw = moby_yaw;
            break;
        }
        if (best_distance < distance && moby != ((S_37CAB8m **)pvars)[4]) {
            continue;
        }
        if (D_L35_001DE084 < distance) {
            continue;
        }
        h5 = D_001A4BE0;
        func_00382760(&v240, distance, *yaw, *pitch + *(f32 *)(h5 + 0x344) * 0.5f);
        vec_add_ab(&v240, &v240, pp);
        off_angle = func_0038D0C8(func_0038CF00(&v240, &moby_pos) / (distance + distance));
        off_angle = off_angle + off_angle;
        if (D_L35_001DE080 * 0.017453292f < off_angle) {
            record = func_00382348(moby);
            if (record != 0) {
                w = record->xA;
                w *= 0.125f;
                c = func_0038D0C8(w / distance);
                if (w < distance) {
                    off_angle -= c;
                    if (off_angle < 0.0f) {
                        off_angle = 0.0f;
                    }
                }
            }
        }
        if (!(off_angle < D_L35_001DE080 * 0.017453292f)) {
            continue;
        }
        accept = 1;
        v250 = *pp;
        tries = 0;
        while (func_003D3CB0(&v250, &moby_pos, 6, shooter, 0) != 0 && ++tries < 7) {
            blocker = D_L35_001E92D8[0];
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
                if (blocker == moby) {
                    break;
                }
            }
            accept = 0;
            break;
        }
        if (accept != 0) {
            *pitch = -moby_pitch;
            best_distance = distance;
            if (yaw_offset < 0.17453292f) {
                *yaw = moby_yaw;
            }
            target = moby;
            if (moby == ((S_37CAB8m **)pvars)[4]) {
                return target;
            }
        }
    }
    /* Restore the collision switched off to trace through these mobys. */
    for (k = 0; k < passed_count; k++) {
        passed[k]->x98 = passed[k]->x24->x10;
    }
    return target;
}
/* localdecomp:end func_L35_0037CAB8 */
