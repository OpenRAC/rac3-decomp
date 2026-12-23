#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_28.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_28.h"
#include "names/levels/level_36.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L28_0036CF48 */
#include "vu0.h"
typedef struct {
    u8 pad0[0xA];
    u8 xA;
    u8 padB[0xE - 0xB];
    u8 xE;
    u8 padF;
    f32 aim_height;
} S_372D20r;

typedef struct {
    u8 pad0[0x10];
    void *collision;
    u8 pad14[0x46 - 0x14];
    u8 category;
} AimMobyClass;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0x24 - 0x21];
    AimMobyClass *pclass;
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
} S_372D20m;

__asm__(".extern D_L28_001DD4F4, 4");
__asm__(".extern D_L28_001DD4F0, 4");
extern u8 hero[];
extern f32 aim_cone_search_range;
extern f32 aim_cone_search_angle;
extern s32 level_custom_gravity;
extern s32 gravity_cylinder_mode;
extern S_372D20m *aim_search_mobys[];
extern S_372D20m *coll_hit_moby[];
extern vu0_v4 coll_hit_point_l28[];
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

/* from this repo's `aim_cone_target_search` (its twin) */
/* Picks an auto-aim target near *yaw and *pitch as seen from `origin`: a very close moby in
   front of the hero at once, otherwise the nearest inside the aim cone with a clear line. Writes
   the angles to it and returns the moby, or 0. */
