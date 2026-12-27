#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `beam_hit_sparks` in
 * src/levels/03_starship_phoenix/weapons/beam_emitter_update.c. Constants changed from PAL to
 * NTSC-U: 0.02 -> 0.0166667; 0.00392 -> 0.00272222.
 */
#include "vu0.h"
extern void beam_hit_sparks_us(void *);
#include "vu0.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/weapons_types.h"
extern f32 rand_range_us(f32, f32);

/* localdecomp:start func_L03_00394CA8 */
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern f32 rand_angle_us(void);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
__asm__(".extern D_L03_001D66B0_00394CA8, 16");
extern u8 D_L03_001D66B0_00394CA8;
extern struct ParticleTextureLists particle_texture_lists_l03_us;
static __inline__ f32 size_00396320(f32 x)
{
    return x * 210000.0f;
}
/* Spawns the particles where the beam hits: two flashes and twenty pairs of sparks. */
void beam_hit_sparks_us(void *arg) {
    f32 v[4];
    f32 t;
    s32 c = 0;
    s32 i;
    BeamHitParticle *s;
    s = (BeamHitParticle *)particle_spawn_flame(arg, &D_L03_001D66B0_00394CA8, 15, 0xFFFFFF, 1, 127, 127, size_00396320(4.0f), size_00396320(2.0f), 0.0f, 0);
    if (s) {
        s->unk_02 = *particle_texture_lists_l03_us.texture;
        c = s->frame + 0x20;
    }
    s = (BeamHitParticle *)particle_spawn_flame(arg, &D_L03_001D66B0_00394CA8, 15, 0x40FF40, 1, 64, 32, size_00396320(6.0f), size_00396320(6.0f), 0.0f, 0);
    if (s) {
        s->unk_02 = *particle_texture_lists_l03_us.texture;
        s->frame = c;
    }
    for (i = 0; i < 20; i++) {
        s32 n;
        f32 a, b, u;
        u = (rand_range_us(-1.0f, 1.0f) + 4.0f) * 0.0166666675f;
        a = rand_angle_us();
        b = rand_angle_us();
        dir_from_angles_us(v, u, a, b);
        n = rand_int_us(-10, 10) + 30;
        t = rand_range_us(-0.4f, 0.4f) + 0.8f;
        s = (BeamHitParticle *)particle_spawn_flame(arg, v, n, 0x40FF40, rand_below_us(2) ? -1 : 1, 64, 32, size_00396320(t), size_00396320(t), 0.00272222236f, 0);
        if (s) {
            s->unk_02 = *particle_texture_lists_l03_us.texture;
            c = s->frame + 0x20;
        }
        s = (BeamHitParticle *)particle_spawn_flame(arg, v, n, 0xF7F7F7, rand_below_us(2) ? -1 : 1, 48, 48, size_00396320(t * 0.6f), size_00396320(t * 0.6f), 0.00272222236f, 0);
        if (s) {
            s->unk_02 = *particle_texture_lists_l03_us.texture;
            s->frame = c;
        }
    }
}
/* localdecomp:end func_L03_00394CA8 */
