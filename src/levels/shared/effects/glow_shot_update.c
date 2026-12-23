#include "common.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/effects/glow_shot_update.h"
#include "vu0.h"

/* localdecomp:start func_L07_003E40D0 */
typedef struct {
    f32 x, y, z, w;
    f32 f10;
    f32 f14;
    u8 b18;
    u8 b19;
    u16 h1A;
    u8 pad1C[4];
    u8 pad20[16];
} __attribute__((aligned(16))) Ev_003E22E0;

typedef struct {
    f32 f00;
    f32 f04;
    f32 f08;
    u8 pad0C[8];
    s32 age;
    s32 light_slot;
    s32 owner;
    u8 pad20[4];
    f32 damage;
    s32 damage_flags;
    s32 lifetime;
    s32 w30;
    f32 gravity;
    s32 coll_mask;
    u8 pad3C[4];
    vu0_v4 hist[4];
} GlowShotPvars;

typedef struct {
    f32 f00;
    f32 f04;
    f32 f08;
    s32 w0C;
    vu0_v4 v10;
} GlowShotLightSlot;

typedef struct {
    u8 pad00[0x18];
    u8 *p18;
    u8 pad1C[4];
    vu0_v4 v20;
} GlowShotCollResult;

typedef struct {
    u8 pad00[0x5C];
    u8 *p5C;
} GlowShotTextureLists;

extern u8 zero_vector[8];
__asm__(".extern D_L07_001D66B0, 16");
extern GlowShotCollResult coll_line_result;
extern GlowShotLightSlot light_slots[];
extern GlowShotTextureLists particle_texture_lists_l07;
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
extern u8 *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void draw_callback_add(void *, void *);

/* Update of the shot: falls under its gravity, damages what it hits, keeps a light on itself,
   faces its velocity, leaves embers and a short position history, and explodes on a hit, after
   its lifetime or on request. */
void glow_shot_update(u8 *moby) {
    vu0_v4 prev_pos;
    vu0_v4 v10;
    Ev_003E22E0 damage;
    GlowShotPvars *vars;
    u8 *particle;
    u8 *hit_moby;
    GlowShotLightSlot *light;
    s32 hit;
    vu0_v4 *hp;
    s32 r;
    s32 i;
    f32 f;
    f32 g;

    vars = *(GlowShotPvars **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        *(vu0_q *)&prev_pos = *(vu0_q *)(moby + 0x10);
        vars->f08 = vars->f08 + vars->gravity;
        vec_add_ab(moby + 0x10, vars, moby + 0x10);
        if (*(f32 *)(moby + 0x10) < 2.0f || *(f32 *)(moby + 0x10) > 1021.0f || *(f32 *)(moby + 0x14) < 2.0f || *(f32 *)(moby + 0x14) > 1021.0f || *(f32 *)(moby + 0x18) < 2.0f || *(f32 *)(moby + 0x18) > 1021.0f) {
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
        hit = coll_line(&prev_pos, moby + 0x10, r, moby, 0);
        if (hit != 0) {
            hit_moby = coll_line_result.p18;
            if (hit_moby != 0 && *(s16 *)(hit_moby + 0xAA) == 0x186D && hit_moby[0x20] != 2 && hit_moby[0x20] != 5) {
                hit_moby[0x20] = 4;
            }
        }
        moby_list_coll_off();
        if (hit != 0) {
            if (!(coll_line_result.p18 != 0 && ((s32)coll_line_result.p18 == vars->owner || *(s16 *)(coll_line_result.p18 + 0xAA) == 0x199B || *(s16 *)(coll_line_result.p18 + 0xAA) == 0x199C || *(s16 *)(coll_line_result.p18 + 0xAA) == 0x199A) && coll_line_result.p18 != 0)) {
                *(vu0_q *)(moby + 0x10) = *(vu0_q *)&coll_line_result.v20;
                moby[0x20] = 1;
                *(vu0_q *)&v10 = *(vu0_q *)vars;
                vec_scale(&v10, &v10, 2.0f);
                v10.w = 5627.925f;
                damage_info_fill(&damage, moby, vars->damage_flags, vars->damage, &v10);
                damage.b18 = 0;
                damage.b19 = 1;
                damage.h1A = *(u16 *)(moby + 0xAA);
                if (coll_line_result.p18 != 0) {
                    if ((s32)coll_line_result.p18 != vars->owner) {
                        ball_damage(&coll_line_result.v20, 0, vars->owner, &damage, *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 1.25f);
                    }
                } else {
                    ball_damage(&coll_line_result.v20, 0, vars->owner, &damage, *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 1.25f);
                }
            }
        }
        if (vars->light_slot == -1) {
            vars->light_slot = light_add_floats(moby + 0x10, 5.0f, 0.0f, 0.45f, 0.2f, 1.0f);
        } else {
            light = &light_slots[vars->light_slot];
            light->v10 = *(vu0_v4 *)(moby + 0x10);
            light->v10.z = light->v10.z + 1.0f;
            light->v10.w = 5.0f;
            light->f00 = 0.45f;
            light->f04 = 0.2f;
            light->f08 = 1.0f;
            light->w0C = 0;
        }
        if (vars->age > vars->lifetime) {
            glow_shot_explode(moby, vars);
        }
        break;
    case 1:
        glow_shot_explode(moby, vars);
        break;
    }
    *(f32 *)(moby + 0xF4) = -fast_atan2(vec_length_xy(vars), vars->f08);
    *(f32 *)(moby + 0xF8) = fast_atan2(vars->f00, vars->f04);
    *(f32 *)(moby + 0xF0) = angle_add(*(f32 *)(moby + 0xF0), 0.13962635f);
    moby_point_position(moby, 0, &v10);
    r = rand_below(0x28);
    f = *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 0.6f * 210000.0f;
    g = rand_range(500.0f, 1500.0f);
    particle = particle_spawn_ember(&v10, zero_vector, 0x11, 0x60, 0x101010, r, f, g, 1.0f, 0.0f, 0.0f);
    if (particle != 0) {
        particle[2] = *particle_texture_lists_l07.p5C;
        particle[3] = 0x44;
    }
    *(vu0_q *)&damage = *(vu0_q *)&v10;
    i = 3;
    hp = &vars->hist[2];
    for (; i > 0; i--) {
        hp[1] = hp[0];
        hp--;
    }
    vars->hist[0] = *(vu0_v4 *)&damage;
    vars->w30 = vars->w30 + 1;
    if (vars->w30 >= 4) {
        draw_callback_add(glow_shot_draw, moby);
    }
}
/* localdecomp:end func_L07_003E40D0 */
