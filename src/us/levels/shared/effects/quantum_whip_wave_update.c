#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/aquatos_records.h"
#include "structs/sound.h"
#include "structs/weapon.h"
#include "structs/particle.h"


/* localdecomp:start func_L01_003D6740 */
extern f32 quantum_wave_particle_rise_speed_us, quantum_wave_particle_jitter_us;
__asm__(".extern D_L01_001DF4EC, 4");
__asm__(".extern D_L01_001DF4F0, 4");
extern u8 *particle_type_textures_us[];
extern u8 item_weapon_rows_us[];
extern u8 sound_slots_base_us[];

extern struct WeaponRow weapon_table_l01_us[];



/* Moves the cutting wave along its curved velocity, sheds particles at its joints in its last 25
   frames, damages what its front crosses, keeps its looping sound alive and removes it when its
   time runs out. */
void quantum_whip_wave_update_us(struct Moby *obj) {
    extern void projectile_curve_update(s32, void *, void *);
    extern s32 hero_ground_carry_check(void);
    extern void vec_copy_unless_flag(void *, void *);
    extern void moby_point_position_us(struct Moby *, s32, f32 *);
    extern f32 rand_range_us(f32, f32);
    extern s32 rand_int_us(s32, s32);
    extern f32 rand_range_signed_us(f32, f32);
    extern void vec3_lerp_us(void *, void *, void *, f32);
    extern void vec_scale_us(void *, void *, f32);
    extern void vec_jitter_us(void *, f32);
    extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void damage_info_fill(void *, struct Moby *, s32, f32, void *);
    extern s32 coll_line_us(void *, void *, s32, struct Moby *, void *);
    extern s32 moby_play_sound_us(s32, s32, struct Moby *);
    extern void sound_stop_us(s32);
    extern s32 timer_tick_us(void *);
    extern void projectile_curve_release(s32);
    extern void moby_remove_us(struct Moby *);
    extern void draw_callback_add(void *, s32);
    extern void cutting_wave_draw();
    f32 previous[4] __attribute__((aligned(16)));
    f32 start[4] __attribute__((aligned(16)));
    f32 end[4] __attribute__((aligned(16)));
    f32 point[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    u8 hit[0x30];
    struct QuantumWhipWaveVars *state = obj->pvar;
    struct Particle *particle;
    s32 joint, count, next;
    struct SoundSlot *record;

    *(vu0_q *)previous = *(vu0_q *)&obj->position;
    projectile_curve_update(state->attachment, state, 0);
    vec_add_ab(&obj->position, state, &obj->position);
    if (hero_ground_carry_check()) {
        vec_copy_unless_flag(&obj->position, &obj->position);
    }

    if (state->time < 30) {
        for (joint = 0; joint < 6; joint++) {
            moby_point_position_us(obj, joint, start);
            next = joint + 1;
            moby_point_position_us(obj, next, end);
            count = 0;
            do {
                vec3_lerp_us(point, start, end, rand_range_us(0.0f, 1.0f));
                vec_scale_us(velocity, state, -0.0333333351f);
                vec_jitter_us(velocity, quantum_wave_particle_jitter_us * 0.0166666675f);
                velocity[2] += quantum_wave_particle_rise_speed_us * 0.0166666675f;

                particle = particle_spawn_sprite_us(point, velocity, (rand_int_us(3, 6)), 0,
                                            (s32)rand_range_signed_us(2.0f, 3.0f), 127, 127,
                                            rand_range_us(0.8f, 0.4f) * 210000.0f, 21000.0f, 0.0f, 6);
                if (particle) {
                    particle->blend = 0x44;
                    particle->texture = particle_type_textures_us[0x35][0];
                }
                particle = particle_spawn_sprite_us(point, velocity, (rand_int_us(3, 6)), 0x7C0030,
                                            (s32)rand_range_signed_us(2.0f, 3.0f), 48, 48,
                                            rand_range_us(0.8f, 0.4f) * 210000.0f * 1.35f, 21000.0f, 0.0f, 0);
                if (particle) {
                    particle->blend = 0x44;
                    particle->texture = particle_type_textures_us[0x35][0];
                }
                count--;
            } while (count >= 0);
        }
    }

    *(vu0_q *)start = *(vu0_q *)&state->velocity;
    vec_scale_us(start, start, 1.75f);
    start[3] = 5627.9248046875f;
    damage_info_fill(hit, obj, 0x210000, (item_weapon_rows_us[0x7F] + weapon_table_l01_us)->damage, start);
    hit[0x19] = 1;
    ((struct FireballDamage *)hit)->oclass = obj->oclass;
    hit[0x18] = 0;
    moby_point_position_us(obj, 0, end);
    moby_point_position_us(obj, 6, point);
    coll_line_us(end, point, 0, obj, hit);

    if (state->sound == -1 ||
        (record = (struct SoundSlot *)(sound_slots_base_us + (state->sound << 7)),
         record->owner != obj || !record->state)) {
        state->sound = moby_play_sound_us(0, 4, obj);
    }
    if (timer_tick_us(&state->time)) {
        if (state->sound != -1) {
            record = (struct SoundSlot *)(sound_slots_base_us + (state->sound << 7));
            if (record->owner == obj && record->state) {
                sound_stop_us(state->sound);
            }
        }
        state->sound = -1;
        projectile_curve_release(state->attachment);
        moby_remove_us(obj);
    } else if (obj && obj->state != 254 && obj->state != 253) {
        if (!(obj->mode_flags & 2)) {
            draw_callback_add(cutting_wave_draw, (s32)obj);
        }
    }
}
/* localdecomp:end func_L01_003D6740 */