S_372D20m *aim_l28_cone_target_search(S_372D20m *self, vu0_v4 *origin, f32 *yaw, f32 *pitch) {
    vu0_v4 pos;
    vu0_v4 hero_offset;
    vu0_v4 hero_point;
    S_372D20m *see_through[0x80];
    vu0_v4 target_pos;
    vu0_v4 v240;
    vu0_v4 v250;
    vu0_v4 v260;
    f32 best_distance;
    void *pvars;
    S_372D20m *found;
    S_372D20m *moby;
    S_372D20m *blocker;
    S_372D20r *record;
    s32 see_through_count;
    s32 i;
    s32 j;
    s32 k;
    s32 accept;
    f32 target_yaw;
    f32 target_pitch;
    f32 yaw_diff;
    f32 distance;
    f32 d;
    f32 length;
    f32 angle;
    f32 w;
    f32 angular_radius;
    vu0_v4 *ray_origin;
    u8 *hero_base;
    u8 *hero_mode;
    u8 *hero_near;
    u8 *hero_sight;
    u8 *hero_arc;

    ray_origin = &pos;
    hero_base = hero;
    *ray_origin = *origin;
    best_distance = aim_cone_search_range;
    pvars = self->pvars;
    found = 0;
    vec_scale(&hero_offset, &(*(S_372D20m **)(hero_base + 0x25C0))->up, 0.5f);
    vec_add_ba(&hero_point, &(*(S_372D20m **)(hero_base + 0x25C0))->pos, &hero_offset);
    if (coll_line(&hero_point, ray_origin, 6, *(S_372D20m **)(hero_base + 0x25C0), 0) != 0) {
        *ray_origin = coll_hit_point_l28[0];
        return 0;
    }
    see_through_count = 0;
    for (i = 0; (moby = aim_search_mobys[i]) != 0; i++) {
        vu0_v4 *hit = coll_hit_point_l28;

        if (moby->state == 0xFE) {
            continue;
        }
        if (moby->state == 0xFD) {
            continue;
        }
        if (moby->class_id == 0x1BC3 || moby->class_id == 0x189B || moby->class_id == 0x1D3E || moby->class_id == 0x1A90) {
            continue;
        }
        target_pos = moby->pos;
        record = moby_damage_record(moby);
        if (record == 0 || record->xE == 3) {
            continue;
        }
        vec_scale(&v240, &moby->up, record->aim_height);
        vec_add_ab(&target_pos, &target_pos, &v240);
        if (moby == 0 || moby->pclass == 0 || moby->pclass->category != 5) {
            continue;
        }
        accept = 0;
        target_yaw = fast_atan2(target_pos.x - ray_origin->x, target_pos.y - ray_origin->y);
        target_pitch = fast_atan2(vec_distance_xy(ray_origin, &target_pos), target_pos.z - ray_origin->z);
        yaw_diff = angle_between(*yaw, target_yaw);
        distance = vec_distance(ray_origin, &target_pos);
        if (level_custom_gravity != 0 || (hero_mode = hero, *(s16 *)(hero_mode + 0x368) != 0) || gravity_cylinder_mode != 0) {
            if (distance < 2.5f) {
                hero_near = hero;
                vec_sub_ab(&v250, &moby->pos, &(*(S_372D20m **)(hero_near + 0x25C0))->pos);
                d = vec3_dot(&v250, &(*(S_372D20m **)(hero_near + 0x25C0))->up);
                if (__builtin_fabsf(d) < 2.0f) {
                    vec_scale(&v260, &(*(S_372D20m **)(hero_near + 0x25C0))->up, d);
                    vec_sub_ab(&v250, &v250, &v260);
                    w = vec3_dot(&v250, &(*(S_372D20m **)(hero_near + 0x25C0))->forward);
                    length = vec_length(&v250);
                    if (length != 0.0f) {
                        if (1.5707964f - fast_asin(w / length) < 1.0471976f) {
                            accept = 1;
                        }
                    }
                }
            }
        } else {
            if (distance < 2.5f) {
                if (angle_between((*(S_372D20m **)(hero_mode + 0x25C0))->yaw,
                                  fast_atan2(moby->pos.x - *(f32 *)(hero_mode + 0x80),
                                                moby->pos.y - *(f32 *)(hero_mode + 0x84))) < 1.0471976f) {
                    if (__builtin_fabsf(ray_origin->z - target_pos.z) < 2.0f) {
                        accept = 1;
                    }
                }
            }
        }
        if (accept != 0 && (hero_sight = hero, coll_line(ray_origin, &target_pos, 6, *(S_372D20m **)(hero_sight + 0x25C0), 0) == 0)) {
            *pitch = -target_pitch;
            found = moby;
            *yaw = target_yaw;
            break;
        }
        if (best_distance < distance && moby != ((S_372D20m **)pvars)[4]) {
            continue;
        }
        if (aim_cone_search_range < distance) {
            continue;
        }
        hero_arc = hero;
        dir_from_angles(&v240, distance, *yaw, *pitch + *(f32 *)(hero_arc + 0x344) * 0.5f);
        vec_add_ab(&v240, &v240, ray_origin);
        angle = fast_asin(vec_distance(&v240, &target_pos) / (distance + distance));
        angle = angle + angle;
        if (aim_cone_search_angle * 0.017453292f < angle) {
            record = moby_damage_record(moby);
            if (record != 0) {
                w = record->xA;
                w *= 0.125f;
                angular_radius = fast_asin(w / distance);
                if (w < distance) {
                    angle -= angular_radius;
                    if (angle < 0.0f) {
                        angle = 0.0f;
                    }
                }
            }
        }
        if (!(angle < aim_cone_search_angle * 0.017453292f)) {
            continue;
        }
        accept = 1;
        v250 = *ray_origin;
        j = 0;
        while (coll_line(&v250, &target_pos, 6, self, 0) != 0 && ++j < 7) {
            blocker = coll_hit_moby[0];
            if (blocker != 0) {
                if (blocker->class_id == 0x1BC3 || blocker->class_id == 0x189B || blocker->class_id == 0x1D3E) {
                    see_through[see_through_count++] = blocker;
                    blocker->collision = 0;
                    if (see_through_count >= 0x80) {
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
            *pitch = -target_pitch;
            best_distance = distance;
            if (yaw_diff < 0.17453292f) {
                *yaw = target_yaw;
            }
            found = moby;
            if (moby == ((S_372D20m **)pvars)[4]) {
                return found;
            }
        }
    }
    for (k = 0; k < see_through_count; k++) {
        /* Give back the collision of the mobys the sight line was allowed to pass through. */
        see_through[k]->collision = see_through[k]->pclass->collision;
    }
    return found;
}
/* localdecomp:end func_L28_0036CF48 */
