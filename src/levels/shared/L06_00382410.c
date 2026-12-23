#include "common.h"

/* localdecomp:start func_L06_00382410 */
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
    void *collision;
    u8 pad9C[0xAA - 0x9C];
    s16 class_id;
    u8 padAC[0xC0 - 0xAC];
    vu0_v4 xC0;
    vu0_v4 xD0;
    vu0_v4 xE0;
    f32 xF0;
    f32 xF4;
    f32 xF8;
} S_372D20m;

__asm__(".extern D_L06_001DD944, 4");
__asm__(".extern D_L06_001DD940, 4");
extern u8 D_001A4BE0[];
extern f32 D_L06_001DD944;
extern f32 D_L06_001DD940;
extern s32 D_L06_001D673C;
extern s32 D_L06_001D6740;
extern S_372D20m *D_L06_0021BCA0[];
extern S_372D20m *D_L06_001E8458[];
extern vu0_v4 D_L06_001E8460[];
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

/* Auto-aim target search: looks for the best enemy to aim at from the point from, within a
   maximum distance and angle and with a clear line of sight. Returns the target or 0, and on
   success writes its direction to *yaw and *pitch. */
S_372D20m *func_L06_00382410(S_372D20m *self, vu0_v4 *from, f32 *yaw, f32 *pitch) {
    vu0_v4 pos;
    vu0_v4 half_height;
    vu0_v4 to;
    S_372D20m *skipped[0x80];
    vu0_v4 moby_pos;
    vu0_v4 v240;
    vu0_v4 v250;
    vu0_v4 v260;
    f32 best_distance;
    void *x68;
    S_372D20m *target;
    S_372D20m *moby;
    S_372D20m *blocker;
    S_372D20r *damage_record;
    s32 skipped_count;
    s32 i;
    s32 j;
    s32 k;
    s32 usable;
    f32 target_yaw;
    f32 target_pitch;
    f32 yaw_diff;
    f32 dist;
    f32 d;
    f32 len;
    f32 aim_error;
    f32 w;
    f32 c;
    vu0_v4 *origin;
    u8 *h1;
    u8 *h2;
    u8 *h3;
    u8 *h4;
    u8 *h5;

    origin = &pos;
    h1 = D_001A4BE0;
    *origin = *from;
    best_distance = D_L06_001DD944;
    x68 = self->x68;
    target = 0;
    func_0038CE20(&half_height, &(*(S_372D20m **)(h1 + 0x25C0))->xE0, 0.5f);
    vec_add_ba(&to, &(*(S_372D20m **)(h1 + 0x25C0))->pos, &half_height);
    if (func_003D3CB0(&to, origin, 6, *(S_372D20m **)(h1 + 0x25C0), 0) != 0) {
        *origin = D_L06_001E8460[0];
        return 0;
    }
    skipped_count = 0;
    for (i = 0; (moby = D_L06_0021BCA0[i]) != 0; i++) {
        vu0_v4 *hit = D_L06_001E8460;

        if (moby->x20 == 0xFE) {
            continue;
        }
        if (moby->x20 == 0xFD) {
            continue;
        }
        if (moby->class_id == 0x1BC3 || moby->class_id == 0x189B || moby->class_id == 0x1D3E || moby->class_id == 0x1A90) {
            continue;
        }
        moby_pos = moby->pos;
        damage_record = func_00382348(moby);
        if (damage_record == 0 || damage_record->xE == 3) {
            continue;
        }
        func_0038CE20(&v240, &moby->xE0, damage_record->x10);
        vec_add_ab(&moby_pos, &moby_pos, &v240);
        if (moby == 0 || moby->x24 == 0 || moby->x24->x46 != 5) {
            continue;
        }
        usable = 0;
        target_yaw = func_0038D160(moby_pos.x - origin->x, moby_pos.y - origin->y);
        target_pitch = func_0038D160(func_0038CF38(origin, &moby_pos), moby_pos.z - origin->z);
        yaw_diff = func_0038DBA0(*yaw, target_yaw);
        dist = func_0038CF00(origin, &moby_pos);
        if (D_L06_001D673C != 0 || (h2 = D_001A4BE0, *(s16 *)(h2 + 0x368) != 0) || D_L06_001D6740 != 0) {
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
                            usable = 1;
                        }
                    }
                }
            }
        } else {
            if (dist < 2.5f) {
                if (func_0038DBA0((*(S_372D20m **)(h2 + 0x25C0))->xF8,
                                  func_0038D160(moby->pos.x - *(f32 *)(h2 + 0x80),
                                                moby->pos.y - *(f32 *)(h2 + 0x84))) < 1.0471976f) {
                    if (__builtin_fabsf(origin->z - moby_pos.z) < 2.0f) {
                        usable = 1;
                    }
                }
            }
        }
        if (usable != 0 && (h4 = D_001A4BE0, func_003D3CB0(origin, &moby_pos, 6, *(S_372D20m **)(h4 + 0x25C0), 0) == 0)) {
            *pitch = -target_pitch;
            target = moby;
            *yaw = target_yaw;
            break;
        }
        if (best_distance < dist && moby != ((S_372D20m **)x68)[4]) {
            continue;
        }
        if (D_L06_001DD944 < dist) {
            continue;
        }
        h5 = D_001A4BE0;
        func_00382760(&v240, dist, *yaw, *pitch + *(f32 *)(h5 + 0x344) * 0.5f);
        vec_add_ab(&v240, &v240, origin);
        aim_error = func_0038D0C8(func_0038CF00(&v240, &moby_pos) / (dist + dist));
        aim_error = aim_error + aim_error;
        if (D_L06_001DD940 * 0.017453292f < aim_error) {
            damage_record = func_00382348(moby);
            if (damage_record != 0) {
                w = damage_record->xA;
                w *= 0.125f;
                c = func_0038D0C8(w / dist);
                if (w < dist) {
                    aim_error -= c;
                    if (aim_error < 0.0f) {
                        aim_error = 0.0f;
                    }
                }
            }
        }
        if (!(aim_error < D_L06_001DD940 * 0.017453292f)) {
            continue;
        }
        usable = 1;
        v250 = *origin;
        j = 0;
        while (func_003D3CB0(&v250, &moby_pos, 6, self, 0) != 0 && ++j < 7) {
            blocker = D_L06_001E8458[0];
            if (blocker != 0) {
                if (blocker->class_id == 0x1BC3 || blocker->class_id == 0x189B || blocker->class_id == 0x1D3E) {
                    skipped[skipped_count++] = blocker;
                    blocker->collision = 0;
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
            usable = 0;
            break;
        }
        if (usable != 0) {
            *pitch = -target_pitch;
            best_distance = dist;
            if (yaw_diff < 0.17453292f) {
                *yaw = target_yaw;
            }
            target = moby;
            if (moby == ((S_372D20m **)x68)[4]) {
                return target;
            }
        }
    }
    for (k = 0; k < skipped_count; k++) {
        skipped[k]->collision = skipped[k]->x24->x10;
    }
    return target;
}
/* localdecomp:end func_L06_00382410 */
