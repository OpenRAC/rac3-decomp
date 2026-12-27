#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/variants/levels/shared/weapons/galactic_ranger_shot_update.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/aquatos_records.h"
#include "structs/globals_gameplay.h"
#include "structs/weapons_types.h"

typedef int s64_003AFF80 __attribute__((mode(DI)));


/* localdecomp:start func_L01_003B1350 */
/* Does nothing. */
void moby_empty_update_11(void) {

}
/* localdecomp:end func_L01_003B1350 */

/* localdecomp:start func_L01_003B1358 */
#include "vu0.h"
extern u8 zero_vector[] __attribute__((section(".sdata")));
void galactic_ranger_shot_draw(struct Moby *);
extern struct CollResult coll_result;
/* Update of a beam bolt: each frame the tail advances along the bolt's direction and the head is
   placed a growing distance ahead of it, with the tail moving faster after 15 frames. On hitting
   something it spawns an explosion and removes itself; its damage fades after 84 frames and it
   ends at 90. */
void galactic_ranger_shot_update(struct Moby *moby) {
    extern f32 rand_angle(void);
    extern u8 *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern void vec_set_length(void *, void *, f32);
    extern f32 vec_distance_xy(void *, void *);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern s32 coll_line(void *, void *, s32, void *, void *);
    extern void draw_callback_add(void (*)(char *), struct Moby *);
    extern s32 moby_is_triggered(void *);
    extern void galactic_ranger_shot_explode(s32, s32, s32);
    extern void moby_set_triggered(void *, s32);
    extern void moby_remove(struct Moby *);
    extern void galactic_ranger_shot_expire(void *);
    vu0_v4 previous_head, velocity;
    u8 damage_info[0x30];
    vu0_v4 trail_point, tail_step;
    struct GalacticRangerShotVars *vars = moby->pvar;
    f32 damage = vars->damage;
    vu0_v4 *hit_point;
    s32 was_hit;
    s32 ember_angle;
    vars->unk_38 += 1.0f;
    if (vars->unk_38 > 84.0f) damage *= 1.0f - (vars->unk_38 - 84.0f) / 6.0f;
    if (vars->unk_38 > 2.0f) previous_head = vars->previous_head;
    else previous_head = vars->pvar;
    ember_angle = (s32)rand_angle();
    particle_spawn_ember(&vars->previous_head, zero_vector, 3, 96, vars->rgb, ember_angle, 210000.0f, 200.0f, 0.95f, 0.0f, 0.0f);
    if (vars->unk_38 < 15.0f) {
        vars->unk_34 += 0.40000004f;
        vec_set_length(&vars->previous_head.x, &vars->unk_20.x, vars->unk_34);
        vec_set_length(&velocity, &vars->unk_20.x, 0.08000000566244125f);
        damage_info_fill(damage_info, moby, 0x10000, damage, &velocity);
        ((struct FireballDamage *)damage_info)->oclass = moby->oclass;
        vec_add_ba(&vars->previous_head, vars, &vars->previous_head);
        vec_set_length(&trail_point, &vars->unk_20.x, -0.40000004f);
        vec_add_ab(&trail_point, &trail_point, &vars->previous_head);
        was_hit = coll_line(&vars->previous_head, &previous_head, 16, moby->parent, damage_info);
        if (was_hit) {
            struct CollResult *collision = &coll_result;
            struct Moby *other = collision->moby;
            if (other != moby->parent && (other == 0 || other->oclass != 0x1C7F)) {
                hit_point = &collision->pos;
                vars->previous_head = *hit_point;
                if (!moby_is_triggered(moby)) {
                    galactic_ranger_shot_explode(hit_point, 20, vars->color);
                    moby_set_triggered(moby, 1);
                }
                moby_remove(moby);
                return;
            }
        }
        vec_set_length(&tail_step, &vars->unk_20.x, 0.40000004f);
        vec_add_ab(vars, vars, &tail_step);
        draw_callback_add(galactic_ranger_shot_draw, moby);
    } else if (vars->unk_38 < 90.0f) {
        if (0.40000004f < vec_distance_xy(vars, &vars->previous_head)) {
            vars->unk_34 += 0.40000004f;
            vec_set_length(&vars->previous_head.x, &vars->unk_20.x, vars->unk_34);
            vec_set_length(&velocity, &vars->unk_20.x, 0.08000000566244125f);
            damage_info_fill(damage_info, moby, 0x10000, damage, &velocity);
            ((struct FireballDamage *)damage_info)->oclass = moby->oclass;
            vec_add_ba(&vars->previous_head, vars, &vars->previous_head);
            vec_set_length(&trail_point, &vars->unk_20.x, -0.40000004f);
            vec_add_ab(&trail_point, &trail_point, &vars->previous_head);
            was_hit = coll_line(&vars->previous_head, &previous_head, 16, moby, damage_info);
            {
                struct Moby *other;
                if (was_hit) {
                    struct CollResult *collision = &coll_result;
                    other = collision->moby;
                    if (other != moby->parent && (other == 0 || other->oclass != 0x1625)) {
                        hit_point = &collision->pos;
                        vars->previous_head = *hit_point;
                        if (!moby_is_triggered(moby)) {
                            galactic_ranger_shot_explode(hit_point, 20, vars->color);
                            moby_set_triggered(moby, 1);
                        }
                        moby_remove(moby);
                        return;
                    }
                }
            }
            vec_set_length(&tail_step, &vars->unk_20.x, 1.0000001f);
            vec_add_ab(vars, vars, &tail_step);
            draw_callback_add(galactic_ranger_shot_draw, moby);
        }
    } else {
        galactic_ranger_shot_expire(&vars->previous_head);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L01_003B1358 */

/* localdecomp:start func_L01_003B1750 */

extern struct Moby *moby_spawn(s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ s32 unk_38;
} GalacticRangerShotUpdateParent;


/* Spawns a class 0x19C5 beam bolt starting at position a heading along b, with the given outer,
   inner, explosion and particle colors, damage and width. Returns it, or 0 if no moby slot is
   free. */
struct Moby *galactic_ranger_shot_spawn(GalacticRangerShotUpdateParent *parent, vu0_q *start, vu0_q *direction, s32 outer_color, s32 inner_color, s32 explosion_color, s32 particle_color, f32 damage, f32 width) {
    vu0_q vectors[2];
    struct Moby *moby;
    struct GalacticRangerShot2Vars *vars;

    vectors[0] = *start;
    vectors[1] = *direction;
    moby = moby_spawn(6597, 128);

    if (moby != 0) {
        moby->update_dist = 255;
        moby->draw_dist = 255;
        moby->in_view = 1;
        vars = moby->pvar;
        moby->state = 0;
        if (parent != 0) {
            moby->parent = parent;
            *(s64_003AFF80 *)&moby->light = *(s64_003AFF80 *)&parent->unk_38;
        }
        moby->position = vars->position;
        *(vu0_q *)&vars->position = vectors[0];
        *(vu0_q *)&vars->unk_20 = vectors[1];
        vars->width = width;
        vars->damage = damage;
        vars->outer_color = outer_color;
        vars->inner_color = inner_color;
        vars->explosion_color = explosion_color;
        vars->particle_color = particle_color;
        vars->unk_38 = 0;
        vars->unk_34 = 0;
    }
    return moby;
}
/* localdecomp:end func_L01_003B1750 */

/* localdecomp:start func_L01_003B1848 */
extern void galactic_ranger_shot_draw_beam(struct Moby *, void *);

/* Draw callback for a beam bolt: passes the start point stored in its pvars to the beam drawing. */
void galactic_ranger_shot_draw(struct Moby *moby)
{
    vu0_q start;
    start = *(vu0_q *)moby->pvar;
    galactic_ranger_shot_draw_beam(moby, &start);
}
/* localdecomp:end func_L01_003B1848 */

/* localdecomp:start func_L01_003B1870 */
#include "vu0.h"

typedef struct {
    vu0_v4 unk_00;
    vu0_v4 p1;
    u8 pad20[0x18];
    f32 unk_38;
    u8 pad3C[8];
    s32 unk_44;
    s32 unk_48;
    u8 pad4C[8];
    f32 unk_54;
} GalacticRangerShotVars;


extern vu0_v4 camera_position;
extern f32 galactic_ranger_beam_u[2];
extern f32 galactic_ranger_beam_v[2];
extern long fx_tex0(s32);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 rand_range_signed(f32, f32);
extern void fx_quad_draw(void *, s32, s32);

/* Draws a beam bolt as two camera-facing textured quads between its two ends, a wide outer one
   and a narrower inner one, with flickering width that shrinks near the end of its life. */
void galactic_ranger_shot_draw_beam(struct Moby *moby, void *start_point) {
    vu0_v4 v;
    MegaturretFlashQuad quad;
    vu0_v4 head_side;
    vu0_v4 tail_side;
    vu0_v4 axis;
    vu0_v4 X;
    vu0_v4 T;
    struct GalacticRangerShotVars *vars;
    f32 width;
    s32 i;
    s32 j;
    f32 *pu;
    f32 *pv;

    v = *(vu0_v4 *)start_point;
    vars = moby->pvar;
    width = vars->width;
    if (vars->unk_38 > 84.0f) {
        width = width * (1.0f - (vars->unk_38 - 84.0f) / 6.0f);
        if (width < 0.001f) {
            width = 0.001f;
        }
    }
    vec_sub_ba(&axis, &((GalacticRangerShotVars *)vars)->unk_00, &vars->previous_head);
    vec_sub_ba(&head_side, &((GalacticRangerShotVars *)vars)->unk_00, &camera_position);
    vec_sub_ba(&tail_side, &vars->previous_head, &camera_position);
    vec3_cross(&head_side, &head_side, &axis);
    vec_set_length(&head_side, &head_side, (vars->width + rand_range_signed(0.1f, 0.3f)) * width);
    vec3_cross(&tail_side, &tail_side, &axis);
    vec_set_length(&tail_side, &tail_side, (vars->width + rand_range_signed(0.1f, 0.3f)) * width);

    quad.tex0 = fx_tex0(0x3E);
    quad.unk_80 = 0x0000FF9000000260L;
    quad.unk_88 = 0x0000003000000048L;
    quad.unk_70 = 0;
    quad.col[0] = quad.col[1] = quad.col[2] = quad.col[3] = vars->unk_44;
    pu = &quad.uv[0];
    pv = &quad.uv[1];
    for (i = 0; i < 4; i++) {
        pu[i * 2] = galactic_ranger_beam_u[i * 2];
        pv[i * 2] = galactic_ranger_beam_v[i * 2];
    }
    vec_sub_ba(&T, &((GalacticRangerShotVars *)vars)->unk_00, &head_side);
    quad.m[0] = X = T;
    vec_add_ba(&T, &((GalacticRangerShotVars *)vars)->unk_00, &head_side);
    quad.m[1] = X = T;
    vec_sub_ba(&T, &vars->previous_head, &tail_side);
    quad.m[2] = X = T;
    vec_add_ba(&T, &vars->previous_head, &tail_side);
    quad.m[3] = X = T;
    fx_quad_draw(&quad, 0, 0);

    vec_sub_ba(&axis, &((GalacticRangerShotVars *)vars)->unk_00, &vars->previous_head);
    vec_sub_ba(&head_side, &((GalacticRangerShotVars *)vars)->unk_00, &camera_position);
    vec_sub_ba(&tail_side, &vars->previous_head, &camera_position);
    vec3_cross(&head_side, &head_side, &axis);
    vec_set_length(&head_side, &head_side, (vars->width * 0.5f + rand_range_signed(0.05f, 0.15f)) * width);
    vec3_cross(&tail_side, &tail_side, &axis);
    vec_set_length(&tail_side, &tail_side, (vars->width * 0.5f + rand_range_signed(0.05f, 0.15f)) * width);

    quad.tex0 = fx_tex0(0x3F);
    quad.unk_80 = 0x0000FF9000000260L;
    quad.unk_88 = 0x0000003000000048L;
    quad.unk_70 = 0;
    quad.col[0] = quad.col[1] = quad.col[2] = quad.col[3] = vars->unk_48;
    for (j = 0; j < 4; j++) {
        pu[j * 2] = galactic_ranger_beam_u[j * 2];
        pv[j * 2] = galactic_ranger_beam_v[j * 2];
    }
    vec_sub_ba(&T, &((GalacticRangerShotVars *)vars)->unk_00, &head_side);
    quad.m[0] = X = T;
    vec_add_ba(&T, &((GalacticRangerShotVars *)vars)->unk_00, &head_side);
    quad.m[1] = X = T;
    vec_sub_ba(&T, &vars->previous_head, &tail_side);
    quad.m[2] = X = T;
    vec_add_ba(&T, &vars->previous_head, &tail_side);
    quad.m[3] = X = T;
    fx_quad_draw(&quad, 0, 0);
}
/* localdecomp:end func_L01_003B1870 */

/* localdecomp:start func_L01_003B1D10 */
extern void explosion_spawn(s32, s32, s32, s32, s32, s32, s32, s32,
                          float, float, float, float,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32);
/* Spawns an explosion at the point, tinted with one color; the middle argument is ignored. */
void galactic_ranger_shot_explode(s32 position, s32 b, s32 color) {
    explosion_spawn(position, 0, 5, 0, 5, 5, 0, 0,
                  0.4f, 0.0f, 0.0f, 0.0f,
                  0, 0, 0, 0, 0, 0, 0x10000, 0, color,
                  color, color, color, color, color, color, color, 0x3064FF, 0);
}
/* localdecomp:end func_L01_003B1D10 */

/* localdecomp:start func_L01_003B1DB8 */
/* Does nothing; the beam bolt calls it when its life ends. */
void galactic_ranger_shot_expire(void) {

}
/* localdecomp:end func_L01_003B1DB8 */
