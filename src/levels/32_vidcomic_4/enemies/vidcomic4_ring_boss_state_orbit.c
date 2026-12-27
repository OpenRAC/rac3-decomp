#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_4.h"
#include "structs/moby.h"
#include "structs/vidcomic_4_records.h"
#include "vu0.h"


/* localdecomp:start func_L32_003A0BB8 */
__asm__(".extern D_L32_001DE6D4, 4");
__asm__(".extern D_L32_001DE6C8, 4");
extern f32 ring_hold_spin_speed;
extern f32 ring_radius;
void vidcomic4_ring_boss_place_orbiters(void *, f32, f32);
void vidcomic4_ring_boss_set_orbiter_mode(void *, s32, f32);
void vidcomic4_ring_boss_set_ring_state(void *, s32);

/* Ring state that holds the six orbiters at full spin and radius. Once an attack is requested
   (pvars +0x228) it switches to ring state 1. */
void vidcomic4_ring_boss_state_orbit(struct Moby *moby) {
    struct Vidcomic4RingBossVars *pvars = moby->pvar;

    vidcomic4_ring_boss_place_orbiters(moby, ring_hold_spin_speed, ring_radius);
    vidcomic4_ring_boss_set_orbiter_mode(moby, 0, 0.0f);
    if (pvars->unk_228 != 0) {
        vidcomic4_ring_boss_set_ring_state(moby, 1);
    }
}
/* localdecomp:end func_L32_003A0BB8 */

/* localdecomp:start func_L32_003A0C18 */
/*
 * The file is @ps2as; the gp-relative scalars carry `.extern X, 4` hints (Ps2EeAs only uses $gp
 * for a symbol whose size it already knows), `ring_arc_emitter`/`ring_emitter_origin` are declared
 * 8 bytes (retail's adjacent lui/addiu `la`), and *(s32 *)(c + 0x68) is read before the null
 * tests.
 */
__asm__(".extern D_L32_001DE75C, 4");
__asm__(".extern D_L32_001DE734, 4");
__asm__(".extern D_L32_001DE73C_003A0C18, 4");
__asm__(".extern D_L32_001DE738, 4");
__asm__(".extern D_L32_001DE744, 4");
__asm__(".extern D_L32_001DE740_003A0C18, 4");
__asm__(".extern D_L32_001DE74C, 4");
__asm__(".extern D_L32_001DE770, 4");
__asm__(".extern D_L32_001DE754, 4");
__asm__(".extern D_L32_001DE750, 4");
__asm__(".extern D_L32_001DE758, 4");
__asm__(".extern D_L32_001DE774, 4");
__asm__(".extern D_L32_001DE778, 4");
__asm__(".extern D_L32_001DE748, 4");

extern u8 ring_arc_emitter[8];
extern u8 ring_emitter_origin[8];
extern u8 *ring_emitter_texture_list[];
extern f32 ring_particle_scatter_radius; extern s32 D_L32_001DE734; extern s32 D_L32_001DE73C_003A0C18; extern s32 ring_particle_odd_color_to;
extern s32 ring_particle_even_color_from; extern s32 D_L32_001DE740_003A0C18; extern u8 ring_particle_blend; extern s32 ring_particle_texture_index;
extern f32 ring_particle_rise_min; extern f32 ring_particle_rise_max; extern f32 ring_particle_rise_end_scale; extern f32 ring_particle_size_min;
extern f32 ring_particle_size_max; extern f32 D_L32_001DE748;
void vec_jitter_disc_xz(void *, f32);
s32 colour_lerp(f32, s32, s32);
f32 rand_range(f32, f32);
f32 cycle_phase_curve(s32, s32, s32, f32, f32, f32);
f32 lerp(f32, f32, f32);

/* Particle update for one of the ring boss's emitters. On the first frame (params +9 bit 0) it
   places the particle and picks its color; every frame it then raises it from that start point
   by an amount that depends on its age, and shrinks it as it ages. */
void vidcomic4_ring_boss_particle_update(struct Vidcomic4RingBossRecord2 *particle, struct Vidcomic4RingBossParams *params) {
    if (params != 0) {
        struct Moby *owner = params->owner;
        u8 *emitter = ring_arc_emitter;
        s32 owner_pvars = (s32)owner->pvar;
        if (owner != 0 && owner_pvars != 0 && emitter != 0) {
            f32 age_curve, rise;
            if (params->unk_09 & 1) {
                *(vu0_q *)&particle->point = *(vu0_q *)ring_emitter_origin;
                do {
                    vec_jitter_disc_xz(&particle->point, ring_particle_scatter_radius);
                    particle->unk_0C = D_L32_001DE734;
                    {
                        u16 h = params->bits;
                        f32 t = (f32)((h & 0xFF0) >> 4) * 0.00390625f;
                        s32 x, y;
                        if (h & 1) { x = D_L32_001DE73C_003A0C18; y = ring_particle_odd_color_to; }
                        else { x = ring_particle_even_color_from; y = D_L32_001DE740_003A0C18; }
                        particle->color = colour_lerp(t, x, y);
                    }
                    particle->unk_03 = ring_particle_blend;
                } while (0);
                if (rand_range(0.0f, 1.0f) < 0.5f) {
                    particle->unk_02 = ring_emitter_texture_list[0][ring_particle_texture_index];
                }
            }
            age_curve = cycle_phase_curve(1, 0, 0, (f32)particle->unk_0A, (f32)(params->unk_08 << 2), 1.0f);
            *(vu0_q *)&particle->unk_10 = *(vu0_q *)&particle->point;
            rise = lerp(ring_particle_rise_min, ring_particle_rise_max, (f32)(params->bits >> 8) * 0.00390625f);
            rise *= lerp(1.0f, ring_particle_rise_end_scale, age_curve);
            {
                f32 g = ring_particle_size_min;
                f32 g2 = ring_particle_size_max;
                f32 r;
                particle->unk_10.z += rise;
                r = lerp(g, g2, (f32)(u8)params->bits * 0.00390625f);
                particle->point.w = D_L32_001DE748;
                particle->unk_10.w = r * (1.0f - age_curve);
            }
        }
    }
}
/* localdecomp:end func_L32_003A0C18 */
