#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/variants/levels/shared/weapons/galactic_ranger_shot_update.h"

typedef int s128 __attribute__((mode(TI)));
typedef int s64_003AFF80 __attribute__((mode(DI)));

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L01_003B1350 */
/* Does nothing. */
void func_L01_003B1350(void) {

}
/* localdecomp:end func_L01_003B1350 */

/* localdecomp:start func_L01_003B1358 */
#include "vu0.h"
extern u8 zero_vector[] __attribute__((section(".sdata")));
void galactic_ranger_shot_draw(char *);
typedef struct { u8 pad[0x18]; u8 *hit; u8 pad1C[4]; vu0_v4 pos; } GalacticRangerShotCollResult;
extern GalacticRangerShotCollResult coll_result;
/* Update of a beam bolt: each frame the tail advances along the bolt's direction and the head is
   placed a growing distance ahead of it, with the tail moving faster after 15 frames. On hitting
   something it spawns an explosion and removes itself; its damage fades after 84 frames and it
   ends at 90. */
void galactic_ranger_shot_update(u8 *moby) {
    extern f32 rand_angle(void);
    extern u8 *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    extern void vec_set_length(void *, void *, f32);
    extern f32 vec_distance_xy(void *, void *);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern s32 coll_line(void *, void *, s32, void *, void *);
    extern void draw_callback_add(void (*)(char *), u8 *);
    extern s32 moby_is_triggered(void *);
    extern void galactic_ranger_shot_explode(s32, s32, s32);
    extern void moby_set_triggered(void *, s32);
    extern void moby_remove(u8 *);
    extern void galactic_ranger_shot_expire(void *);
    vu0_v4 previous_head, velocity;
    u8 damage_info[0x30];
    vu0_v4 trail_point, tail_step;
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 damage = *(f32 *)(vars + 0x3C);
    vu0_v4 *hit_point;
    s32 was_hit;
    s32 ember_angle;
    *(f32 *)(vars + 0x38) += 1.0f;
    if (*(f32 *)(vars + 0x38) > 84.0f) damage *= 1.0f - (*(f32 *)(vars + 0x38) - 84.0f) / 6.0f;
    if (*(f32 *)(vars + 0x38) > 2.0f) previous_head = *(vu0_v4 *)(vars + 0x10);
    else previous_head = *(vu0_v4 *)vars;
    ember_angle = (s32)rand_angle();
    particle_spawn_ember(vars + 0x10, zero_vector, 3, 96, *(s32 *)(vars + 0x50), ember_angle, 210000.0f, 200.0f, 0.95f, 0.0f, 0.0f);
    if (*(f32 *)(vars + 0x38) < 15.0f) {
        *(f32 *)(vars + 0x34) += 0.40000004f;
        vec_set_length((f32 *)(vars + 0x10), (f32 *)(vars + 0x20), *(f32 *)(vars + 0x34));
        vec_set_length((f32 *)&velocity, (f32 *)(vars + 0x20), 0.08000000566244125f);
        damage_info_fill(damage_info, moby, 0x10000, damage, &velocity);
        *(u16 *)(damage_info + 0x1A) = *(u16 *)(moby + 0xAA);
        vec_add_ba(vars + 0x10, vars, vars + 0x10);
        vec_set_length((f32 *)&trail_point, (f32 *)(vars + 0x20), -0.40000004f);
        vec_add_ab(&trail_point, &trail_point, vars + 0x10);
        was_hit = coll_line(vars + 0x10, &previous_head, 16, *(void **)(moby + 0xB8), damage_info);
        if (was_hit) {
            GalacticRangerShotCollResult *collision = &coll_result;
            u8 *other = collision->hit;
            if (other != *(u8 **)(moby + 0xB8) && (other == 0 || *(s16 *)(other + 0xAA) != 0x1C7F)) {
                hit_point = &collision->pos;
                *(vu0_q *)(vars + 0x10) = *(vu0_q *)hit_point;
                if (!moby_is_triggered(moby)) {
                    galactic_ranger_shot_explode((s32)hit_point, 20, *(s32 *)(vars + 0x4C));
                    moby_set_triggered(moby, 1);
                }
                moby_remove(moby);
                return;
            }
        }
        vec_set_length((f32 *)&tail_step, (f32 *)(vars + 0x20), 0.40000004f);
        vec_add_ab(vars, vars, &tail_step);
        draw_callback_add(galactic_ranger_shot_draw, moby);
    } else if (*(f32 *)(vars + 0x38) < 90.0f) {
        if (0.40000004f < vec_distance_xy(vars, vars + 0x10)) {
            *(f32 *)(vars + 0x34) += 0.40000004f;
            vec_set_length((f32 *)(vars + 0x10), (f32 *)(vars + 0x20), *(f32 *)(vars + 0x34));
            vec_set_length((f32 *)&velocity, (f32 *)(vars + 0x20), 0.08000000566244125f);
            damage_info_fill(damage_info, moby, 0x10000, damage, &velocity);
            *(u16 *)(damage_info + 0x1A) = *(u16 *)(moby + 0xAA);
            vec_add_ba(vars + 0x10, vars, vars + 0x10);
            vec_set_length((f32 *)&trail_point, (f32 *)(vars + 0x20), -0.40000004f);
            vec_add_ab(&trail_point, &trail_point, vars + 0x10);
            was_hit = coll_line(vars + 0x10, &previous_head, 16, moby, damage_info);
            {
                u8 *other;
                if (was_hit) {
                    GalacticRangerShotCollResult *collision = &coll_result;
                    other = collision->hit;
                    if (other != *(u8 **)(moby + 0xB8) && (other == 0 || *(s16 *)(other + 0xAA) != 0x1625)) {
                        hit_point = &collision->pos;
                        *(vu0_q *)(vars + 0x10) = *(vu0_q *)hit_point;
                        if (!moby_is_triggered(moby)) {
                            galactic_ranger_shot_explode((s32)hit_point, 20, *(s32 *)(vars + 0x4C));
                            moby_set_triggered(moby, 1);
                        }
                        moby_remove(moby);
                        return;
                    }
                }
            }
            vec_set_length((f32 *)&tail_step, (f32 *)(vars + 0x20), 1.0000001f);
            vec_add_ab(vars, vars, &tail_step);
            draw_callback_add(galactic_ranger_shot_draw, moby);
        }
    } else {
        galactic_ranger_shot_expire(vars + 0x10);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L01_003B1358 */

/* localdecomp:start func_L01_003B1750 */

extern u8 *moby_spawn(s32, s32);

/* Spawns a class 0x19C5 beam bolt starting at position a heading along b, with the given outer,
   inner, explosion and particle colors, damage and width. Returns it, or 0 if no moby slot is
   free. */
u8 *galactic_ranger_shot_spawn(u8 *parent, s128 *start, s128 *direction, s32 outer_color, s32 inner_color, s32 explosion_color, s32 particle_color, f32 damage, f32 width) {
    s128 vectors[2];
    u8 *moby;
    u8 *vars;

    vectors[0] = *start;
    vectors[1] = *direction;
    moby = moby_spawn(6597, 128);

    if (moby != 0) {
        moby[48] = 255;
        *(s16 *)(moby + 50) = 255;
        moby[49] = 1;
        vars = *(u8 **)(moby + 104);
        moby[32] = 0;
        if (parent != 0) {
            *(u8 **)(moby + 184) = parent;
            *(s64_003AFF80 *)(moby + 56) = *(s64_003AFF80 *)(parent + 56);
        }
        *(s128 *)(moby + 16) = *(s128 *)vars;
        *(s128 *)vars = vectors[0];
        *(s128 *)(vars + 32) = vectors[1];
        *(f32 *)(vars + 84) = width;
        *(f32 *)(vars + 60) = damage;
        *(s32 *)(vars + 68) = outer_color;
        *(s32 *)(vars + 72) = inner_color;
        *(s32 *)(vars + 76) = explosion_color;
        *(s32 *)(vars + 80) = particle_color;
        *(s32 *)(vars + 56) = 0;
        *(s32 *)(vars + 52) = 0;
    }
    return moby;
}
/* localdecomp:end func_L01_003B1750 */

/* localdecomp:start func_L01_003B1848 */
extern void galactic_ranger_shot_draw_beam(char *, void *);

/* Draw callback for a beam bolt: passes the start point stored in its pvars to the beam drawing. */
void galactic_ranger_shot_draw(char *moby)
{
    u128_t start;
    start = **(u128_t **)(moby + 0x68);
    galactic_ranger_shot_draw_beam(moby, &start);
}
/* localdecomp:end func_L01_003B1848 */

/* localdecomp:start func_L01_003B1870 */
#include "vu0.h"

typedef struct {
    vu0_v4 p0;
    vu0_v4 p1;
    u8 pad20[0x18];
    f32 f38;
    u8 pad3C[8];
    s32 w44;
    s32 w48;
    u8 pad4C[8];
    f32 f54;
} GalacticRangerShotVars;

typedef struct {
    vu0_v4 m[4];
    u32 col[4];
    f32 uv[8];
    long l70;
    long l78;
    long l80;
    long l88;
} GalacticRangerBeamQuad;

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
void galactic_ranger_shot_draw_beam(char *moby, void *start_point) {
    vu0_v4 v;
    GalacticRangerBeamQuad quad;
    vu0_v4 head_side;
    vu0_v4 tail_side;
    vu0_v4 axis;
    vu0_v4 X;
    vu0_v4 T;
    GalacticRangerShotVars *vars;
    f32 width;
    s32 i;
    s32 j;
    f32 *pu;
    f32 *pv;

    v = *(vu0_v4 *)start_point;
    vars = *(GalacticRangerShotVars **)(moby + 0x68);
    width = vars->f54;
    if (vars->f38 > 84.0f) {
        width = width * (1.0f - (vars->f38 - 84.0f) / 6.0f);
        if (width < 0.001f) {
            width = 0.001f;
        }
    }
    vec_sub_ba(&axis, &vars->p0, &vars->p1);
    vec_sub_ba(&head_side, &vars->p0, &camera_position);
    vec_sub_ba(&tail_side, &vars->p1, &camera_position);
    vec3_cross(&head_side, &head_side, &axis);
    vec_set_length(&head_side, &head_side, (vars->f54 + rand_range_signed(0.1f, 0.3f)) * width);
    vec3_cross(&tail_side, &tail_side, &axis);
    vec_set_length(&tail_side, &tail_side, (vars->f54 + rand_range_signed(0.1f, 0.3f)) * width);

    quad.l78 = fx_tex0(0x3E);
    quad.l80 = 0x0000FF9000000260L;
    quad.l88 = 0x0000003000000048L;
    quad.l70 = 0;
    quad.col[0] = quad.col[1] = quad.col[2] = quad.col[3] = vars->w44;
    pu = &quad.uv[0];
    pv = &quad.uv[1];
    for (i = 0; i < 4; i++) {
        pu[i * 2] = galactic_ranger_beam_u[i * 2];
        pv[i * 2] = galactic_ranger_beam_v[i * 2];
    }
    vec_sub_ba(&T, &vars->p0, &head_side);
    quad.m[0] = X = T;
    vec_add_ba(&T, &vars->p0, &head_side);
    quad.m[1] = X = T;
    vec_sub_ba(&T, &vars->p1, &tail_side);
    quad.m[2] = X = T;
    vec_add_ba(&T, &vars->p1, &tail_side);
    quad.m[3] = X = T;
    fx_quad_draw(&quad, 0, 0);

    vec_sub_ba(&axis, &vars->p0, &vars->p1);
    vec_sub_ba(&head_side, &vars->p0, &camera_position);
    vec_sub_ba(&tail_side, &vars->p1, &camera_position);
    vec3_cross(&head_side, &head_side, &axis);
    vec_set_length(&head_side, &head_side, (vars->f54 * 0.5f + rand_range_signed(0.05f, 0.15f)) * width);
    vec3_cross(&tail_side, &tail_side, &axis);
    vec_set_length(&tail_side, &tail_side, (vars->f54 * 0.5f + rand_range_signed(0.05f, 0.15f)) * width);

    quad.l78 = fx_tex0(0x3F);
    quad.l80 = 0x0000FF9000000260L;
    quad.l88 = 0x0000003000000048L;
    quad.l70 = 0;
    quad.col[0] = quad.col[1] = quad.col[2] = quad.col[3] = vars->w48;
    for (j = 0; j < 4; j++) {
        pu[j * 2] = galactic_ranger_beam_u[j * 2];
        pv[j * 2] = galactic_ranger_beam_v[j * 2];
    }
    vec_sub_ba(&T, &vars->p0, &head_side);
    quad.m[0] = X = T;
    vec_add_ba(&T, &vars->p0, &head_side);
    quad.m[1] = X = T;
    vec_sub_ba(&T, &vars->p1, &tail_side);
    quad.m[2] = X = T;
    vec_add_ba(&T, &vars->p1, &tail_side);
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
