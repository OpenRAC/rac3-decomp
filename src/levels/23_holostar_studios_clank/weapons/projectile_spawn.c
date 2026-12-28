#include "common.h"
#include "names/levels/data_23.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "pvars/holostar_studios_clank.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ u8 kind;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ s16 source_class;
    /* 0x1C */ u8 pad1C[0x14];
} ProjectileHitRecord;

/* localdecomp:start func_L23_0032B060 */
extern struct Moby *moby_spawn(s32, s32);
extern void gravity_direction(void *, void *, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);

/* Spawns a projectile moby (class 0xF5D) at pos with velocity dir, the damage read from arg and
   the given scale, oriented along its flight and the local up direction. Returns the moby or 0. */
struct Moby *projectile_spawn(vu0_v4 *pos, vu0_v4 *dir, f32 *damage, f32 scale)
{
    vu0_v4 up;
    vu0_v4 fwd;
    struct Moby *moby;
    struct ProjectileL23Vars *vars;

    gravity_direction(pos, &up, 1);
    moby = moby_spawn(0xF5D, 0x80);
    if (moby != 0) {
        vars = moby->pvar;
        vars->unk_1C = *damage;
        vars->unk_10 = 0x43;
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->state = 0;
        *(vu0_v4 *)&moby->position = *pos;
        *(vu0_v4 *)&vars->unk_00 = *dir;
        vars->unk_18 = 0;
        vars->unk_14 = 0;
        vec_set_length(&fwd, dir, 1.0f);
        moby->scale = scale;
        *(vu0_v4 *)&moby->matrix[0] = fwd;
        vec3_cross(&moby->matrix[1], moby->matrix, &up);
        vec_set_length(&moby->matrix[1], &moby->matrix[1], 1.0f);
        vec3_cross(&moby->matrix[2], &moby->matrix[1], moby->matrix);
        moby->matrix[0].w = moby->matrix[1].w = moby->matrix[2].w = 0.0f;
    }
    return moby;
}
/* localdecomp:end func_L23_0032B060 */

/* localdecomp:start func_L23_0032B190 */
extern struct CollResult coll_hit_result;
__asm__(".extern D_L23_001E8780, 16");
extern s32 hero_moby[];
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_queue(void *, void *);
void projectile_explode(u8 *a0, s32 a1, s32 a2, f32 scale);

/* Projectile hit test for the segment from the given point to the moby's position, once it has
   travelled at least 1 unit. On hitting a moby (three classes are ignored, and so is the hero
   when the damage is 50 or more) it queues the damage, explodes and moves to state 2. */
void projectile_hit_test_holostar(struct Moby *moby, void *from)
{
    struct ProjectileHitTestHolostarVars *vars = moby->pvar;
    vu0_v4 dir;
    ProjectileHitRecord hit;
    vu0_v4 pos;
    struct Moby *target;

    if (vars->unk_18 < 1.0f)
        return;
    if (coll_line(from, &moby->position, 0, moby, 0) == 0)
        return;
    target = coll_hit_result.moby;
    if (target == 0)
        return;
    if (target->oclass == 0x1B6A || target->oclass == 0x1BD9 || target->oclass == 0x1BC7)
        return;
    if (target != hero_moby[0] || !(50.0f <= vars->damage)) {
        if (50.0f <= vars->damage)
            vars->damage = 50.1f;
        vec_set_length(&dir, vars, 1.0f);
        damage_info_fill(&hit, moby, 0x10B0003, vars->damage, &dir);
        hit.kind = 5;
        hit.source_class = moby->oclass;
        hit.unk_19 = 3;
        damage_queue(coll_hit_result.moby, &hit);
        projectile_explode(&moby->position, 10, 1, moby->scale);
        if (coll_hit_result.moby == 0) {
            pos = *(vu0_v4 *)&moby->position;
            projectile_explode((u8 *)&pos, 15, 0, moby->scale);
        }
        moby->state = 2;
    }
}
/* localdecomp:end func_L23_0032B190 */

