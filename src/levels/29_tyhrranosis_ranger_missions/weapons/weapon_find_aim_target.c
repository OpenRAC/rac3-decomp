#include "common.h"
#include "structs/enemy.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_29.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_29.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/tyhrranosis_ranger_missions_records.h"

/* localdecomp:start func_L29_003882C0 */
__asm__(".extern D_L29_001DD880, 4");
__asm__(".extern D_L29_001DD884, 4");
__asm__(".extern D_L29_001D6790, 4");
extern f32 aim_cone_search_angle;
extern f32 aim_cone_search_range;
extern s32 gravity_cylinder_mode;
extern s32 level_custom_gravity;
extern vu0_v4 coll_hit_point_l29;
extern u8 *coll_hit_moby[];
extern u8 *aim_search_mobys[];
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
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ u8 *unk_10;
} WeaponFindAimTargetPvars;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
} WeaponFindAimTargetHiddenUnk24;


/* Picks a target to aim at from the level's target list: a moby within 2.5 units and roughly in
   front of the hero, else the nearest one in line of sight inside a narrow cone around the given
   yaw and pitch (probably weapon auto-aim). Returns it and writes the yaw and pitch towards it,
   or returns 0. */
u8 *weapon_find_aim_target(struct Moby *shooter, vu0_v4 *origin, f32 *yaw, f32 *pitch) {
    vu0_v4 pos;
    vu0_v4 *pp = &pos;
    vu0_v4 dir;
    vu0_v4 eye;
    u8 *hidden[128];
    vu0_v4 target_pos;
    vu0_v4 o;
    vu0_v4 ray_from;
    vu0_v4 w;
    WeaponFindAimTargetPvars *pvars;
    u8 *best;
    struct Moby *target;
    struct Moby *record;
    s32 i;
    s32 tries;
    s32 hidden_count;
    s32 state;
    s32 visible;
    f32 best_dist;
    f32 target_yaw;
    f32 target_pitch;
    f32 yaw_off;
    f32 dist;
    f32 f;
    f32 angle;
    f32 g;

    best_dist = aim_cone_search_range;
    *pp = *origin;
    pvars = shooter->pvar;
    best = 0;
    vec_scale(&dir, &hero.body_moby->matrix[2], 0.5f);
    vec_add_ba(&eye, &hero.body_moby->position, &dir);
    if (coll_line(&eye, pp, 6, hero.body_moby, 0) != 0) {
        *pp = coll_hit_point_l29;
        return 0;
    }
    hidden_count = 0;
    for (i = 0; (target = aim_search_mobys[i]) != 0; i++) {
        vu0_v4 *z = &coll_hit_point_l29;

        state = target->state;
        if (state == 0xFE) {
            continue;
        }
        if (state == 0xFD) {
            continue;
        }
        if (target->oclass == 0x1BC3 || target->oclass == 0x189B || target->oclass == 0x1D3E ||
            target->oclass == 0x1A90) {
            continue;
        }
        target_pos = *(vu0_v4 *)&target->position;
        record = moby_damage_record(target);
        if (record == 0 || ((struct DamageRecord *)record)->life_state == 3) {
            continue;
        }
        vec_scale(&o, &target->matrix[2], ((struct DamageRecord *)record)->aim_height);
        vec_add_ab(&target_pos, &target_pos, &o);
        if (target == 0 || target->pclass == 0 || target->pclass->kind != 5) {
            continue;
        }
        visible = 0;
        target_yaw = fast_atan2(target_pos.x - pp->x, target_pos.y - pp->y);
        target_pitch = fast_atan2(vec_distance_xy(pp, &target_pos), target_pos.z - pp->z);
        yaw_off = angle_between(*yaw, target_yaw);
        dist = vec_distance(pp, &target_pos);
        if (level_custom_gravity != 0 || hero.gravity_boots_on != 0 || gravity_cylinder_mode != 0) {
            if (dist < 2.5f) {
                f32 d0;
                vec_sub_ab(&ray_from, &target->position, &hero.body_moby->position);
                d0 = vec3_dot(&ray_from, &hero.body_moby->matrix[2]);
                if (__builtin_fabsf(d0) < 2.0f) {
                    vec_scale(&w, &hero.body_moby->matrix[2], d0);
                    vec_sub_ab(&ray_from, &ray_from, &w);
                    f = vec3_dot(&ray_from, hero.body_moby->matrix);
                    {
                        f32 d1 = vec_length(&ray_from);
                        if (d1 != 0.0f && 1.5707964f - fast_asin(f / d1) < DEG_TO_RAD(60.0f)) {
                            visible = 1;
                        }
                    }
                }
            }
        } else if (dist < 2.5f) {
            struct Moby *c = (u8 *)hero.body_moby;
            angle = fast_atan2(target->position.x - hero.pos.x, target->position.y - hero.pos.y);
            if (angle_between(c->rotation.z, angle) < DEG_TO_RAD(60.0f) && __builtin_fabsf(pp->z - target_pos.z) < 2.0f) {
                visible = 1;
            }
        }
        if (visible != 0 && coll_line(pp, &target_pos, 6, hero.body_moby, 0) == 0) {
            best = target;
            *pitch = -target_pitch;
            *yaw = target_yaw;
            break;
        }
        if (best_dist < dist && target != pvars->unk_10) {
            continue;
        }
        if (aim_cone_search_range < dist) {
            continue;
        }
        dir_from_angles(&o, dist, *yaw, *pitch + hero.ground_pitch * 0.5f);
        vec_add_ab(&o, &o, pp);
        angle = fast_asin(vec_distance(&o, &target_pos) / (dist + dist));
        angle = angle + angle;
        if (aim_cone_search_angle * DEG_TO_RAD(1.0f) < angle) {
            record = moby_damage_record(target);
            if (record != 0) {
                f = (f32)((struct DamageRecord *)record)->radius;
                f = f * 0.125f;
                g = fast_asin(f / dist);
                if (f < dist) {
                    angle = angle - g;
                    if (angle < 0.0f) {
                        angle = 0.0f;
                    }
                }
            }
        }
        if (angle < aim_cone_search_angle * DEG_TO_RAD(1.0f)) {
            visible = 1;
            ray_from = *pp;
            for (tries = 0; coll_line(&ray_from, &target_pos, 6, shooter, 0) != 0; ) {
                if (++tries >= 7) {
                    break;
                }
                record = coll_hit_moby[0];
                if (record != 0) {
                    if (record->oclass == 0x1BC3 || record->oclass == 0x189B || record->oclass == 0x1D3E) {
                        hidden[hidden_count++] = record;
                        record->collision = 0;
                        if (hidden_count >= 0x80) {
                            break;
                        }
                        ray_from = *z;
                        continue;
                    }
                    if (record == target) {
                        break;
                    }
                }
                visible = 0;
                break;
            }
            if (visible != 0) {
                *pitch = -target_pitch;
                best_dist = dist;
                if (yaw_off < DEG_TO_RAD(10.0f)) {
                    *yaw = target_yaw;
                }
                best = target;
                /* The previous target is taken at once; this return skips restoring the
                   collision of the mobys in the hidden list. */
                if (target == pvars->unk_10) {
                    return best;
                }
            }
        }
    }
    {
        s32 k;
        for (k = 0; k < hidden_count; k++) {
            ((struct WeaponFindAimTargetHidden *)hidden[k])->unk_98 = ((WeaponFindAimTargetHiddenUnk24 *)((struct WeaponFindAimTargetHidden *)hidden[k])->unk_24)->unk_10;
        }
    }
    return best;
}
/* localdecomp:end func_L29_003882C0 */
