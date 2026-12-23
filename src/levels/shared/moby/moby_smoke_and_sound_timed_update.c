#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L03_003CFCA0 */
extern s32 damage_queue_get(u8 *, s32, s32);
extern void moby_break_with_effects(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32);
/* If `damage_queue_get` returns a record for the moby (probably a hit on it), breaks it apart
   with `moby_break_with_effects`, leaving class 7825. */
void breakable_wreck_1e91_update(u8 *moby) {
    if (damage_queue_get(moby, -1, 0)) {
        moby_break_with_effects(moby, 7, 0, 7825, 1, 1, 1, 0, 0x80C08020, 0.0f, 0.2f);
    }
}
/* localdecomp:end func_L03_003CFCA0 */

/* localdecomp:start func_L03_003CFD10 */
extern s32 damage_queue_get(u8 *, s32, s32);
extern void moby_break_with_effects(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32);
/* If `damage_queue_get` returns a record for the moby (probably a hit on it), breaks it apart
   with `moby_break_with_effects`, leaving class 7832. */
void breakable_wreck_1e98_update(u8 *moby) {
    if (damage_queue_get(moby, -1, 0)) {
        moby_break_with_effects(moby, 7, 0, 7832, 0, 1, 1, 0, 0xC050C020, 0.0f, 1.5f);
    }
}
/* localdecomp:end func_L03_003CFD10 */

/* localdecomp:start func_L03_003CFD80 */
extern void sound_stop(s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 rand_below(s32);
extern void vec_set_length(void *, void *, f32);
extern void vec_jitter(void *, f32);
extern void particle_spawn_smoke_puff(void *, void *, u32, u32, s32, s32, s32, s32);
extern u8 sound_slots_base[];

/* While in state 0, keeps a sound playing and emits a smoke puff from just above the moby,
   drifting against its facing, every frame; after 250 frames it stops the sound and switches to
   state 1. */
void moby_smoke_and_sound_timed_update(u8 *moby) {
    vu0_v4 velocity;
    vu0_v4 pos;
    vu0_v4 back_offset;
    s32 *sound_slot = *(s32 **)(moby + 0x68);
    s32 life_jitter;
    u8 *slot;
    if (moby[0x20] != 0) {
        return;
    }
    (*(u16 *)(moby + 0x96))++;
    if (*(u16 *)(moby + 0x96) >= 0xFB) {
        if (*sound_slot != -1) {
            slot = sound_slots_base + (*sound_slot << 7);
            if (*(u8 **)(slot + 0xDC) == moby && slot[0xD0] != 0) {
                sound_stop(*sound_slot);
            }
        }
        *sound_slot = -1;
        moby_set_state(moby, 1, -1);
        return;
    }
    if (*sound_slot == -1 || (slot = sound_slots_base + (*sound_slot << 7), *(u8 **)(slot + 0xDC) != moby) || slot[0xD0] == 0) {
        *sound_slot = moby_play_sound(0, 4, moby);
    }
    life_jitter = rand_below(30);
    *(vu0_q *)&pos = *(vu0_q *)(moby + 0x10);
    vec_set_length(&back_offset, moby + 0xC0, -0.3f);
    vec_add_ab(&pos, &pos, &back_offset);
    pos.z += 0.9f;
    qzero(&velocity);
    vec_set_length(&velocity, moby + 0xC0, -0.030000001f);
    vec_jitter(&velocity, 0.014f);
    velocity.z += 0.040000003f;
    particle_spawn_smoke_puff(&pos, &velocity, 0x80808080, 0x202020, 0x2A, life_jitter + 0x1E, life_jitter + 0x5A, 1);
}
/* localdecomp:end func_L03_003CFD80 */

/* localdecomp:start func_L03_003CFF40 */
extern s32 damage_queue_get(u8 *, s32, s32);
extern void moby_break_with_effects(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32);
/* If `damage_queue_get` returns a record for the moby (probably a hit on it), breaks it apart
   with `moby_break_with_effects`, leaving class 7834. */
void breakable_wreck_1e9a_update(u8 *moby) {
    if (damage_queue_get(moby, -1, 0)) {
        moby_break_with_effects(moby, 7, 0, 7834, 1, 1, 1, 0, 0xC050C020, 0.0f, 1.0f);
    }
}
/* localdecomp:end func_L03_003CFF40 */
