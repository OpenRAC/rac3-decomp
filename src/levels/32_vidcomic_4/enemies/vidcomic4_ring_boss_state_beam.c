#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "names/variants/levels/32_vidcomic_4/enemies/vidcomic4_ring_boss_state_beam.h"
#include "structs/moby.h"
#include "structs/vidcomic_4_records.h"
#include "structs/sound.h"

/* declared by functions of L32_003A0228.c, which this file was cut from */
extern f32 cycle_phase_curve(s32, s32, s32, f32, f32, f32);
extern void particle_emitter_update(void *, void *);
extern void vidcomic4_ring_boss_place_orbiters(void *, f32, f32);
extern void vidcomic4_ring_boss_set_orbiter_mode(void *, f32, s32);
extern void vidcomic4_ring_boss_set_ring_state(void *, s32);
extern s32 timer_tick(void *);
extern f32 ring_radius;

/* localdecomp:start func_L32_003A06B8 */
#include "vu0.h"

extern f32 lerp(f32, f32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void sound_stop(s32);
extern void draw_callback_add(void *, void *);
extern void vidcomic4_ring_boss_ground_wave_step(void *);
extern void vidcomic4_ring_boss_beam_update(void *, f32);
extern void vidcomic4_ring_boss_strike_sparks(void *);
extern void vidcomic4_ring_boss_draw(void *);
extern u8 sound_slots_base[];
extern u8 ring_glow_particle_emitter[] __attribute__((section(".sdata")));
__asm__(".extern D_L32_001E2240_003A06B8, 16");
extern s32 vidcomic4_ring_boss_beam_state_frames;
extern s32 vidcomic4_ring_boss_beam_fire_frames;
extern f32 ring_beam_spin_speed;
extern f32 ring_hold_spin_speed;
extern f32 ring_beam_radius;
extern f32 ring_beam_length_speed;
extern f32 ring_ribbon_texture_lengths[] __attribute__((section(".sdata")));
extern f32 ring_ribbon_scroll_speeds[] __attribute__((section(".sdata")));
extern s32 ring_boss_frame_counter;
extern f32 ring_beam_glow_max_radius;
extern f32 ring_beam_glow_growth;
extern f32 ring_beam_glow_radius;
extern f32 ring_beam_glow_timer[] __attribute__((section(".sdata")));
extern vu0_q vidcomic4_coll_hit_point;

__asm__(".extern D_L32_001DE6E4, 4");
__asm__(".extern D_L32_001DE6E0, 4");
__asm__(".extern D_L32_001DE6D0, 4");
__asm__(".extern D_L32_001DE6D4, 4");
__asm__(".extern D_L32_001DE6C4, 4");
__asm__(".extern D_L32_001DE6C8, 4");
__asm__(".extern D_L32_001DE674, 4");
__asm__(".extern D_L32_001DF9C0, 4");
__asm__(".extern D_L32_001DE810, 4");
__asm__(".extern D_L32_001DE7E4, 4");
__asm__(".extern D_L32_001E222C, 4");
__asm__(".extern D_L32_001E2224, 16");
__asm__(".extern D_L32_001DE688, 8");
__asm__(".extern D_L32_001DE698, 8");

typedef struct {
    u8 pad0[0x1C0];
    vu0_q target;
    f32 ribbon_angles[3];
    u8 pad1DC[0x1EC - 0x1DC];
    s32 strike_frame;
    f32 beam_length;
    s32 sound_slot;
    u8 pad1F8[0x220 - 0x1F8];
    s32 timer;
} RingBeamStateVars;

/* Ring state 2, the beam attack: lengthens the beam towards its target, records where it strikes
   and spreads the ground wave from there, loops the beam's sound while it lasts and queues the
   drawing. Goes to ring state 4 when the timer ends after a strike. */
void vidcomic4_ring_boss_state_beam(struct Moby *moby) {
    RingBeamStateVars *pvars;
    f32 one;
    f32 progress;
    f32 spin;
    s32 i;
    struct SoundSlot *slot;
    vu0_v4 beam_end;

    pvars = moby->pvar;
    one = 1.0f;
    progress = cycle_phase_curve(1, 0, 0, (f32)pvars->timer, (f32)vidcomic4_ring_boss_beam_state_frames, one);
    spin = lerp(ring_beam_spin_speed, ring_hold_spin_speed, progress);
    vidcomic4_ring_boss_place_orbiters(moby, spin, lerp(ring_beam_radius, ring_radius, progress));
    vidcomic4_ring_boss_set_orbiter_mode(moby, one, 2);
    for (i = 0; i < 3; i++) {
        pvars->ribbon_angles[i] += ring_ribbon_scroll_speeds[i];
        if (ring_ribbon_texture_lengths[i] < pvars->ribbon_angles[i]) {
            pvars->ribbon_angles[i] -= ring_ribbon_texture_lengths[i];
        }
    }
    particle_emitter_update(ring_glow_particle_emitter, moby);
    particle_emitter_update(ring_glow_particle_emitter, moby);
    pvars->beam_length += ring_beam_length_speed;
    if (35.0f < pvars->beam_length) {
        pvars->beam_length = 35.0f;
    }
    vec_sub_ba(&beam_end, &pvars->target, &moby->position);
    vec_set_length(&beam_end, &beam_end, pvars->beam_length);
    vec_add_ab(&beam_end, &beam_end, &moby->position);
    if (coll_line(&moby->position, &beam_end, 2, moby, 0) != 0) {
        if (pvars->strike_frame == 0) {
            pvars->strike_frame = ring_boss_frame_counter;
            pvars->target = vidcomic4_coll_hit_point;
        }
        if (timer_tick(ring_beam_glow_timer) == 0 && ring_beam_glow_radius < ring_beam_glow_max_radius) {
            ring_beam_glow_timer[2] = ring_beam_glow_radius + ring_beam_glow_growth;
        }
        vidcomic4_ring_boss_ground_wave_step(moby);
        if (timer_tick(&pvars->timer) != 0) {
            vidcomic4_ring_boss_set_ring_state(moby, 4);
        }
    }
    if (vidcomic4_ring_boss_beam_state_frames - vidcomic4_ring_boss_beam_fire_frames < pvars->timer) {
        s32 idx = pvars->sound_slot;
        if (idx == -1 || (slot = sound_slots_base + (idx << 7), slot->owner != moby) || slot->state == 0) {
            pvars->sound_slot = moby_play_sound(3, 4, moby);
        }
        vidcomic4_ring_boss_beam_update(moby, cycle_phase_curve(1, 0, 0, (f32)(pvars->timer - (vidcomic4_ring_boss_beam_state_frames - vidcomic4_ring_boss_beam_fire_frames)),
                                                  (f32)vidcomic4_ring_boss_beam_fire_frames, 1.0f));
        if (pvars->strike_frame != 0) {
            vidcomic4_ring_boss_strike_sparks(moby);
        }
    } else {
        s32 idx = pvars->sound_slot;
        if (idx != -1) {
            slot = sound_slots_base + (idx << 7);
            if (slot->owner == moby && slot->state != 0) {
                sound_stop(idx);
            }
        }
        pvars->sound_slot = -1;
    }
    draw_callback_add(vidcomic4_ring_boss_draw, moby);
}
/* localdecomp:end func_L32_003A06B8 */
