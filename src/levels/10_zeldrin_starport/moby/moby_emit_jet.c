#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_10.h"
#include "names/levels/shared.h"
#include "pvars/zeldrin_starport.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/zeldrin_starport_records.h"
#include "structs/sound.h"
#include "structs/globals_gameplay.h"
#include "structs/particle.h"

/* localdecomp:start func_L10_00359EA0 */
__asm__(".extern D_L10_001DD760, 4");
__asm__(".extern D_L10_001DD768, 4");
__asm__(".extern D_L10_001DD76C, 4");
__asm__(".extern D_L10_001DD770, 4");
__asm__(".extern D_L10_001DD774, 4");
__asm__(".extern D_L10_001DD778, 4");
__asm__(".extern D_L10_001DD77C, 4");
__asm__(".extern D_L10_001DD780, 4");
__asm__(".extern D_L10_001DD784, 4");
__asm__(".extern D_L10_001DD788, 4");
__asm__(".extern D_L10_001DD78C, 4");
extern s32 vent_jet_sprite_count_zeldrin;
extern s32 vent_jet_sprite_life_zeldrin;
extern s32 vent_jet_glare_life_zeldrin;
extern s32 vent_jet_rare_start_colour_zeldrin;
extern s32 vent_jet_end_colour_zeldrin;
extern s32 vent_jet_main_start_colour_zeldrin;
extern f32 vent_jet_sprite_start_size_zeldrin;
extern f32 vent_jet_sprite_end_size_zeldrin;
extern f32 vent_jet_direction_jitter_zeldrin;
extern f32 vent_jet_sprite_speed_zeldrin;
extern f32 vent_jet_sprite_gravity_zeldrin;
extern struct ParticleTextureLists particle_texture_lists_zeldrin;
extern void rand_direction(void *, f32, f32);
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32);
extern void particle_spawn_glare(void *, void *, s32, f32);

/* Emits one frame of a jet from pos along direction, sized and sped by scale: several spinning
   sprites with randomized velocity and, one time in six, a glare streak. The sprites fade out
   over the last 50 frames of the moby's timer (pvars+0). */
void moby_emit_jet(struct Moby *moby, void *pos, void *direction, f32 scale) {
    vu0_v4 origin;
    vu0_v4 velocity;
    s32 frames_left;
    u8 alpha;
    s32 i;
    s32 color;
    s32 life;
    s32 spin;
    f32 start_size;
    f32 end_size;
    struct Particle *particle;

    {
        struct BreakableVentVars *tp = moby->pvar;
        origin = *(vu0_v4 *)pos;
        frames_left = tp->frames_left;
    }
    if (frames_left < 50) {
        alpha = (s32)((f32)frames_left * 127.0f / 50.0f);
    } else {
        alpha = 0x7F;
    }
    for (i = 0; i < vent_jet_sprite_count_zeldrin; i++) {
        rand_direction(&velocity, vent_jet_direction_jitter_zeldrin * scale * 0.5f, vent_jet_direction_jitter_zeldrin * scale);
        vec_add_ab(&velocity, &velocity, direction);
        vec_set_length(&velocity, &velocity, rand_range(vent_jet_sprite_speed_zeldrin * 0.5f * scale, vent_jet_sprite_speed_zeldrin * scale) * 0.020000001f);
        if (rand_below(4) != 0) {
            color = vent_jet_main_start_colour_zeldrin;
        } else {
            color = vent_jet_rare_start_colour_zeldrin;
        }
        life = (vent_jet_sprite_life_zeldrin * 5 + 2) / 6;
        color |= alpha << 24;
        spin = rand_int(-2, 2);
        start_size = vent_jet_sprite_start_size_zeldrin * scale * 210000.0f;
        end_size = vent_jet_sprite_end_size_zeldrin * scale * 210000.0f;
        particle = particle_spawn_spinning_sprite(&origin, &velocity, life, spin, color, vent_jet_end_colour_zeldrin, 0, start_size, end_size,
                              rand_range(vent_jet_sprite_gravity_zeldrin * 0.3f, vent_jet_sprite_gravity_zeldrin));
        if (particle != 0) {
            particle->texture = *particle_texture_lists_zeldrin.unk_10;
            particle->blend = rand_below(2) ? 0x48 : 0x44;
        }
    }
    if (rand_below(6) == 0) {
        particle_spawn_glare(&origin, &velocity, (rand_int(vent_jet_glare_life_zeldrin - 5, vent_jet_glare_life_zeldrin) * 5 + 2) / 6, rand_range(40.0f, 80.0f) * 0.00040000002f);
    }
}
/* localdecomp:end func_L10_00359EA0 */

