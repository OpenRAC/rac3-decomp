#include "common.h"
#include "structs/enemy.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_26.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_26.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/kerwan_ranger_missions_records.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L26_003877A8 */
__asm__(".extern D_L26_001DDC00, 4");
__asm__(".extern D_L26_001DDC04, 4");
__asm__(".extern D_L26_001D6790, 4");
extern f32 aim_cone_search_angle;
extern f32 aim_cone_search_range;
extern s32 gravity_cylinder_mode;
extern s32 level_custom_gravity;
extern vu0_v4 coll_hit_point_l26;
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


/* Picks the moby to aim at from a point: a targetable one (class category 5) either right in
   front of the hero within 2.5 units, or else the nearest within range and within a cone around
   the given yaw and pitch, with a clear line. Writes the pitch, and the yaw when close to it,
   and returns the moby, or 0 (moving the start point to the obstruction if the line from the
   hero's body to it is blocked). */
u8 *aim_cone_target_search_l26(struct Moby *shooter, vu0_v4 *from, f32 *yaw, f32 *pitch) {
    vu0_v4 pos;
    vu0_v4 *pp = &pos;
    vu0_v4 dir;
    vu0_v4 eye;
    u8 *skipped[128];
    vu0_v4 target_pos;
    vu0_v4 o;
    vu0_v4 u;
    vu0_v4 w;
    AimConeTargetSearchL26Pvars *pvars;
    u8 *target;
    struct Moby *moby;
    struct Moby *info;
    s32 i;
    s32 n;
    s32 skipped_count;
    s32 state;
    s32 ok;
    f32 best_dist;
    f32 target_yaw;
    f32 target_pitch;
    f32 yaw_offset;
    f32 dist;
    f32 f;
    f32 a;
    f32 g;

    best_dist = aim_cone_search_range;
    *pp = *from;
    pvars = shooter->pvar;
    target = 0;
    vec_scale(&dir, &hero.body_moby->matrix[2], 0.5f);
    vec_add_ba(&eye, &hero.body_moby->position, &dir);
    if (coll_line(&eye, pp, 6, hero.body_moby, 0) != 0) {
        *pp = coll_hit_point_l26;
        return 0;
    }
    skipped_count = 0;
    for (i = 0; (moby = aim_search_mobys[i]) != 0; i++) {
        vu0_v4 *z = &coll_hit_point_l26;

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
        info = moby_damage_record(moby);
        if (info == 0 || ((struct DamageRecord *)info)->life_state == 3) {
            continue;
        }
        vec_scale(&o, &moby->matrix[2], ((struct DamageRecord *)info)->aim_height);
        vec_add_ab(&target_pos, &target_pos, &o);
        if (moby == 0 || moby->pclass == 0 || moby->pclass->kind != 5) {
            continue;
        }
        ok = 0;
        target_yaw = fast_atan2(target_pos.x - pp->x, target_pos.y - pp->y);
        target_pitch = fast_atan2(vec_distance_xy(pp, &target_pos), target_pos.z - pp->z);
        yaw_offset = angle_between(*yaw, target_yaw);
        dist = vec_distance(pp, &target_pos);
        if (level_custom_gravity != 0 || hero.gravity_boots_on != 0 || gravity_cylinder_mode != 0) {
            if (dist < 2.5f) {
                f32 d0;
                vec_sub_ab(&u, &moby->position, &hero.body_moby->position);
                d0 = vec3_dot(&u, &hero.body_moby->matrix[2]);
                if (__builtin_fabsf(d0) < 2.0f) {
                    vec_scale(&w, &hero.body_moby->matrix[2], d0);
                    vec_sub_ab(&u, &u, &w);
                    f = vec3_dot(&u, hero.body_moby->matrix);
                    {
                        f32 d1 = vec_length(&u);
                        if (d1 != 0.0f && 1.5707964f - fast_asin(f / d1) < 1.0471976f) {
                            ok = 1;
                        }
                    }
                }
            }
        } else if (dist < 2.5f) {
            AimConeTargetSearchL26Data *c = (u8 *)hero.body_moby;
            a = fast_atan2(moby->position.x - hero.pos.x, moby->position.y - hero.pos.y);
            if (angle_between(c->unk_F8, a) < 1.0471976f && __builtin_fabsf(pp->z - target_pos.z) < 2.0f) {
                ok = 1;
            }
        }
        if (ok != 0 && coll_line(pp, &target_pos, 6, hero.body_moby, 0) == 0) {
            target = moby;
            *pitch = -target_pitch;
            *yaw = target_yaw;
            break;
        }
        if (best_dist < dist && moby != pvars->unk_10) {
            continue;
        }
        if (aim_cone_search_range < dist) {
            continue;
        }
        dir_from_angles(&o, dist, *yaw, *pitch + hero.ground_pitch * 0.5f);
        vec_add_ab(&o, &o, pp);
        a = fast_asin(vec_distance(&o, &target_pos) / (dist + dist));
        a = a + a;
        if (aim_cone_search_angle * 0.017453292f < a) {
            info = moby_damage_record(moby);
            if (info != 0) {
                f = (f32)((struct DamageRecord *)info)->radius;
                f = f * 0.125f;
                g = fast_asin(f / dist);
                if (f < dist) {
                    a = a - g;
                    if (a < 0.0f) {
                        a = 0.0f;
                    }
                }
            }
        }
        if (a < aim_cone_search_angle * 0.017453292f) {
            ok = 1;
            u = *pp;
            for (n = 0; coll_line(&u, &target_pos, 6, shooter, 0) != 0; ) {
                if (++n >= 7) {
                    break;
                }
                info = coll_hit_moby[0];
                if (info != 0) {
                    if (info->oclass == 0x1BC3 || info->oclass == 0x189B || info->oclass == 0x1D3E) {
                        skipped[skipped_count++] = info;
                        info->collision = 0;
                        if (skipped_count >= 0x80) {
                            break;
                        }
                        u = *z;
                        continue;
                    }
                    if (info == moby) {
                        break;
                    }
                }
                ok = 0;
                break;
            }
            if (ok != 0) {
                *pitch = -target_pitch;
                best_dist = dist;
                if (yaw_offset < 0.17453292f) {
                    *yaw = target_yaw;
                }
                target = moby;
                if (moby == pvars->unk_10) {
                    return target;
                }
            }
        }
    }
    {
        s32 k;
        for (k = 0; k < skipped_count; k++) {
            ((struct AimConeTargetSearchL26Skipped *)skipped[k])->unk_98 = ((AimConeTargetSearchL26SkippedUnk24 *)((struct AimConeTargetSearchL26Skipped *)skipped[k])->unk_24)->unk_10;
        }
    }
    return target;
}
/* localdecomp:end func_L26_003877A8 */
