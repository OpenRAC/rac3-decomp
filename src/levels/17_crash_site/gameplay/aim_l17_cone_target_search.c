#include "common.h"
#include "structs/enemy.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_17.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_17.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/crash_site_records.h"

/* localdecomp:start func_L17_0037CA28 */
__asm__(".extern D_L17_001DD9B0, 4");
__asm__(".extern D_L17_001DD9B4, 4");
__asm__(".extern D_L17_001D6740, 4");
extern f32 aim_cone_angle_degrees_l17;
extern f32 aim_cone_max_distance_l17;
extern s32 gravity_cylinder_mode;
extern s32 level_custom_gravity;
extern vu0_v4 coll_hit_point_crash_site;
extern u8 *coll_hit_moby[];
extern u8 *targetable_moby_list_crash_site[];
extern struct Hero hero;
extern void vec_scale(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern struct Moby *moby_damage_record(void *);
extern f32 fast_atan2(f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern f32 angle_between(f32, f32);
extern f32 vec_distance(void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern f32 fast_asin(f32);
extern void dir_from_angles(void *, f32, f32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0xF8];
    /* 0xF8 */ f32 angle_a;
} AimL17ConeTargetSearchData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ u8 *unk_10;
} AimL17ConeTargetSearchPvars;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
} AimL17ConeTargetSearchSeeThroughUnk24;




/* Picks an auto-aim target near *yaw and *pitch as seen from the point `from`: one within 2.5
   units in front of the hero wins at once, otherwise the nearest one in range, inside the aim
   cone and in clear sight, preferring the shooter's current target (pvar +0x10). Writes the
   pitch and usually the yaw to it and returns it, or 0; 0 also when the line from the hero to
   the start point is blocked. */
