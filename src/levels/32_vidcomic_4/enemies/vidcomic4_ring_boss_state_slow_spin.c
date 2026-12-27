#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_4.h"
#include "structs/moby.h"


/* localdecomp:start func_L32_003A0AF8 */
extern f32 cycle_phase_curve(s32, s32, s32, f32, f32, f32);
extern void particle_l03_emitter_update(void *, void *);
extern void vidcomic4_ring_boss_place_orbiters(void *, f32, f32);
extern void vidcomic4_ring_boss_set_orbiter_mode(void *, f32, s32);
extern void vidcomic4_ring_boss_set_ring_state(void *, s32);
extern s32 timer_tick(void *);
extern s32 ring_slow_down_frames;
extern f32 ring_hold_spin_speed;
extern f32 ring_radius;
extern f32 D_L32_001DE788;
extern f32 D_L32_001E2284[];
extern u8 ring_arc_emitter[];

/* Ring state 1 of the boss with six orbiting mobys: slows the ring's spin as the state timer
   (pvars +0x220) runs down, keeping the radius, zeroes the orbiters' mode value, updates one
   particle emitter, and returns to ring state 0 when the timer ends. */
void vidcomic4_ring_boss_state_slow_spin(struct Moby *moby) {
    struct Vidcomic4RingBossVars *pvars;
    f32 spin_scale;
    f32 curve;

    pvars = moby->pvar;
    spin_scale = 1.0f;
    curve = cycle_phase_curve(1, 0, 0, (f32)pvars->timer_220, (f32)ring_slow_down_frames, spin_scale);
    spin_scale = spin_scale - curve;
    vidcomic4_ring_boss_place_orbiters(moby, spin_scale * ring_hold_spin_speed, ring_radius);
    vidcomic4_ring_boss_set_orbiter_mode(moby, 0.0f, 1);
    D_L32_001E2284[0] = D_L32_001DE788;
    particle_l03_emitter_update(ring_arc_emitter, moby);
    if (timer_tick(&pvars->timer_220) != 0) {
        vidcomic4_ring_boss_set_ring_state(moby, 0);
    }
}
/* localdecomp:end func_L32_003A0AF8 */