/* localdecomp:start func_L10_0035A158 */
__asm__(".extern D_L10_001DD764, 4");
extern s32 vent_jet_duration_zeldrin;
extern u8 sound_slots_base[];
extern u8 zero_vector_zeldrin[8];
extern void moby_emit_jet(struct Moby *, void *, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void sound_stop(s32);
extern void crate_debris_spawn(void *, s32, void *, f32, s32, s32, s32, f32, f32, s32, f32, f32, f32, f32, f32, s32, s32, s32);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove(void *);
extern void vec_scale(void *, void *, f32);
extern s32 timer_tick(void *);

/* Update for a breakable object that vents when damaged: it throws debris, drops bolts, is
   probably hidden, and then emits jets from two points above and below it with a looping sound
   until its timer runs out, when it deletes itself. */
void breakable_vent_update(struct Moby *moby) {
    struct BreakableVentVars *pvars = moby->pvar;
    vu0_v4 down_direction;
    vu0_v4 up_direction;
    vu0_v4 upper_point;
    vu0_v4 lower_point;
    vu0_v4 offset;
    vu0_q zero;
    f32 scale_ratio;
    s32 sound_slot_index;
    struct SoundSlot *slot;

    /* States: 0 set up, 1 waiting for damage, 2 venting, 3 finished. */
    switch (moby->state) {
    case 0: {
        s32 t = (vent_jet_duration_zeldrin * 5 + 2) / 6;
        pvars->playing_slot = -1;
        pvars->frames_left = t;
        moby_set_state(moby, 1, -1);
        break;
    }
    case 1:
        if (damage_queue_get(moby, -1, 0) != 0) {
            moby_play_sound(0, 0, moby);
            crate_debris_spawn(moby, 0x7FF, zero_vector_zeldrin, 2.0f, 0xFF, 0xB4, 0, 3.5f, 2.0f, 0, 4.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0x23, 0, 3);
            moby->in_view = 0;
            moby->collision = 0;
            moby->mode_flags |= 1;
            bolts_drop_level(moby, 1, 0.0f);
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        {
            s32 playing_slot = pvars->playing_slot;
            if (playing_slot == -1 || (slot = (struct SoundSlot *)(sound_slots_base + (playing_slot << 7)))->owner != moby || slot->state == 0) {
                pvars->playing_slot = moby_play_sound(1, 4, moby);
            }
        }
        zero = 0;
        *(vu0_q *)&down_direction = zero;
        *(vu0_q *)&up_direction = zero;
        *(vu0_q *)&upper_point = zero;
        *(vu0_q *)&lower_point = zero;
        down_direction.z = -1.0f;
        up_direction.z = 1.0f;
        upper_point.z = 3.0f;
        lower_point.z = -4.15f;
        scale_ratio = moby->scale / moby->pclass->scale;
        vec_scale(&offset, &upper_point, scale_ratio);
        vec_add_ab(&upper_point, &offset, &moby->position);
        vec_scale(&offset, &lower_point, scale_ratio);
        vec_add_ab(&lower_point, &offset, &moby->position);
        moby_emit_jet(moby, &upper_point, &down_direction, scale_ratio);
        moby_emit_jet(moby, &lower_point, &up_direction, scale_ratio);
        if (timer_tick(pvars) != 0) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        sound_slot_index = pvars->playing_slot;
        if (sound_slot_index != -1) {
            slot = (struct SoundSlot *)(sound_slots_base + (sound_slot_index << 7));
            if (slot->owner == moby && slot->state != 0) {
                sound_stop(sound_slot_index);
            }
        }
        pvars->playing_slot = -1;
        moby_remove(moby);
        return;
    }
    moby->hit = 0xFF;
}
/* localdecomp:end func_L10_0035A158 */
