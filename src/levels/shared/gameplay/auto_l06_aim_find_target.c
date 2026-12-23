#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_06.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_06.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l06_001e8458.h"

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
} AutoAimMobyClass;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 x20;
    u8 pad21[0x24 - 0x21];
    AutoAimMobyClass *x24;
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
extern u8 hero[];
extern f32 auto_aim_max_distance;
extern f32 auto_aim_max_angle_degrees;
extern s32 D_L06_001D673C;
extern s32 D_L06_001D6740;
extern S_372D20m *auto_aim_candidate_mobys[];
extern S_372D20m *coll_hit_moby[];
extern vu0_v4 coll_hit_point_phoenix_attack[];
extern void vec_scale(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern S_372D20r *moby_damage_record(void *);
extern f32 fast_atan2(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern f32 angle_between(f32, f32);
extern f32 vec_distance(void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern f32 fast_asin(f32);
extern void dir_from_angles(void *, f32, f32, f32);

/* Auto-aim target search: looks for the best enemy to aim at from the point from, within a
   maximum distance and angle and with a clear line of sight. Returns the target or 0, and on
   success writes its direction to *yaw and *pitch. */
S_372D20m *auto_l06_aim_find_target(S_372D20m *self, vu0_v4 *from, f32 *yaw, f32 *pitch) {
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
    h1 = hero;
    *origin = *from;
    best_distance = auto_aim_max_distance;
    x68 = self->x68;
    target = 0;
    vec_scale(&half_height, &(*(S_372D20m **)(h1 + 0x25C0))->xE0, 0.5f);
    vec_add_ba(&to, &(*(S_372D20m **)(h1 + 0x25C0))->pos, &half_height);
    if (coll_line(&to, origin, 6, *(S_372D20m **)(h1 + 0x25C0), 0) != 0) {
        *origin = coll_hit_point_phoenix_attack[0];
        return 0;
    }
    skipped_count = 0;
    for (i = 0; (moby = auto_aim_candidate_mobys[i]) != 0; i++) {
        vu0_v4 *hit = coll_hit_point_phoenix_attack;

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
        damage_record = moby_damage_record(moby);
        if (damage_record == 0 || damage_record->xE == 3) {
            continue;
        }
        vec_scale(&v240, &moby->xE0, damage_record->x10);
        vec_add_ab(&moby_pos, &moby_pos, &v240);
        if (moby == 0 || moby->x24 == 0 || moby->x24->x46 != 5) {
            continue;
        }
        usable = 0;
        target_yaw = fast_atan2(moby_pos.x - origin->x, moby_pos.y - origin->y);
        target_pitch = fast_atan2(vec_distance_xy(origin, &moby_pos), moby_pos.z - origin->z);
        yaw_diff = angle_between(*yaw, target_yaw);
        dist = vec_distance(origin, &moby_pos);
        if (D_L06_001D673C != 0 || (h2 = hero, *(s16 *)(h2 + 0x368) != 0) || D_L06_001D6740 != 0) {
            if (dist < 2.5f) {
                h3 = hero;
                vec_sub_ab(&v250, &moby->pos, &(*(S_372D20m **)(h3 + 0x25C0))->pos);
                d = vec3_dot(&v250, &(*(S_372D20m **)(h3 + 0x25C0))->xE0);
                if (__builtin_fabsf(d) < 2.0f) {
                    vec_scale(&v260, &(*(S_372D20m **)(h3 + 0x25C0))->xE0, d);
                    vec_sub_ab(&v250, &v250, &v260);
                    w = vec3_dot(&v250, &(*(S_372D20m **)(h3 + 0x25C0))->xC0);
                    len = vec_length(&v250);
                    if (len != 0.0f) {
                        if (1.5707964f - fast_asin(w / len) < 1.0471976f) {
                            usable = 1;
                        }
                    }
                }
            }
        } else {
            if (dist < 2.5f) {
                if (angle_between((*(S_372D20m **)(h2 + 0x25C0))->xF8,
                                  fast_atan2(moby->pos.x - *(f32 *)(h2 + 0x80),
                                                moby->pos.y - *(f32 *)(h2 + 0x84))) < 1.0471976f) {
                    if (__builtin_fabsf(origin->z - moby_pos.z) < 2.0f) {
                        usable = 1;
                    }
                }
            }
        }
        if (usable != 0 && (h4 = hero, coll_line(origin, &moby_pos, 6, *(S_372D20m **)(h4 + 0x25C0), 0) == 0)) {
            *pitch = -target_pitch;
            target = moby;
            *yaw = target_yaw;
            break;
        }
        if (best_distance < dist && moby != ((S_372D20m **)x68)[4]) {
            continue;
        }
        if (auto_aim_max_distance < dist) {
            continue;
        }
        h5 = hero;
        dir_from_angles(&v240, dist, *yaw, *pitch + *(f32 *)(h5 + 0x344) * 0.5f);
        vec_add_ab(&v240, &v240, origin);
        aim_error = fast_asin(vec_distance(&v240, &moby_pos) / (dist + dist));
        aim_error = aim_error + aim_error;
        if (auto_aim_max_angle_degrees * 0.017453292f < aim_error) {
            damage_record = moby_damage_record(moby);
            if (damage_record != 0) {
                w = damage_record->xA;
                w *= 0.125f;
                c = fast_asin(w / dist);
                if (w < dist) {
                    aim_error -= c;
                    if (aim_error < 0.0f) {
                        aim_error = 0.0f;
                    }
                }
            }
        }
        if (!(aim_error < auto_aim_max_angle_degrees * 0.017453292f)) {
            continue;
        }
        usable = 1;
        v250 = *origin;
        j = 0;
        while (coll_line(&v250, &moby_pos, 6, self, 0) != 0 && ++j < 7) {
            blocker = coll_hit_moby[0];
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
