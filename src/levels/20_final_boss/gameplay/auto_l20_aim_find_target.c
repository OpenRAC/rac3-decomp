#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_20.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/level_35.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L20_00388080 */
#include "vu0.h"
typedef struct {
    u8 pad0[0xA];
    u8 radius;
    u8 padB[0xE - 0xB];
    u8 xE;
    u8 padF;
    f32 aim_height;
} S_388080r;

typedef struct {
    u8 pad0[0x10];
    void *x10;
    u8 pad14[0x46 - 0x14];
    u8 x46;
} AutoAimMobyClass;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0x24 - 0x21];
    AutoAimMobyClass *class_data;
    u8 pad28[0x68 - 0x28];
    void *pvars;
    u8 pad6C[0x98 - 0x6C];
    void *collision;
    u8 pad9C[0xAA - 0x9C];
    s16 class_id;
    u8 padAC[0xC0 - 0xAC];
    vu0_v4 forward;
    vu0_v4 xD0;
    vu0_v4 up;
    f32 xF0;
    f32 xF4;
    f32 yaw;
} S_388080m;

__asm__(".extern D_L20_001DDAC4, 4");
__asm__(".extern D_L20_001DDAC0, 4");
extern u8 hero[];
extern f32 auto_aim_max_distance;
extern f32 auto_aim_cone_degrees;
extern s32 D_L20_001D673C;
extern s32 D_L20_001D6740;
extern S_388080m *auto_aim_candidate_mobys[];
extern S_388080m *final_boss_coll_hit_moby[];
extern vu0_v4 final_boss_coll_hit_point[];
extern void vec_scale(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern S_388080r *moby_damage_record(void *);
extern f32 fast_atan2(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern f32 angle_between(f32, f32);
extern f32 vec_distance(void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern f32 fast_asin(f32);
extern void dir_from_angles(void *, f32, f32, f32);

/* from its matched twin `aim_l35_cone_target_search` (level 35) */
/* Picks an auto-aim target as seen from origin, updates yaw and pitch toward it and returns it,
   or 0. An enemy within 2.5 units in front of the hero wins at once if it is in line of sight;
   otherwise the nearest visible one in range and inside the aim cone is taken, and the current
   target (pvar +0x10) is preferred. Returns 0 at once if a wall separates the hero from origin. */
S_388080m *auto_l20_aim_find_target(S_388080m *moby, vu0_v4 *origin, f32 *yaw, f32 *pitch) {
    vu0_v4 pos;
    vu0_v4 eye_offset;
    vu0_v4 hero_eye;
    S_388080m *see_through[0x80];
    vu0_v4 target_pos;
    vu0_v4 aim_point;
    vu0_v4 delta;
    vu0_v4 vertical_part;
    f32 best_distance;
    void *pvars;
    S_388080m *found;
    S_388080m *candidate;
    S_388080m *blocker;
    S_388080r *record;
    s32 see_through_count;
    s32 i;
    s32 j;
    s32 k;
    s32 usable;
    f32 target_yaw;
    f32 target_pitch;
    f32 yaw_diff;
    f32 distance;
    f32 height_diff;
    f32 len;
    f32 aim_angle;
    f32 w;
    f32 radius_angle;
    vu0_v4 *origin_copy;
    u8 *h1;
    u8 *h2;
    u8 *h3;
    u8 *h4;
    u8 *h5;

    origin_copy = &pos;
    h1 = hero;
    *origin_copy = *origin;
    best_distance = auto_aim_max_distance;
    pvars = moby->pvars;
    found = 0;
    vec_scale(&eye_offset, &(*(S_388080m **)(h1 + 0x25C0))->up, 0.5f);
    vec_add_ba(&hero_eye, &(*(S_388080m **)(h1 + 0x25C0))->pos, &eye_offset);
    if (coll_line(&hero_eye, origin_copy, 6, *(S_388080m **)(h1 + 0x25C0), 0) != 0) {
        *origin_copy = final_boss_coll_hit_point[0];
        return 0;
    }
    see_through_count = 0;
    for (i = 0; (candidate = auto_aim_candidate_mobys[i]) != 0; i++) {
        vu0_v4 *hit = final_boss_coll_hit_point;

        if (candidate->state == 0xFE) {
            continue;
        }
        if (candidate->state == 0xFD) {
            continue;
        }
        if (candidate->class_id == 0x1BC3 || candidate->class_id == 0x189B || candidate->class_id == 0x1D3E || candidate->class_id == 0x1A90) {
            continue;
        }
        target_pos = candidate->pos;
        record = moby_damage_record(candidate);
        if (record == 0 || record->xE == 3) {
            continue;
        }
        vec_scale(&aim_point, &candidate->up, record->aim_height);
        vec_add_ab(&target_pos, &target_pos, &aim_point);
        if (candidate == 0 || candidate->class_data == 0 || candidate->class_data->x46 != 5) {
            continue;
        }
        usable = 0;
        target_yaw = fast_atan2(target_pos.x - origin_copy->x, target_pos.y - origin_copy->y);
        target_pitch = fast_atan2(vec_distance_xy(origin_copy, &target_pos), target_pos.z - origin_copy->z);
        yaw_diff = angle_between(*yaw, target_yaw);
        distance = vec_distance(origin_copy, &target_pos);
        if (D_L20_001D673C != 0 || (h2 = hero, *(s16 *)(h2 + 0x368) != 0) || D_L20_001D6740 != 0) {
            if (distance < 2.5f) {
                h3 = hero;
                vec_sub_ab(&delta, &candidate->pos, &(*(S_388080m **)(h3 + 0x25C0))->pos);
                height_diff = vec3_dot(&delta, &(*(S_388080m **)(h3 + 0x25C0))->up);
                if (__builtin_fabsf(height_diff) < 2.0f) {
                    vec_scale(&vertical_part, &(*(S_388080m **)(h3 + 0x25C0))->up, height_diff);
                    vec_sub_ab(&delta, &delta, &vertical_part);
                    w = vec3_dot(&delta, &(*(S_388080m **)(h3 + 0x25C0))->forward);
                    len = vec_length(&delta);
                    if (len != 0.0f) {
                        if (1.5707964f - fast_asin(w / len) < 1.0471976f) {
                            usable = 1;
                        }
                    }
                }
            }
        } else {
            if (distance < 2.5f) {
                if (angle_between((*(S_388080m **)(h2 + 0x25C0))->yaw,
                                  fast_atan2(candidate->pos.x - *(f32 *)(h2 + 0x80),
                                                candidate->pos.y - *(f32 *)(h2 + 0x84))) < 1.0471976f) {
                    if (__builtin_fabsf(origin_copy->z - target_pos.z) < 2.0f) {
                        usable = 1;
                    }
                }
            }
        }
        if (usable != 0 && (h4 = hero, coll_line(origin_copy, &target_pos, 6, *(S_388080m **)(h4 + 0x25C0), 0) == 0)) {
            *pitch = -target_pitch;
            found = candidate;
            *yaw = target_yaw;
            break;
        }
        if (best_distance < distance && candidate != ((S_388080m **)pvars)[4]) {
            continue;
        }
        if (auto_aim_max_distance < distance) {
            continue;
        }
        h5 = hero;
        dir_from_angles(&aim_point, distance, *yaw, *pitch + *(f32 *)(h5 + 0x344) * 0.5f);
        vec_add_ab(&aim_point, &aim_point, origin_copy);
        aim_angle = fast_asin(vec_distance(&aim_point, &target_pos) / (distance + distance));
        aim_angle = aim_angle + aim_angle;
        if (auto_aim_cone_degrees * 0.017453292f < aim_angle) {
            record = moby_damage_record(candidate);
            if (record != 0) {
                w = record->radius;
                w *= 0.125f;
                radius_angle = fast_asin(w / distance);
                if (w < distance) {
                    aim_angle -= radius_angle;
                    if (aim_angle < 0.0f) {
                        aim_angle = 0.0f;
                    }
                }
            }
        }
        if (!(aim_angle < auto_aim_cone_degrees * 0.017453292f)) {
            continue;
        }
        usable = 1;
        delta = *origin_copy;
        j = 0;
        while (coll_line(&delta, &target_pos, 6, moby, 0) != 0 && ++j < 7) {
            blocker = final_boss_coll_hit_moby[0];
            if (blocker != 0) {
                if (blocker->class_id == 0x1BC3 || blocker->class_id == 0x189B || blocker->class_id == 0x1D3E) {
                    see_through[see_through_count++] = blocker;
                    blocker->collision = 0;
                    if (see_through_count >= 0x80) {
                        break;
                    }
                    delta = *hit;
                    continue;
                }
                if (blocker == candidate) {
                    break;
                }
            }
            usable = 0;
            break;
        }
        if (usable != 0) {
            *pitch = -target_pitch;
            best_distance = distance;
            if (yaw_diff < 0.17453292f) {
                *yaw = target_yaw;
            }
            found = candidate;
            if (candidate == ((S_388080m **)pvars)[4]) {
                return found;
            }
        }
    }
    /* Give back the collision taken from see-through mobys; the early return for the current
       target skips this. */
    for (k = 0; k < see_through_count; k++) {
        see_through[k]->collision = see_through[k]->class_data->x10;
    }
    return found;
}
/* localdecomp:end func_L20_00388080 */