/* localdecomp:start func_L23_0032B328 */
extern u32 projectile_glow_colour_large;
__asm__(".extern D_L23_001DCB70, 4");
extern u32 projectile_glow_colour_middle;
__asm__(".extern D_L23_001DCB74, 4");
extern u32 projectile_glow_colour_core;
__asm__(".extern D_L23_001DCB78, 4");
extern u32 projectile_trail_wide_colour;
__asm__(".extern D_L23_001DCB7C, 4");
extern s32 projectile_trail_wide_colour_end;
__asm__(".extern D_L23_001DCB80, 4");
extern u32 projectile_trail_second_colour;
__asm__(".extern D_L23_001DCB84, 4");
extern s32 projectile_trail_second_colour_end;
__asm__(".extern D_L23_001DCB88, 4");
extern u32 projectile_trail_third_colour;
__asm__(".extern D_L23_001DCB8C, 4");
extern s32 projectile_trail_third_colour_end;
__asm__(".extern D_L23_001DCB90, 4");
extern float projectile_draw_size;
__asm__(".extern D_L23_001DCB94, 4");
extern float vec_length(void *);
extern float rand_angle(void);
extern void fx_billboard(void *, s32, u32, s32, float, float, float);
extern void fx_moby_quad(void *, void *, s32, u32, s32, s32, float, float, float);

/* Draw callback for the projectile: advances the trail's scroll phase and the distance
   travelled, draws three glows, and after 1 unit of travel three trail quads. */
void projectile_draw_holostar(struct Moby *moby) {
    float zero_vec[4];
    struct ProjectileDrawHolostarVars *vars = moby->pvar;
    float scroll;
    float step_length;
    float glow_size;
#ifdef VERSION_KR
    float size_scale;
#endif

    *(vu0_q *)zero_vec = 0;
    zero_vec[3] = 1.0f;
    scroll = vars->tex - 0.1f;
    vars->tex = scroll;
    if (scroll <= -8.0f) {
        vars->tex = scroll + 8.0f;
    }
    step_length = vec_length(vars);
#ifdef VERSION_KR
    glow_size = projectile_draw_size;
#else
    glow_size = projectile_draw_size * 0.2f;
#endif
    vars->unk_18 = vars->unk_18 + step_length;
#ifdef VERSION_KR
    size_scale = moby->scale * 0.2f;
    glow_size = glow_size * size_scale;
#else
    glow_size = glow_size * moby->scale;
#endif
    fx_billboard(&moby->position, 0x31, projectile_glow_colour_large, 1, glow_size, 0.0f, rand_angle());
    fx_billboard(&moby->position, 0x31, projectile_glow_colour_middle, 1, projectile_draw_size * 0.1f * moby->scale, 0.0f, rand_angle());
    fx_billboard(&moby->position, 0x2F, projectile_glow_colour_core, 1, projectile_draw_size * 0.05f * moby->scale, 0.0f, rand_angle());
    if (vars->unk_18 > 1.0f) {
        fx_moby_quad(moby, zero_vec, 1, projectile_trail_wide_colour, projectile_trail_wide_colour_end, 0x17, projectile_draw_size * 0.02f * moby->scale,
                          projectile_draw_size * 0.4f, vars->tex);
        fx_moby_quad(moby, zero_vec, 1, projectile_trail_second_colour, projectile_trail_second_colour_end, 0x17, projectile_draw_size * 0.07f * moby->scale,
                          projectile_draw_size * 0.4f, vars->tex);
        fx_moby_quad(moby, zero_vec, 1, projectile_trail_third_colour, projectile_trail_third_colour_end, 0x17, projectile_draw_size * 0.07f * moby->scale,
                          projectile_draw_size * 0.4f, vars->tex);
    }
}
/* localdecomp:end func_L23_0032B328 */

/* localdecomp:start func_L23_0032B570 */
extern f32 rand_range(f32, f32);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Spawns the projectile's small explosion at a point, with a random size between 0.8 and 1.2
   times scale. The second and third arguments are not used. */
void projectile_explode(u8 *position, s32 unused_count, s32 unused_flag, f32 scale) {
    explosion_spawn(position, 0, 1, 4, 1, 4, 0, 0, rand_range(0.8f, 1.2f) * scale, 0.0f, 0.0f, 0.0f,
                      0, 0, 0, 0, 0, 0, 0, 0, 0xFF, 0x63F7, 0x402FFF, 0x20FF, 0x2FFF, 0x3024FF, 0x7F60A0FF, 0x680000FF, 0x3064FF, 1);
}
/* localdecomp:end func_L23_0032B570 */
