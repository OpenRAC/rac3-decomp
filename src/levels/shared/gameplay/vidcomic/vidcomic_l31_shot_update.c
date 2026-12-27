#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_31.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/sound.h"
#include "structs/gameplay_types.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L31_003A06D0 */
#include "vu0.h"
extern f32 vidcomic_l31_shot_radius; __asm__(".extern D_L31_001DE740, 4");
extern f32 vidcomic_l31_shot_burst_end_radius; __asm__(".extern D_L31_001DE744, 4");
extern f32 vidcomic_l31_shot_fan_spawn_step; __asm__(".extern D_L31_001DE74C, 4");
extern f32 vidcomic_l31_shot_pitch_offset_neg_x; __asm__(".extern D_L31_001DE754, 4");
extern f32 vidcomic_l31_shot_pitch_offset_pos_x; __asm__(".extern D_L31_001DE758, 4");
extern s32 vidcomic_l31_shot_fan_count; __asm__(".extern D_L31_001DE6E0, 4");
extern s32 vidcomic_l31_shot_burst_frames; __asm__(".extern D_L31_001DE6E4, 4");
extern u8 coll_result[];
extern u8 sound_slots_base[];
extern s32 moby_is_triggered(void *);
extern void moby_set_state(void *, s32, s32);
extern f32 angle_wrap_front(f32);
extern s32 moby_state_entered(void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 coll_sphere_push(void *, f32, s32, void *);
extern s32 timer_tick(void *);
extern void ball_damage_pushed(struct Moby *, u8 *, s32, s32, s32, s32, f32, f32, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern void moby_set_colour(void *, s32, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 lerp(f32, f32, f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern void moby_set_triggered(void *, s32);
extern void vidcomic_shot_particles(struct Moby *);
extern void vidcomic_shot_init(struct Moby *);
extern void vidcomic_shot_remove(void *);
extern void moby_sounds_stop(void *, s32);
extern void vidcomic_shot_light(struct Moby *);
extern s32 vidcomic_l31_shot_spawn(void *m, void *a, void *b, void *c, s32 i4, s32 i5, s32 i6, s32 i7, s32 i8, f32 x, f32 y, f32 z);


/* Update of the vid-comic shot (class 0x18C5): flies under its acceleration, damaging what it
   passes, and bursts when it hits something or its timer runs out. A primary shot then throws
   off a fan of small shots before the moby is removed. */
void vidcomic_l31_shot_update(struct Moby *moby) {
    struct VidcomicShotVars *vars = moby->pvar;
    vu0_v4 next_pos;
    f32 radius = vidcomic_l31_shot_radius;
    f32 end_radius;
    if (vars->is_primary == 0) {
        radius *= vars->scale;
    }
    end_radius = vidcomic_l31_shot_burst_end_radius;
    if (vars->is_primary == 0) {
        end_radius *= vars->scale;
    }
    switch (moby->state) {
    case 0:
        vidcomic_shot_init(moby);
        moby_set_state(moby, 1, -1);
        break;
    case 1: {
        s32 sound_slot;
        u8 *sound;
        if (moby_is_triggered(moby)) {
            moby_set_state(moby, 2, -1);
        }
        vidcomic_shot_particles(moby);
        moby->rotation.x = angle_wrap_front(0.0f);
        moby->rotation.z = -1.5707964f;
        moby_set_colour(moby, 0xFF, 0xFF, 0xFF);
        sound_slot = vars->sound_slot;
        if (sound_slot == -1 || ((struct SoundSlot *)(sound = sound_slots_base + (sound_slot << 7)))->owner != moby || sound[0xD0] == 0) {
            vars->sound_slot = moby_play_sound(1, 4, moby);
        }
        break;
    }
    case 2: {
        s32 sound_slot;
        u8 *sound;
        if (moby_state_entered(moby) && moby->cur_seq != 1) {
            moby_anim_blend(moby, 1, 0, 4);
        }
        moby->state_time += 1;
        vars->vel.x += vars->unk_20;
        vars->vel.z += vars->unk_24;
        vec_add_ba(&next_pos, &moby->position, &vars->vel);
        if (coll_sphere_push(&next_pos, radius, 0x12, moby) != 0 || timer_tick(&vars->lifetime) != 0) {
            struct CollResult *g = coll_result;
            if (g->moby != 0) {
                vars->hit_moby = (s32)g->moby;
            }
            moby->position = g->pos;
            moby_set_state(moby, 3, -1);
        } else {
            moby->position = next_pos;
        }
        if (vars->is_primary != 0) {
            ball_damage_pushed(moby, &moby->position, 1, 0, 1, 0, radius, vars->damage, 1.0f);
        }
        vidcomic_shot_particles(moby);
        if (vars->vel.z == 0.0f) {
            break;
        }
        if (vars->vel.x == 0.0f) {
            moby->rotation.x = 0.0f;
        } else {
            moby->rotation.x = fast_atan2(vars->vel.x, vars->vel.z);
            moby->rotation.x = angle_add(moby->rotation.x,
                                               vars->vel.x < 0.0f ? vidcomic_l31_shot_pitch_offset_neg_x : vidcomic_l31_shot_pitch_offset_pos_x);
        }
        moby->rotation.z = -1.5707964f;
        moby_set_colour(moby, 0xFF, 0xFF, 0xFF);
        sound_slot = vars->sound_slot;
        if (sound_slot == -1 || ((struct SoundSlot *)(sound = sound_slots_base + (sound_slot << 7)))->owner != moby || sound[0xD0] == 0) {
            vars->sound_slot = moby_play_sound(1, 4, moby);
        }
        break;
    }
    case 3: {
        vu0_v4 spread_velocity, spread_accel, up_axis;
        struct VidcomicL31ShotCarrierMotion *carrier_motion = 0;
        struct Moby *hit_moby = (struct Moby *)vars->hit_moby;
        s32 i;
        f32 blend;
        if (hit_moby != 0 && (hit_moby->mode_flags & 0x20)) {
            carrier_motion = ((VidcomicL31ShotUpdateVars *)hit_moby->pvar)->carrier_motion;
        }
        if (moby_state_entered(moby)) {
            if (vars->is_primary != 0) {
                moby_play_sound(0, 0, moby);
            }
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            vars->lifetime = vidcomic_l31_shot_burst_frames;
            if (vars->is_primary != 0) {
                for (i = 0; i < vidcomic_l31_shot_fan_count; i++) {
                    vu0_v4 *velocity = &spread_velocity;
                    vu0_v4 *axis = &up_axis;
                    *(vu0_q *)&up_axis = 0;
                    up_axis.y = 1.0f;
                    up_axis.w = 1.0f;
                    vec_set_length(velocity, &vars->vel, vars->fragment_speed);
                    blend = lerp(2.0420351f, 4.2411504f, (f32)i / (f32)vidcomic_l31_shot_fan_count);
                    vec_rotate_axis(velocity, velocity, axis, blend);
                    if (carrier_motion != 0) {
                        vec_add_ab(velocity, velocity, &carrier_motion->unk_00[16]);
                    }
                    vec_scale(&next_pos, velocity, vidcomic_l31_shot_fan_spawn_step);
                    vec_add_ba(&next_pos, &moby->position, &next_pos);
                    qzero(&spread_accel);
                    spread_accel.x = vars->unk_20;
                    spread_accel.z = vars->unk_24;
                    moby_set_triggered((void *)vidcomic_l31_shot_spawn(vars->source, velocity, &next_pos, &spread_accel,
                                                        vars->color_a0, vars->color_a1,
                                                        vars->color_b0, vars->color_b1, 0,
                                                        1.0f, vars->fragment_speed, vars->scale), 1);
                }
            }
        }
        if (carrier_motion != 0) {
            vec_add_ab(&moby->position, &moby->position, &carrier_motion->unk_00[16]);
            if (carrier_motion->unk_18 < 0.0f) {
                moby->position.z -= carrier_motion->unk_18;
            }
        }
        blend = (f32)(vidcomic_l31_shot_burst_frames - vars->lifetime) / (f32)vidcomic_l31_shot_burst_frames;
        vidcomic_shot_particles(moby);
        if (vars->is_primary != 0) {
            blend = lerp(radius, end_radius, 1.0f - blend);
            ball_damage_pushed(moby, &moby->position, 1, 0, 1, 0, blend, 20.0f, 1.0f);
        }
        if (timer_tick(&vars->lifetime)) {
            moby_set_state(moby, 4, -1);
        }
        break;
    }
    case 4:
        vidcomic_shot_remove(moby);
        return;
    }
    if (vars->is_primary > 0) {
        vidcomic_shot_light(moby);
    }
}
/* localdecomp:end func_L31_003A06D0 */
