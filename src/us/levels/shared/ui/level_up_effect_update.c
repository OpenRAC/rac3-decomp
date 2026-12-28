#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_ui.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"
extern void moby_remove_us(void *);
#include "vu0.h"
#include "structs/shared_ui_records.h"
#include "structs/globals_gameplay.h"
#include "structs/ui_types.h"
extern vu0_v4 D_L01_001E2A40_003179A0;
extern u8 *ball_touched_mobys_us[];
extern s32 timer_tick_us(void *);
extern void vec_set_length_us(f32 *, f32 *, f32);
extern s32 ball_damage_us(void *, s32, void *, s32, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 angle_add_us(f32, f32);
extern f32 rand_angle_us(void);

/* localdecomp:start func_L01_003179A0 */
#include "vu0.h"
extern struct Hero hero_us;
extern u8 hero_pickup_point_us[];
extern f32 D_L01_002741B0[][2];
extern vu0_q coll_hit_point_us_l01[];
extern s32 level_up_effect_us;
extern u8 D_001A4EA0[];
extern struct LightSlots light_slots_us[];
extern f32 float_squared(f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern s32 coll_line_us(void *, void *, s32, void *, void *);
extern void level_up_arc_spawn_us(void *, void *, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_queue(void *, void *);
extern void level_up_points_scatter(void);
extern void level_up_spiral_spawn_us(s32);
extern void level_up_falling_sparks_us(struct Moby *);
extern void light_remove(s32);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void level_up_spirals_update(struct Moby *);
extern void level_up_sparks_update(struct Moby *);
extern void level_up_arcs_update(void *);
extern void level_up_effect_draw_us(u8 *);
extern void draw_callback_add(void (*)(u8 *), struct Moby *);

/* Update of the burst shown when maximum health goes up (class 0xCE7), centered on the hero:
   crackling arcs, then rising spirals and a flash, then falling sparks until all are gone, when
   it removes itself and its two shells. For a milestone increase it also damages the mobys within
   10 u. */
void level_up_effect_update_us(struct Moby *obj)
{
    vu0_v4 v;
    LevelUpHit hit;
    struct LevelUpVars *vars = obj->pvar;
    f32 t;
    s32 i, j, count;
    struct LightSlots *particle;

    obj->position = hero_us.body_moby->position;
    switch (obj->state) {
    case 0:
        obj->state = 1;
        vars->timer = 60;
        *(s32 *)&vars->length = 0;
        for (i = 0; i < 137; i++) {
            D_L01_002741B0[i][0] = rand_angle_us();
            D_L01_002741B0[i][1] = rand_angle_us();
        }
    case 1:
        obj->state = 2;
    case 2:
        vars->length = float_squared(1.0f - (f32)vars->timer / 60.0f) * 15.0f;
        if (vars->timer % 3 == 0 && vars->unk_18 == 0) {
            f32 a = rand_angle_us();
            f32 b = rand_angle_us();
            dir_from_angles_us(&v, vars->length, a, b);
            vec_add_ab(&v, &v, hero_pickup_point_us);
            if (coll_line_us(hero_pickup_point_us, &v, 0, ((struct LevelUpEffectHeroPickupPoint *)hero_pickup_point_us)->unk_24E0, 0))
                *(vu0_q *)&v = coll_hit_point_us_l01[0];
            level_up_arc_spawn_us(obj, &v, 10);
        }
        if (vars->timer < 10 && (vars->timer & 7) == 0)
            level_up_spiral_spawn_us((s32)obj);
        if (timer_tick_us(&vars->timer)) {
            vars->timer = 120;
            obj->state = 3;
            if (vars->unk_18 == 0) {
                count = ball_damage_us(hero_pickup_point_us, 0, obj, 0, 10.0f);
                for (j = 0; j < count; j++) {
                    struct Moby *moby = ball_touched_mobys_us[j];
                    if ((*(unsigned long *)&moby->update_dist & 0x500000000000UL) &&
                        moby != hero_us.body_moby &&
                        moby->oclass != 0xCE7 &&
                        moby->oclass != 0x107E &&
                        moby->oclass != 0x1A17 &&
                        moby->oclass != 0xBB8) {
                        vec_sub_ba(&v, &moby->position, &hero_us.pickup_point);
                        vec_set_length_us(&v, (f32 *)&v, 1.0f);
                        vec_set_length_us((f32 *)&hit, (f32 *)&hit, 1.0f);
                        damage_info_fill(&hit, obj, 0x1030000, 30.0f, &v);
                        hit.vector = *(vu0_q *)&v;
                        hit.flags = 1;
                        ((vu0_v4 *) &hit.vector)->w = 5627.9248046875f;
                        hit.type = 5;
                        hit.mode = 3;
                        hit.class_id = ((struct Moby *)ball_touched_mobys_us[j])->oclass;
                        damage_queue(ball_touched_mobys_us[j], &hit);
                    }
                }
            }
            ((void (*)(u8 *))level_up_points_scatter)(obj);
        }
        break;
    case 3:
        if ((vars->timer & 7) == 0)
            level_up_spiral_spawn_us((s32)obj);
        timer_tick_us(&vars->timer);
        level_up_falling_sparks_us(obj);
        if (vars->timer == 40)
            obj->state = 4;
        break;
    case 4:
        if (timer_tick_us(&vars->timer) && vars->timer2 == 0) {
            if ((u8 *)&vars->unk_08->bsphere)
                moby_remove_us(&vars->unk_08->bsphere);
            if ((u8 *)&vars->unk_0C->bsphere)
                moby_remove_us(&vars->unk_0C->bsphere);
            if (vars->unk_10 != -1)
                light_remove(vars->unk_10);
            level_up_effect_us = 0;
            moby_remove_us(obj);
            return;
        }
        break;
    }
    t = (fast_cos_us((1.0f - (f32)vars->timer / 120.0f) * 6.2831855f - 3.1415927f) + 1.0f) * 0.5f;
    if ((u8 *)&vars->unk_08->bsphere) {
        struct Moby *moby = (u8 *)&vars->unk_08->bsphere;
        *(s32 *)moby->pvar = (s32)(t * 32.0f);
        vars->unk_08->rotation.z = angle_add_us(vars->unk_08->rotation.z, DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME);
        moby = (u8 *)&vars->unk_08->bsphere;
        mat3_from_euler_vu0_us(moby->matrix, &moby->rotation);
        vars->unk_08->matrix[0].x *= 0.5f;
        vars->unk_08->matrix[1].y *= 0.5f;
        vars->unk_08->matrix[2].z = t * 1.5f;
        vars->unk_08->position = hero_us.body_moby->position;
    }
    if ((u8 *)&vars->unk_0C->bsphere) {
        struct Moby *moby = (u8 *)&vars->unk_0C->bsphere;
        *(s32 *)moby->pvar = (s32)(t * 32.0f);
        vars->unk_0C->rotation.z = angle_sub_us(vars->unk_0C->rotation.z, DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME);
        moby = (u8 *)&vars->unk_0C->bsphere;
        mat3_from_euler_vu0_us(moby->matrix, &moby->rotation);
        vars->unk_0C->matrix[2].z = t;
        vars->unk_0C->position = hero_us.body_moby->position;
    }
    if (vars->unk_10 != -1) {
        particle = &light_slots_us[vars->unk_10];
        vec_set_length_us((f32 *)&v, (f32 *)D_001A4EA0, 0.5f);
        vec_add_ba(&*(vu0_q *)&particle->pos, ((struct LevelUpEffectD001A4EA0 *)D_001A4EA0)->unk_2300 + 0x10, &v);
        vec_sub_ab(&v, &D_L01_001E2A40_003179A0, &*(vu0_q *)&particle->pos);
        vec_set_length_us((f32 *)&v, (f32 *)&v, 0.15f);
        vec_add_ab(&*(vu0_q *)&particle->pos, &*(vu0_q *)&particle->pos, &v);
        ((vu0_v4 *) &*(vu0_q *)&particle->pos)->w = 5.0f;
        particle->blue = t;
        particle->x = 0;
    }
    level_up_spirals_update(obj);
    level_up_sparks_update(obj);
    level_up_arcs_update(obj);
    draw_callback_add(level_up_effect_draw_us, obj);
}
/* localdecomp:end func_L01_003179A0 */
