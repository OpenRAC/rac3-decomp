#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/weapons_types.h"
#include "structs/moby.h"

extern void moby_remove_us(void *);

/* localdecomp:start func_L39_0053DFA0 */
#include "vu0.h"


extern s32 coll_hit_moby_mp_us __attribute__((section(".data")));
extern f32 zero_vector_mp_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AF30_0053DFA0, 4");
__asm__(".extern D_L39_0024AF50_0053DFA0, 4");
__asm__(".extern D_L39_0024AF54_0053DFA0, 4");
extern f32 D_L39_0024AF30_0053DFA0;
extern s32 D_L39_0024AF50_0053DFA0;
extern s32 D_L39_0024AF54_0053DFA0;

extern void ball_damage_pushed(f32, f32, f32, void *, void *, s32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 coll_line_us(void *, void *, s32, void *, void *);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void vec_scale_us(void *, void *, f32);
extern f32 rand_range_mp_us(f32, f32);
extern void particle_spawn_sparkle(void *, s32, s32, s32, s32, f32 *, f32, f32, f32, s32);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern void draw_callback_add(void *, void *);
extern void gfx_draw_two_layered_sprites(void);

/* Update of a projectile: flies it by its velocity, explodes it with area damage when it hits
   something or after 240 frames, spins it, and in state 1 leaves sparkles and removes it. */
void update_impact_projectile_us(struct Moby *a0) {
    ImpactProjectileVars *s = *(ImpactProjectileVars **)&a0->pvar;
    vu0_v4 v0;
    ImpactDamageRecord c;
    vu0_v4 v40;
    vu0_v4 v50;
    f32 r;

    s->unk_24 = s->unk_24 + 1;
    if (s->unk_24 > 240) {
        ball_damage_pushed(0.6f, s->radius, 0.0f, a0, &a0->position, 0x10001, 0, 1, 0);
        moby_set_state(a0, 1, -1);
    }
    switch (a0->state) {
    case 0:
        vec_add_ba(&v0, &a0->position, &s->unk_00);
        damage_info_fill(&c, a0, 1, s->radius, s);
        c.unk_1A = *(u16 *)&a0->oclass;
        if (coll_line_us(&a0->position, &v0, 0, a0, &c) != 0 || coll_sphere_push(&a0->position, 0, a0, 0.3f) != 0) {
            if (coll_hit_moby_mp_us == 0 || coll_hit_moby_mp_us != s->unk_10) {
                ball_damage_pushed(0.6f, s->radius, 0.0f, a0, &a0->position, 0x10001, 0, 1, 0);
                moby_set_state(a0, 1, -1);
                return;
            }
        }
        a0->position = v0;
        vec_scale_us(&v40, s, -0.5f);
        qzero(&v50);
        break;
    case 1:
        r = rand_range_mp_us(8.0f, 10.0f);
        particle_spawn_sparkle(&a0->position, 15, D_L39_0024AF50_0053DFA0, 0, 10, zero_vector_mp_us, r * 0.3f, r, 0.0f, 0);
        particle_spawn_sparkle(&a0->position, 15, D_L39_0024AF54_0053DFA0, 1, -10, zero_vector_mp_us, r * 0.04f, r * 0.4f, 0.0f, 0);
        moby_remove_us(a0);
        return;
    }
    vec_rotate_axis_us(&a0->matrix[2], &a0->matrix[2], &a0->matrix[1], D_L39_0024AF30_0053DFA0 * DEG_TO_RAD(1.0f));
    vec_rotate_axis_us(&a0->matrix[0], &a0->matrix[0], &a0->matrix[1], D_L39_0024AF30_0053DFA0 * DEG_TO_RAD(1.0f));
    draw_callback_add(gfx_draw_two_layered_sprites, a0);
}
/* localdecomp:end func_L39_0053DFA0 */
