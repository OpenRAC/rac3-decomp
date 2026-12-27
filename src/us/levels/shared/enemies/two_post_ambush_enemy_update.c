#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L08_0039FF30 */
extern vu0_v4 hero_position_us;
extern u8 D_L08_001D66B0_0039FF30[8];
extern f32 D_L08_001DE280_0039FF30;
__asm__(".extern D_L08_001DE280_0039FF30, 4");
extern s32 ambush_burst_splash_start_color_a_us;
__asm__(".extern D_L08_001DE2A0, 4");
extern s32 ambush_burst_splash_end_color_a_us;
__asm__(".extern D_L08_001DE2A4, 4");
extern s32 D_L08_001DE2A8_0039FF30;
__asm__(".extern D_L08_001DE2A8_0039FF30, 4");
extern s32 D_L08_001DE2AC_0039FF30;
__asm__(".extern D_L08_001DE2AC_0039FF30, 4");
extern s32 D_L08_001DE2B0_0039FF30;
__asm__(".extern D_L08_001DE2B0_0039FF30, 4");
extern s32 D_L08_001DE2B4_0039FF30;
__asm__(".extern D_L08_001DE2B4_0039FF30, 4");
extern s32 D_L08_001DE2B8_0039FF30;
__asm__(".extern D_L08_001DE2B8_0039FF30, 4");
extern s32 D_L08_001DE2BC_0039FF30;
__asm__(".extern D_L08_001DE2BC_0039FF30, 4");
extern s32 D_L08_001DE2C0_0039FF30;
__asm__(".extern D_L08_001DE2C0_0039FF30, 4");
extern f32 D_L08_001DE2C4_0039FF30;
__asm__(".extern D_L08_001DE2C4_0039FF30, 4");
extern f32 D_L08_001DE2C8_0039FF30;
__asm__(".extern D_L08_001DE2C8_0039FF30, 4");
extern f32 D_L08_001DE2CC_0039FF30;
__asm__(".extern D_L08_001DE2CC_0039FF30, 4");
extern f32 D_L08_001DE2D0_0039FF30;
__asm__(".extern D_L08_001DE2D0_0039FF30, 4");

extern void vec_set_length_us(void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);
extern f32 rand_range_signed_us(f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern f32 rand_range_us(f32, f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern s32 particle_spawn_three_phase_us(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern s32 rand_int_us(s32, s32);
extern void particle_spawn_cold_splash(void *, void *, f32, s32, s32, s16, s32);
extern void *thrown_explosive_spawn_us(void *, void *, void *, f32, f32);
extern void particle_spray_along_axis_us(void *, void *, void *);

/* Burst effect at origin: particles and splashes thrown towards the hero from the moby, one
   thrown object from `thrown_explosive_spawn` and a spray from `particle_spray_along_axis`. */
void ambush_enemy_burst_effect_us(struct Moby *m, u8 *t) {
    vu0_v4 d;
    vu0_v4 x;
    vu0_v4 rot;
    vu0_v4 unused; /* never used: retail's frame has a dead 16-byte slot at 0x40 */
    vu0_v4 pos;
    vu0_v4 tmp;
    s32 i;
    s32 c1, c2;
    f32 g, f;

    vec_sub_ab(&d, &hero_position_us, &m->position);
    vec_set_length_us(&d, &d, 1.0f);
    rot = m->matrix[2];
    vec3_cross_us(&x, &rot, &d);
    for (i = 0; i < 10; i++) {
        vec_scale_us(&tmp, &rot, rand_range_signed_us(0.0f, 0.5f));
        vec_add_ab(&pos, &tmp, &d);
        vec_scale_us(&tmp, &x, rand_range_signed_us(0.0f, 0.5f));
        vec_add_ab(&pos, &tmp, &pos);
        vec_scale_us(&pos, &pos, rand_range_us(D_L08_001DE2D0_0039FF30 * 0.4f, D_L08_001DE2D0_0039FF30) * 0.016666668f);
        c1 = colour_lerp_us(ambush_burst_splash_start_color_a_us, D_L08_001DE2A8_0039FF30, rand_range_us(0.0f, 1.0f));
        c2 = colour_lerp_us(ambush_burst_splash_end_color_a_us, D_L08_001DE2AC_0039FF30, rand_range_us(0.0f, 1.0f));
        g = rand_range_us((f32)D_L08_001DE2B8_0039FF30 * 0.5f, (f32)D_L08_001DE2B8_0039FF30 * 2.5f);
        particle_spawn_three_phase_us(t, &pos, D_L08_001D66B0_0039FF30, c1, c2, D_L08_001DE2B0_0039FF30, D_L08_001DE2B4_0039FF30,
            (s32)g, -1);
        vec_scale_us(&pos, &pos, rand_range_us(1.5f, 2.5f));
        f = rand_range_us(D_L08_001DE2C4_0039FF30, D_L08_001DE2C8_0039FF30) * 210000.0f;
        particle_spawn_cold_splash(t, &pos, f, D_L08_001DE2BC_0039FF30, D_L08_001DE2C0_0039FF30, rand_int_us(0x78, 0xF0), 0);
    }
    vec_scale_us(&tmp, &rot, rand_range_signed_us(0.0f, 0.75f));
    vec_add_ab(&pos, &tmp, &d);
    vec_scale_us(&tmp, &x, rand_range_signed_us(0.0f, 0.5f));
    vec_add_ab(&pos, &tmp, &pos);
    vec_scale_us(&pos, &pos, rand_range_us(D_L08_001DE2CC_0039FF30 * 0.7f, D_L08_001DE2CC_0039FF30) * 0.016666668f);
    thrown_explosive_spawn_us(t, &pos, m, 0.0f, D_L08_001DE280_0039FF30);
    particle_spray_along_axis_us(m, t, &d);
}
/* localdecomp:end func_L08_0039FF30 */
