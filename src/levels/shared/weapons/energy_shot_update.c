#include "common.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/energy_shot_update.h"
#include "structs/moby.h"
#include "structs/globals_weapons.h"
#include "structs/weapons_types.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L07_0035DFD0 */
/* from `campaign_ember_shot_update` (level 01) and `glow_shot_update` */
#include "vu0.h"
typedef struct {
    /* 0x00 */ vu0_v4 vel;
    /* 0x10 */ u8 unk_10[4];
    /* 0x14 */ s32 age;
    /* 0x18 */ s32 light;
    /* 0x1C */ void *owner;
    /* 0x20 */ u8 unk_20[4];
    /* 0x24 */ f32 damage_amount;
    /* 0x28 */ s32 flags;
} EnergyShotVars;
typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ vu0_v4 pos;
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 unk_21[0x47];
    /* 0x68 */ EnergyShotVars *unk_68;
    /* 0x6C */ u8 unk_6C[0x3E];
    /* 0xAA */ u16 unk_AA;
} EnergyShotMoby;
extern struct CollLineResult coll_line_result;
extern struct LightSlots light_slots[];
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
    s32 state = moby->state;
    EnergyShotVars *vars = moby->unk_68;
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
            struct Moby *hit_moby = coll_line_result.moby;
            if (hit_moby != 0 && hit_moby->oclass == 0x186D && hit_moby->state != 2 && hit_moby->state != 5) hit_moby->state = 4;
        }
        moby_list_coll_off();
        if (hit) {
            struct CollLineResult *collision = &coll_line_result;
            if (collision->moby == 0 || collision->moby != vars->owner) {
                vu0_v4 *tv;
                tv = &collision->position;
                moby->pos = *tv;
                moby->state = 1;
                vA0 = vars->vel;
                vec_scale(&vA0, &vA0, 2.0f);
                vA0.w = 5627.925f;
                damage_info_fill(&damage, moby, vars->flags, vars->damage_amount, &vA0);
                damage.unk_19 = 1;
                damage.unk_1A = moby->unk_AA;
                damage.unk_18 = 0;
                if (collision->moby != 0) {
                    if (collision->moby != vars->owner) ball_damage(tv, 0, moby, &damage, 4.0f);
                } else {
                    ball_damage(tv, 0, moby, &damage, 4.0f);
                }
            }
        }
        if (vars->light == -1) {
            vars->light = light_add_floats(&moby->pos, 5.0f, 0.0f, 0.45f, 0.2f, 1.0f);
        } else {
            struct LightSlots *l = &light_slots[vars->light];
            *(vu0_v4 *)&l->pos = moby->pos;
            l->z = l->z + 1.0f;
            l->w = 5.0f;
            l->red = 0.45f;
            l->green = 0.2f;
            l->blue = 1.0f;
            *(f32 *)&l->x = 0.0f;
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
        damage.pos = moby->pos;
        energy_shot_trail(moby, &damage.pos, &prev_pos);
    }
}
/* localdecomp:end func_L07_0035DFD0 */
