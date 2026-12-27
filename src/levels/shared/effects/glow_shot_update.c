#include "common.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/effects/glow_shot_update.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_weapons.h"
#include "structs/effects_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L07_003E40D0 */

typedef struct {
    f32 unk_00;
    f32 unk_04;
    f32 unk_08;
    u8 pad0C[8];
    s32 age;
    s32 light_slot;
    s32 owner;
    u8 pad20[4];
    f32 damage;
    s32 damage_flags;
    s32 lifetime;
    s32 unk_30;
    f32 gravity;
    s32 coll_mask;
    u8 pad3C[4];
    vu0_v4 hist[4];
} GlowShotPvars;


extern u8 zero_vector[8];
__asm__(".extern D_L07_001D66B0, 16");
extern struct CollLineResult coll_line_result;
extern struct LightSlots light_slots[];
extern struct ParticleTextureLists particle_texture_lists_l07;
extern void glow_shot_draw(u8 *);
extern void light_remove(s32);
extern void moby_remove(void *);
extern void moby_list_coll_on(void);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void moby_list_coll_off(void);
extern void vec_scale(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 ball_damage(void *, s32, s32, void *, f32);
extern s32 light_add_floats(void *, f32, f32, f32, f32, f32);
extern void glow_shot_explode(void *, void *);
extern f32 vec_length_xy(void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern void moby_point_position(void *, s32, void *);
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern struct Particle *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void draw_callback_add(void *, void *);

/* Update of the shot: falls under its gravity, damages what it hits, keeps a light on itself,
   faces its velocity, leaves embers and a short position history, and explodes on a hit, after
   its lifetime or on request. */
void glow_shot_update(struct Moby *moby) {
    vu0_v4 prev_pos;
    vu0_v4 v10;
    GlowShotUpdateView damage;
    GlowShotPvars *vars;
    struct Particle *particle;
    struct Moby *hit_moby;
    struct LightSlots *light;
    s32 hit;
    vu0_v4 *hp;
    s32 r;
    s32 i;
    f32 f;
    f32 g;

    vars = moby->pvar;
    switch (moby->state) {
    case 0:
        prev_pos = moby->position;
        vars->unk_08 = vars->unk_08 + vars->gravity;
        vec_add_ab(&moby->position, vars, &moby->position);
        if (moby->position.x < 2.0f || moby->position.x > 1021.0f || moby->position.y < 2.0f || moby->position.y > 1021.0f || moby->position.z < 2.0f || moby->position.z > 1021.0f) {
            if (vars->light_slot != -1) {
                light_remove(vars->light_slot);
            }
            vars->light_slot = -1;
            moby_remove(moby);
            return;
        }
        vars->age = vars->age + 1;
        r = vars->coll_mask;
        moby_list_coll_on();
        hit = coll_line(&prev_pos, &moby->position, r, moby, 0);
        if (hit != 0) {
            hit_moby = coll_line_result.moby;
            if (hit_moby != 0 && hit_moby->oclass == 0x186D && hit_moby->state != 2 && hit_moby->state != 5) {
                hit_moby->state = 4;
            }
        }
        moby_list_coll_off();
        if (hit != 0) {
            if (!(coll_line_result.moby != 0 && (coll_line_result.moby == vars->owner || coll_line_result.moby->oclass == 0x199B || coll_line_result.moby->oclass == 0x199C || coll_line_result.moby->oclass == 0x199A) && coll_line_result.moby != 0)) {
                *(vu0_q *)&moby->position = *(vu0_q *)&coll_line_result.position;
                moby->state = 1;
                *(vu0_q *)&v10 = *(vu0_q *)vars;
                vec_scale(&v10, &v10, 2.0f);
                v10.w = 5627.925f;
                damage_info_fill(&damage, moby, vars->damage_flags, vars->damage, &v10);
                damage.unk_18 = 0;
                damage.unk_19 = 1;
                damage.oclass = moby->oclass;
                if (coll_line_result.moby != 0) {
                    if ((s32)coll_line_result.moby != vars->owner) {
                        ball_damage(&coll_line_result.position, 0, vars->owner, &damage, moby->scale / moby->pclass->scale * 1.25f);
                    }
                } else {
                    ball_damage(&coll_line_result.position, 0, vars->owner, &damage, moby->scale / moby->pclass->scale * 1.25f);
                }
            }
        }
        if (vars->light_slot == -1) {
            vars->light_slot = light_add_floats(&moby->position, 5.0f, 0.0f, 0.45f, 0.2f, 1.0f);
        } else {
            light = &light_slots[vars->light_slot];
            *(vu0_v4 *)&light->pos = moby->position;
            light->z = light->z + 1.0f;
            light->w = 5.0f;
            light->red = 0.45f;
            light->green = 0.2f;
            light->blue = 1.0f;
            light->x = 0;
        }
        if (vars->age > vars->lifetime) {
            glow_shot_explode(moby, vars);
        }
        break;
    case 1:
        glow_shot_explode(moby, vars);
        break;
    }
    moby->rotation.y = -fast_atan2(vec_length_xy(vars), vars->unk_08);
    moby->rotation.z = fast_atan2(vars->unk_00, vars->unk_04);
    moby->rotation.x = angle_add(moby->rotation.x, 0.13962635f);
    moby_point_position(moby, 0, &v10);
    r = rand_below(0x28);
    f = moby->scale / moby->pclass->scale * 0.6f * 210000.0f;
    g = rand_range(500.0f, 1500.0f);
    particle = particle_spawn_ember(&v10, zero_vector, 0x11, 0x60, 0x101010, r, f, g, 1.0f, 0.0f, 0.0f);
    if (particle != 0) {
        particle->texture = *particle_texture_lists_l07.unk_5C;
        particle->blend = 0x44;
    }
    *(vu0_q *)&damage = *(vu0_q *)&v10;
    i = 3;
    hp = &vars->hist[2];
    for (; i > 0; i--) {
        hp[1] = hp[0];
        hp--;
    }
    vars->hist[0] = *(vu0_v4 *)&damage;
    vars->unk_30 = vars->unk_30 + 1;
    if (vars->unk_30 >= 4) {
        draw_callback_add(glow_shot_draw, moby);
    }
}
/* localdecomp:end func_L07_003E40D0 */
