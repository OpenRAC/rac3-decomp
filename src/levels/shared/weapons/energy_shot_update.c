#include "common.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/energy_shot_update.h"

/* localdecomp:start func_L07_0035DFD0 */
/* from `campaign_ember_shot_update` (level 01) and `glow_shot_update` */
#include "vu0.h"
typedef struct {
    u8 p0[0x20]; u8 b20; u8 p21[0x89]; s16 hAA;
} EnergyShotHitMoby;
typedef struct {
    vu0_v4 vel; u8 p10[4]; s32 age; s32 light; void *owner; u8 p20[4]; f32 damage_amount; s32 w28;
} EnergyShotVars;
typedef struct {
    u8 p0[0x10]; vu0_v4 pos; u8 b20; u8 p21[0x47]; EnergyShotVars *p68; u8 p6C[0x3E]; u16 hAA;
} EnergyShotMoby;
typedef struct { u8 p0[0x18]; EnergyShotHitMoby *w18; u8 p1C[4]; vu0_v4 v20; } CollisionResult;
typedef struct { vu0_v4 v; u8 p10[8]; u8 b18; u8 b19; u16 h1A; u8 p1C[0x14]; } EnergyShotDamage;
typedef struct { f32 r; f32 g; f32 b; f32 x; vu0_v4 pos; } PointLight;
extern CollisionResult coll_line_result;
extern PointLight light_slots[];
extern void explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_list_coll_on(void);
extern void moby_list_coll_off(void);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void ball_damage(void *, s32, void *, void *, f32);
extern void moby_remove(void *);
extern s32 sphere_frustum_classify(void *, f32);
extern void draw_callback_add(void *, void *);
extern void light_remove(s32);
extern s32 light_add_floats(void *, f32, f32, f32, f32, f32);
extern void energy_shot_draw(u8 *);
extern void energy_shot_trail(void *, vu0_v4 *, vu0_v4 *);

/* Update of an energy shot: flies, damaging what it hits, keeps a light on itself, and ends in
   an explosion after a hit or when it leaves the world or gets too old. */
void energy_shot_update(EnergyShotMoby *moby) {
    s32 state = moby->b20;
    EnergyShotVars *vars = moby->p68;
    vu0_v4 prev_pos;
    vu0_v4 vA0;
    EnergyShotDamage damage;
    switch (state) {
    case 0: {
        s32 hit;
        vu0_v4 *prev_pos_ptr = &prev_pos;
        *prev_pos_ptr = moby->pos;
        vec_add_ba(&moby->pos, &vars->vel, &moby->pos);
        if (moby->pos.x < 2.0f || 1021.0f < moby->pos.x || moby->pos.y < 2.0f || 1021.0f < moby->pos.y ||
            moby->pos.z < 2.0f || 1021.0f < moby->pos.z) {
            if (vars->light != -1) light_remove(vars->light);
            vars->light = -1;
            moby_remove(moby);
            return;
        }
        vars->age++;
        moby_list_coll_on();
        hit = coll_line(prev_pos_ptr, &moby->pos, 0, moby, 0);
        if (hit) {
            EnergyShotHitMoby *hit_moby = coll_line_result.w18;
            if (hit_moby != 0 && hit_moby->hAA == 0x186D && hit_moby->b20 != 2 && hit_moby->b20 != 5) hit_moby->b20 = 4;
        }
        moby_list_coll_off();
        if (hit) {
            CollisionResult *collision = &coll_line_result;
            if (collision->w18 == 0 || collision->w18 != vars->owner) {
                vu0_v4 *tv;
                tv = &collision->v20;
                moby->pos = *tv;
                moby->b20 = 1;
                vA0 = vars->vel;
                vec_scale(&vA0, &vA0, 2.0f);
                vA0.w = 5627.925f;
                damage_info_fill(&damage, moby, vars->w28, vars->damage_amount, &vA0);
                damage.b19 = 1;
                damage.h1A = moby->hAA;
                damage.b18 = 0;
                if (collision->w18 != 0) {
                    if (collision->w18 != vars->owner) ball_damage(tv, 0, moby, &damage, 4.0f);
                } else {
                    ball_damage(tv, 0, moby, &damage, 4.0f);
                }
            }
        }
        if (vars->light == -1) {
            vars->light = light_add_floats(&moby->pos, 5.0f, 0.0f, 0.45f, 0.2f, 1.0f);
        } else {
            PointLight *l = &light_slots[vars->light];
            l->pos = moby->pos;
            l->pos.z = l->pos.z + 1.0f;
            l->pos.w = 5.0f;
            l->r = 0.45f;
            l->g = 0.2f;
            l->b = 1.0f;
            l->x = 0.0f;
        }
        if (vars->age < 0x97) break;
        if (vars->light != -1) light_remove(vars->light);
        vars->light = -1;
        moby_remove(moby);
        return;
    }
    case 1:
        vec_set_length(&vA0, vars, -0.5f);
        vec_add_ba(&vA0, &moby->pos, &vA0);
        explosion_spawn(&vA0, 0, 15, 12, 12, 12, 12, 1, 1.0f, 0.0f, 0.0f, 0.0f, 1, 1, 1, 1, 0, 1,
                          0x210000, 0, 0xF78E38, 0xF76300, 0xFF7F40, 0xFF2000, 0xFF8F00, 0xFF6430,
                          0x7FFFA060, 0x28FF0000, 0xFF6430, 0);
        if (vars->light != -1) light_remove(vars->light);
        vars->light = -1;
        moby_remove(moby);
        return;
    }
    vA0 = moby->pos;
    vA0.w = 0.5f;
    if (sphere_frustum_classify(&vA0, 96.0f) > 0) {
        draw_callback_add(energy_shot_draw, moby);
        damage.v = moby->pos;
        energy_shot_trail(moby, &damage.v, &prev_pos);
    }
}
/* localdecomp:end func_L07_0035DFD0 */
