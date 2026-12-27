#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "names/variants/levels/32_vidcomic_4/enemies/vidcomic4_ring_boss_set_ring_state.h"
#include "pvars/vidcomic_4.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/vidcomic_4_records.h"
#include "structs/sound.h"

/* declared by functions of L32_003A0BB8.c, which this file was cut from */
void vidcomic4_ring_boss_set_ring_state(struct Moby *, s32);

/* localdecomp:start func_L32_003A14C8 */
extern s32 ring_spin_up_frames;
extern s32 vidcomic4_ring_boss_beam_state_frames;
extern s32 ring_wind_up_frames;
extern s32 ring_slow_down_frames;
extern u16 ring_shockwave_step_frames;
extern u8 D_L32_001DE80C;
extern f32 D_L32_001DE7B4;
extern f32 D_L32_001DE7B8;
extern f32 D_L32_001DE7BC;
extern f32 D_L32_001DE808;
extern f32 ring_beam_glow_start_length;
extern f32 ring_beam_glow_start_radius;
extern s32 ring_beam_glow_timer;
extern f32 ring_beam_glow_length;
extern f32 ring_beam_glow_radius;
__asm__(".extern D_L32_001DE6DC, 4");
__asm__(".extern D_L32_001DE6E4, 4");
__asm__(".extern D_L32_001DE6E8, 4");
__asm__(".extern D_L32_001DE6EC, 4");
__asm__(".extern D_L32_001DE7F4, 2");
__asm__(".extern D_L32_001DE80C, 1");
__asm__(".extern D_L32_001DE7B4, 4");
__asm__(".extern D_L32_001DE7B8, 4");
__asm__(".extern D_L32_001DE7BC, 4");
__asm__(".extern D_L32_001DE808, 4");
__asm__(".extern D_L32_001DE7C0, 4");
__asm__(".extern D_L32_001DE7C4, 4");
__asm__(".extern D_L32_001E222C, 4");
extern u8 sound_slots_base[];
extern s32 moby_play_sound(s32, s32, void *);
extern void sound_stop(u32);
extern void vidcomic4_ring_boss_pick_strike_point(void *);
extern void *mine_blast_spawn(void *, f32, f32, f32, s32, u8, s32, s32, f32, s32, s32);
extern void vidcomic4_ring_boss_strike_light_spawn(void *);

/* Switches the ring boss's ring state (pvars +0x21C) and sets that state's timer and sound.
   State 2 picks a strike point and spawns a light there for the beam attack; state 4 stops the
   looping sound and marks the ring as at rest. */
void vidcomic4_ring_boss_set_ring_state(struct Moby *moby, s32 state) {
    struct Vidcomic4RingBossSetRingVars *pvars = moby->pvar;
    s32 i;
    s32 sound_slot;
    struct SoundSlot *slot;

    pvars->state = state;
    pvars->unk_220 = 0;
    switch (state) {
    case 0:
        pvars->unk_220 = ring_spin_up_frames - 1;
        moby_play_sound(1, 0, moby);
        break;
    case 2:
        pvars->unk_220 = vidcomic4_ring_boss_beam_state_frames - 1;
        pvars->unk_1EC = 0;
        pvars->unk_1F0 = 0;
        vidcomic4_ring_boss_pick_strike_point(moby);
        pvars->unk_1FA = ring_shockwave_step_frames;
        pvars->unk_1F9 = 1;
        pvars->unk_1E8 = 0;
        pvars->unk_1F8 = 0;
        for (i = 2; i >= 0; i--) {
            ((s32 *)&pvars->unk_1C0[16])[i] = 0;
        }
        mine_blast_spawn(pvars->unk_1C0, D_L32_001DE7B4, D_L32_001DE7B8, D_L32_001DE7BC, 0xC4,
                          D_L32_001DE80C, 0, 0x5A, D_L32_001DE808, 0x3C, 0);
        vidcomic4_ring_boss_strike_light_spawn(pvars->unk_1C0);
        ring_beam_glow_timer = vidcomic4_ring_boss_beam_state_frames;
        ring_beam_glow_length = ring_beam_glow_start_length;
        ring_beam_glow_radius = ring_beam_glow_start_radius;
        break;
    case 3:
        pvars->unk_220 = ring_wind_up_frames - 1;
        moby_play_sound(2, 0, moby);
        break;
    case 1:
        pvars->unk_220 = ring_slow_down_frames;
        moby_play_sound(0, 0, moby);
        pvars->unk_229 = 0;
        break;
    case 4:
        pvars->unk_229 = 1;
        pvars->unk_228 = 0;
        sound_slot = pvars->sound_slot;
        if (sound_slot != -1) {
            slot = sound_slots_base + sound_slot * 128;
            if (slot->owner == moby && slot->state != 0) {
                sound_stop(sound_slot);
            }
        }
        pvars->sound_slot = -1;
        break;
    }
}
/* localdecomp:end func_L32_003A14C8 */
