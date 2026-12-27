#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_4.h"
#include "structs/moby.h"

/* localdecomp:start func_L32_003A05F0 */
/* follows `vidcomic4_ring_boss_state_slow_spin` (same file family) */
extern f32 cycle_phase_curve(s32, s32, s32, f32, f32, f32);
extern void particle_l03_emitter_update(void *, void *);
extern void particle_emitter_update(void *, void *);
extern void vidcomic4_ring_boss_place_orbiters(void *, f32, f32);
extern void vidcomic4_ring_boss_set_orbiter_mode(void *, f32, s32);
extern void vidcomic4_ring_boss_set_ring_state(void *, s32);
extern s32 timer_tick(void *);
extern s32 ring_spin_up_frames;
extern f32 ring_spin_up_speed;
extern f32 ring_radius;
extern f32 D_L32_001DE780;
extern u8 ring_glow_particle_emitter[];
extern u8 ring_arc_emitter[] __attribute__((section(".sdata")));

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
} RingArcEmitterData;


/* Ring state 0: spins the ring up as the state timer runs, keeps the orbiters in their spinning
   mode, updates two particle emitters and then goes to ring state 3. */
void vidcomic4_ring_boss_state_spin_up(struct Moby *moby) {
    struct Vidcomic4RingBossVars *pvars;
    f32 spin_scale;

    pvars = moby->pvar;
    spin_scale = cycle_phase_curve(1, 0, 0, (f32)pvars->timer_220, (f32)ring_spin_up_frames, 1.0f);
    vidcomic4_ring_boss_place_orbiters(moby, spin_scale * ring_spin_up_speed, ring_radius);
    vidcomic4_ring_boss_set_orbiter_mode(moby, spin_scale, 2);
    *(f32 *)&((RingArcEmitterData *)ring_arc_emitter)->unk_04 = D_L32_001DE780;
    particle_emitter_update(ring_glow_particle_emitter, moby);
    particle_l03_emitter_update(ring_arc_emitter, moby);
    if (timer_tick(&pvars->timer_220) != 0) {
        vidcomic4_ring_boss_set_ring_state(moby, 3);
    }
}
/* localdecomp:end func_L32_003A05F0 */
