#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"

/* declared by functions of L32_003A0228.c, which this file was cut from */
extern f32 cycle_phase_curve(s32, s32, s32, f32, f32, f32);
extern void particle_l03_emitter_update(void *, void *);
extern void particle_emitter_update(void *, void *);
extern void vidcomic4_ring_boss_place_orbiters(void *, f32, f32);
extern void vidcomic4_ring_boss_set_orbiter_mode(void *, f32, s32);
extern void vidcomic4_ring_boss_set_ring_state(void *, s32);
extern s32 timer_tick(void *);
extern f32 ring_spin_up_speed;
extern f32 ring_radius;
extern u8 ring_glow_particle_emitter[];
extern u8 ring_arc_emitter[] __attribute__((section(".sdata")));

/* localdecomp:start func_L32_003A09F0 */
extern f32 cycle_phase_curve(s32, s32, s32, f32, f32, f32);
extern f32 lerp(f32, f32, f32);
extern void particle_l03_emitter_update(void *, void *);
extern void particle_emitter_update(void *, void *);
extern void vidcomic4_ring_boss_place_orbiters(void *, f32, f32);
extern void vidcomic4_ring_boss_set_orbiter_mode(void *, f32, s32);
extern void vidcomic4_ring_boss_set_ring_state(void *, s32);
extern s32 timer_tick(void *);
extern s32 ring_wind_up_frames;
extern f32 ring_spin_up_speed;
extern f32 ring_beam_spin_speed;
extern f32 ring_radius;
extern f32 ring_beam_radius;
extern f32 D_L32_001DE784;
extern f32 D_L32_001E2284[];
extern u8 ring_arc_emitter[];
extern u8 ring_glow_particle_emitter[];

/* Updates the ring boss's particle emitter for the given moby. */
static __inline__ void emitter_003A09F0(void *moby) {
    particle_emitter_update(ring_glow_particle_emitter, moby);
}

/* Ring state 3: over the state timer, moves the ring's spin and radius towards the beam attack's
   settings, updates the emitters and then starts ring state 2. */
void vidcomic4_ring_boss_state_wind_up(void *moby) {
    void *pvars;
    f32 one;
    f32 progress;
    f32 spin;

    pvars = *(void **)((u8 *)moby + 0x68);
    one = 1.0f;
    progress = cycle_phase_curve(1, 0, 0, (f32)*(s32 *)((u8 *)pvars + 0x220), (f32)ring_wind_up_frames, one);
    spin = lerp(ring_spin_up_speed, ring_beam_spin_speed, progress);
    vidcomic4_ring_boss_place_orbiters(moby, spin, lerp(ring_radius, ring_beam_radius, progress));
    vidcomic4_ring_boss_set_orbiter_mode(moby, one, 2);
    D_L32_001E2284[0] = D_L32_001DE784;
    particle_l03_emitter_update(ring_arc_emitter, moby);
    emitter_003A09F0(moby);
    emitter_003A09F0(moby);
    if (timer_tick((u8 *)pvars + 0x220) != 0) {
        vidcomic4_ring_boss_set_ring_state(moby, 2);
    }
}
/* localdecomp:end func_L32_003A09F0 */