u8 *aim_l17_cone_target_search(struct Moby *shooter, vu0_v4 *from, f32 *yaw, f32 *pitch) {
    vu0_v4 pos;
    vu0_v4 *ray_origin = &pos;
    vu0_v4 eye_offset;
    vu0_v4 hero_eye;
    u8 *see_through[128];
    vu0_v4 target_pos;
    vu0_v4 aim_point;
    vu0_v4 probe;
    vu0_v4 up_part;
    AimL17ConeTargetSearchPvars *pvars;
    u8 *best;
    struct Moby *moby;
    struct Moby *record;
    s32 i;
    s32 tries;
    s32 see_through_count;
    s32 state;
    s32 usable;
    f32 best_distance;
    f32 target_yaw;
    f32 target_pitch;
    f32 yaw_diff;
    f32 distance;
    f32 f;
    f32 a;
    f32 g;

    best_distance = aim_cone_max_distance_l17;
    *ray_origin = *from;
    pvars = shooter->pvar;
    best = 0;
    vec_scale(&eye_offset, &hero.body_moby->matrix[2], 0.5f);
    vec_add_ba(&hero_eye, &hero.body_moby->position, &eye_offset);
    if (coll_line(&hero_eye, ray_origin, 6, hero.body_moby, 0) != 0) {
        *ray_origin = coll_hit_point_crash_site;
        return 0;
    }
    see_through_count = 0;
    for (i = 0; (moby = targetable_moby_list_crash_site[i]) != 0; i++) {
        vu0_v4 *z = &coll_hit_point_crash_site;

        state = moby->state;
        if (state == 0xFE) {
            continue;
        }
        if (state == 0xFD) {
            continue;
        }
        if (moby->oclass == 0x1BC3 || moby->oclass == 0x189B || moby->oclass == 0x1D3E ||
            moby->oclass == 0x1A90) {
            continue;
        }
        target_pos = *(vu0_v4 *)&moby->position;
        record = moby_damage_record(moby);
        if (record == 0 || ((struct DamageRecord *)record)->life_state == 3) {
            continue;
        }
        vec_scale(&aim_point, &moby->matrix[2], ((struct DamageRecord *)record)->aim_height);
        vec_add_ab(&target_pos, &target_pos, &aim_point);
        if (moby == 0 || moby->pclass == 0 || moby->pclass->kind != 5) {
            continue;
        }
        usable = 0;
        target_yaw = fast_atan2(target_pos.x - ray_origin->x, target_pos.y - ray_origin->y);
        target_pitch = fast_atan2(vec_distance_xy(ray_origin, &target_pos), target_pos.z - ray_origin->z);
        yaw_diff = angle_between(*yaw, target_yaw);
        distance = vec_distance(ray_origin, &target_pos);
        if (level_custom_gravity != 0 || hero.gravity_boots_on != 0 || gravity_cylinder_mode != 0) {
            if (distance < 2.5f) {
                f32 d0;
                vec_sub_ab(&probe, &moby->position, &hero.body_moby->position);
                d0 = vec3_dot(&probe, &hero.body_moby->matrix[2]);
                if (__builtin_fabsf(d0) < 2.0f) {
                    vec_scale(&up_part, &hero.body_moby->matrix[2], d0);
                    vec_sub_ab(&probe, &probe, &up_part);
                    f = vec3_dot(&probe, hero.body_moby->matrix);
                    {
                        f32 d1 = vec_length(&probe);
                        if (d1 != 0.0f && 1.5707964f - fast_asin(f / d1) < DEG_TO_RAD(60.0f)) {
                            usable = 1;
                        }
                    }
                }
            }
        } else if (distance < 2.5f) {
            AimL17ConeTargetSearchData *c = (u8 *)hero.body_moby;
            a = fast_atan2(moby->position.x - hero.pos.x, moby->position.y - hero.pos.y);
            if (angle_between(c->angle_a, a) < DEG_TO_RAD(60.0f) && __builtin_fabsf(ray_origin->z - target_pos.z) < 2.0f) {
                usable = 1;
            }
        }
        if (usable != 0 && coll_line(ray_origin, &target_pos, 6, hero.body_moby, 0) == 0) {
            best = moby;
            *pitch = -target_pitch;
            *yaw = target_yaw;
            break;
        }
        if (best_distance < distance && moby != pvars->unk_10) {
            continue;
        }
        if (aim_cone_max_distance_l17 < distance) {
            continue;
        }
        dir_from_angles(&aim_point, distance, *yaw, *pitch + hero.ground_pitch * 0.5f);
        vec_add_ab(&aim_point, &aim_point, ray_origin);
        a = fast_asin(vec_distance(&aim_point, &target_pos) / (distance + distance));
        a = a + a;
        if (aim_cone_angle_degrees_l17 * DEG_TO_RAD(1.0f) < a) {
            record = moby_damage_record(moby);
            if (record != 0) {
                f = (f32)((struct DamageRecord *)record)->radius;
                f = f * 0.125f;
                g = fast_asin(f / distance);
                if (f < distance) {
                    a = a - g;
                    if (a < 0.0f) {
                        a = 0.0f;
                    }
                }
            }
        }
        if (a < aim_cone_angle_degrees_l17 * DEG_TO_RAD(1.0f)) {
            usable = 1;
            probe = *ray_origin;
            for (tries = 0; coll_line(&probe, &target_pos, 6, shooter, 0) != 0; ) {
                if (++tries >= 7) {
                    break;
                }
                record = coll_hit_moby[0];
                if (record != 0) {
                    if (record->oclass == 0x1BC3 || record->oclass == 0x189B || record->oclass == 0x1D3E) {
                        see_through[see_through_count++] = record;
                        record->collision = 0;
                        if (see_through_count >= 0x80) {
                            break;
                        }
                        probe = *z;
                        continue;
                    }
                    if (record == moby) {
                        break;
                    }
                }
                usable = 0;
                break;
            }
            if (usable != 0) {
                *pitch = -target_pitch;
                best_distance = distance;
                if (yaw_diff < DEG_TO_RAD(10.0f)) {
                    *yaw = target_yaw;
                }
                best = moby;
                if (moby == pvars->unk_10) {
                    return best;
                }
            }
        }
    }
    {
        s32 k;
        for (k = 0; k < see_through_count; k++) {
            /* Give back the collision of the mobys the sight line was allowed to pass through. */
            ((struct AimL17ConeTargetSearchSeeThrough *)see_through[k])->unk_98 = ((AimL17ConeTargetSearchSeeThroughUnk24 *)((struct AimL17ConeTargetSearchSeeThrough *)see_through[k])->unk_24)->unk_10;
        }
    }
    return best;
}
/* localdecomp:end func_L17_0037CA28 */
