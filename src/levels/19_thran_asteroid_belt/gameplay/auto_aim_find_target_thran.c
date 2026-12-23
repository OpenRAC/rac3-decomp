#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L19_00385E00 */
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

__asm__(".extern D_L19_001DDE14, 4");
__asm__(".extern D_L19_001DDE10, 4");
extern u8 hero[];
extern f32 auto_aim_max_range_thran;
extern f32 auto_aim_cone_degrees;
extern s32 level_custom_gravity;
extern s32 D_L19_001D6780;
extern S_372D20m *auto_aim_candidates[];
extern S_372D20m *coll_hit_moby[];
extern vu0_v4 coll_hit_point_thran[];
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

/* Picks the moby to aim at from a point: one close in front of the hero with a clear line,
   otherwise the nearest one within the range and cone limits. Returns it (or 0) and writes the
   pitch to it, and the yaw in most cases. */
S_372D20m *auto_aim_find_target_thran(S_372D20m *shooter, vu0_v4 *from, f32 *yaw, f32 *pitch) {
    vu0_v4 eye;
    vu0_v4 half_up;
    vu0_v4 hero_centre;
    S_372D20m *ducks[0x80];
    vu0_v4 aim_point;
    vu0_v4 probe;
    vu0_v4 delta;
    vu0_v4 up_part;
    f32 best_distance;
    void *pvars;
    S_372D20m *found;
    S_372D20m *moby;
    S_372D20m *blocker;
    S_372D20r *record;
    s32 duck_count;
    s32 i;
    s32 tries;
    s32 k;
    s32 ok;
    f32 aim_yaw;
    f32 aim_pitch;
    f32 yaw_error;
    f32 distance;
    f32 height;
    f32 length;
    f32 angle_error;
    f32 w;
    f32 size_angle;
    vu0_v4 *eye_ptr;
    u8 *h1;
    u8 *h2;
    u8 *h3;
    u8 *h4;
    u8 *h5;

    eye_ptr = &eye;
    h1 = hero;
    *eye_ptr = *from;
    best_distance = auto_aim_max_range_thran;
    pvars = shooter->x68;
    found = 0;
    vec_scale(&half_up, &(*(S_372D20m **)(h1 + 0x25C0))->xE0, 0.5f);
    vec_add_ba(&hero_centre, &(*(S_372D20m **)(h1 + 0x25C0))->pos, &half_up);
    if (coll_line(&hero_centre, eye_ptr, 6, *(S_372D20m **)(h1 + 0x25C0), 0) != 0) {
        *eye_ptr = coll_hit_point_thran[0];
        return 0;
    }
    duck_count = 0;
    for (i = 0; (moby = auto_aim_candidates[i]) != 0; i++) {
        vu0_v4 *hit = coll_hit_point_thran;

        if (moby->x20 == 0xFE) {
            continue;
        }
        if (moby->x20 == 0xFD) {
            continue;
        }
        if (moby->xAA == 0x1BC3 || moby->xAA == 0x189B || moby->xAA == 0x1D3E || moby->xAA == 0x1A90) {
            continue;
        }
        aim_point = moby->pos;
        record = moby_damage_record(moby);
        if (record == 0 || record->xE == 3) {
            continue;
        }
        vec_scale(&probe, &moby->xE0, record->x10);
        vec_add_ab(&aim_point, &aim_point, &probe);
        if (moby == 0 || moby->x24 == 0 || moby->x24->x46 != 5) {
            continue;
        }
        ok = 0;
        aim_yaw = fast_atan2(aim_point.x - eye_ptr->x, aim_point.y - eye_ptr->y);
        aim_pitch = fast_atan2(vec_distance_xy(eye_ptr, &aim_point), aim_point.z - eye_ptr->z);
        yaw_error = angle_between(*yaw, aim_yaw);
        distance = vec_distance(eye_ptr, &aim_point);
        if (level_custom_gravity != 0 || (h2 = hero, *(s16 *)(h2 + 0x368) != 0) || D_L19_001D6780 != 0) {
            if (distance < 2.5f) {
                h3 = hero;
                vec_sub_ab(&delta, &moby->pos, &(*(S_372D20m **)(h3 + 0x25C0))->pos);
                height = vec3_dot(&delta, &(*(S_372D20m **)(h3 + 0x25C0))->xE0);
                if (__builtin_fabsf(height) < 2.0f) {
                    vec_scale(&up_part, &(*(S_372D20m **)(h3 + 0x25C0))->xE0, height);
                    vec_sub_ab(&delta, &delta, &up_part);
                    w = vec3_dot(&delta, &(*(S_372D20m **)(h3 + 0x25C0))->xC0);
                    length = vec_length(&delta);
                    if (length != 0.0f) {
                        if (1.5707964f - fast_asin(w / length) < 1.0471976f) {
                            ok = 1;
                        }
                    }
                }
            }
        } else {
            if (distance < 2.5f) {
                if (angle_between((*(S_372D20m **)(h2 + 0x25C0))->xF8,
                                  fast_atan2(moby->pos.x - *(f32 *)(h2 + 0x80),
                                                moby->pos.y - *(f32 *)(h2 + 0x84))) < 1.0471976f) {
                    if (__builtin_fabsf(eye_ptr->z - aim_point.z) < 2.0f) {
                        ok = 1;
                    }
                }
            }
        }
        if (ok != 0 && (h4 = hero, coll_line(eye_ptr, &aim_point, 6, *(S_372D20m **)(h4 + 0x25C0), 0) == 0)) {
            *pitch = -aim_pitch;
            found = moby;
            *yaw = aim_yaw;
            break;
        }
        if (best_distance < distance && moby != ((S_372D20m **)pvars)[4]) {
            continue;
        }
        if (auto_aim_max_range_thran < distance) {
            continue;
        }
        h5 = hero;
        dir_from_angles(&probe, distance, *yaw, *pitch + *(f32 *)(h5 + 0x344) * 0.5f);
        vec_add_ab(&probe, &probe, eye_ptr);
        angle_error = fast_asin(vec_distance(&probe, &aim_point) / (distance + distance));
        angle_error = angle_error + angle_error;
        if (auto_aim_cone_degrees * 0.017453292f < angle_error) {
            record = moby_damage_record(moby);
            if (record != 0) {
                w = record->xA;
                w *= 0.125f;
                size_angle = fast_asin(w / distance);
                if (w < distance) {
                    angle_error -= size_angle;
                    if (angle_error < 0.0f) {
                        angle_error = 0.0f;
                    }
                }
            }
        }
        if (!(angle_error < auto_aim_cone_degrees * 0.017453292f)) {
            continue;
        }
        ok = 1;
        delta = *eye_ptr;
        tries = 0;
        while (coll_line(&delta, &aim_point, 6, shooter, 0) != 0 && ++tries < 7) {
            blocker = coll_hit_moby[0];
            if (blocker != 0) {
                if (blocker->xAA == 0x1BC3 || blocker->xAA == 0x189B || blocker->xAA == 0x1D3E) {
                    ducks[duck_count++] = blocker;
                    blocker->x98 = 0;
                    if (duck_count >= 0x80) {
                        break;
                    }
                    delta = *hit;
                    continue;
                }
                if (blocker == moby) {
                    break;
                }
            }
            ok = 0;
            break;
        }
        if (ok != 0) {
            *pitch = -aim_pitch;
            best_distance = distance;
            if (yaw_error < 0.17453292f) {
                *yaw = aim_yaw;
            }
            found = moby;
            if (moby == ((S_372D20m **)pvars)[4]) {
                return found;
            }
        }
    }
    /* Ducks in the way had their collision cleared so that the line test passes through them;
       put it back. */
    for (k = 0; k < duck_count; k++) {
        ducks[k]->x98 = ducks[k]->x24->x10;
    }
    return found;
}
/* localdecomp:end func_L19_00385E00 */
