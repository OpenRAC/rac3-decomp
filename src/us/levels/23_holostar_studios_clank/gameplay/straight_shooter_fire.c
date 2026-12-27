#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "pvars/holostar_studios_clank.h"
#include "structs/moby.h"

#include "vu0.h"
#include "structs/hero.h"


extern struct Hero hero_us;
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 rand_range_us(f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern s32 rand_int_us(s32, s32);
extern s32 particle_spawn_three_phase_us(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern u8 *holostar_projectile_spawn_us(s32, vu0_q *, vu0_q *, s32, s32, s32);
extern s32 D_L23_001DE220_003A9F80;
__asm__(".extern D_L23_001DE220_003A9F80, 4");

/* localdecomp:start func_L23_003A9F80 */
void straight_shooter_fire(struct Moby *self)
{
    struct StraightShooterVars *s = self->pvar;
    vu0_v4 a, d, w, c;
    s32 i;
    s32 r1, r2;

    a.x = fast_cos_us(self->rotation.z) * 0.1f;
    a.y = fast_sin_us(self->rotation.z) * 0.1f;
    a.z = 1.0f;
    vec_add_ba(&a, &a, &self->position);
    vec_sub_ab(&d, &hero_us.pickup_point, &self->position);
    vec_set_length_us(&d, &d, 1.0f);
    for (i = 9; i >= 0; i--) {
        w = d;
        w.x += rand_range_us(-0.333333343f, 0.333333343f);
        w.y += rand_range_us(-0.333333343f, 0.333333343f);
        w.z += rand_range_us(-0.333333343f, 0.333333343f);
        vec_scale_us(&w, &w, 0.25f);
        w.w = rand_range_us(0.5f, 1.0f);
        qzero(&c);
        c.z = 0.01f;
        c.w = 1.2f;
        r1 = rand_int_us(20, 30);
        r2 = rand_int_us(10, 20);
        particle_spawn_three_phase_us(&a, &w, &c, 0x80406060, 0x80808080, 1, r1, r2, -1);
    }
    holostar_projectile_spawn_us((s32)self, (vu0_q *)&a, (vu0_q *)&d, (s32)hero_us.body_moby, 180, 0);
    s->cooldown = D_L23_001DE220_003A9F80;
}
/* localdecomp:end func_L23_003A9F80 */
