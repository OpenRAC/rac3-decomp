#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_31.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"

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
extern void ball_damage_pushed(u8 *, u8 *, s32, s32, s32, s32, f32, f32, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern void moby_set_colour(void *, s32, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 lerp(f32, f32, f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern void moby_set_triggered(void *, s32);
extern void vidcomic_shot_particles(u8 *);
extern void vidcomic_shot_init(u8 *);
extern void vidcomic_shot_remove(void *);
extern void moby_sounds_stop(void *, s32);
extern void vidcomic_shot_light(u8 *);
extern s32 vidcomic_l31_shot_spawn(void *m, void *a, void *b, void *c, s32 i4, s32 i5, s32 i6, s32 i7, s32 i8, f32 x, f32 y, f32 z);

/* Update of the vid-comic shot (class 0x18C5): flies under its acceleration, damaging what it
   passes, and bursts when it hits something or its timer runs out. A primary shot then throws
   off a fan of small shots before the moby is removed. */
void vidcomic_l31_shot_update(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    vu0_v4 next_pos;
    f32 radius = vidcomic_l31_shot_radius;
    f32 end_radius;
    if (*(s32 *)(vars + 0x3C) == 0) {
        radius *= *(f32 *)(vars + 0x60);
    }
    end_radius = vidcomic_l31_shot_burst_end_radius;
    if (*(s32 *)(vars + 0x3C) == 0) {
        end_radius *= *(f32 *)(vars + 0x60);
    }
    switch (moby[0x20]) {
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
        *(f32 *)(moby + 0xF0) = angle_wrap_front(0.0f);
        *(f32 *)(moby + 0xF8) = -1.5707964f;
        moby_set_colour(moby, 0xFF, 0xFF, 0xFF);
        sound_slot = *(s32 *)(vars + 0x34);
        if (sound_slot == -1 || *(u8 **)((sound = sound_slots_base + (sound_slot << 7)) + 0xDC) != moby || sound[0xD0] == 0) {
            *(s32 *)(vars + 0x34) = moby_play_sound(1, 4, moby);
        }
        break;
    }
    case 2: {
        s32 sound_slot;
        u8 *sound;
        if (moby_state_entered(moby) && moby[0x43] != 1) {
            moby_anim_blend(moby, 1, 0, 4);
        }
        *(u16 *)(moby + 0x96) += 1;
        *(f32 *)(vars + 0x10) += *(f32 *)(vars + 0x20);
        *(f32 *)(vars + 0x18) += *(f32 *)(vars + 0x24);
        vec_add_ba(&next_pos, moby + 0x10, vars + 0x10);
        if (coll_sphere_push(&next_pos, radius, 0x12, moby) != 0 || timer_tick(vars + 0x28) != 0) {
            u8 *g = coll_result;
            if (*(s32 *)(g + 0x18) != 0) {
                *(s32 *)(vars + 0x40) = *(s32 *)(g + 0x18);
            }
            *(vu0_q *)(moby + 0x10) = *(vu0_q *)(g + 0x20);
            moby_set_state(moby, 3, -1);
        } else {
            *(vu0_q *)(moby + 0x10) = *(vu0_q *)&next_pos;
        }
        if (*(s32 *)(vars + 0x3C) != 0) {
            ball_damage_pushed(moby, moby + 0x10, 1, 0, 1, 0, radius, *(f32 *)(vars + 0x2C), 1.0f);
        }
        vidcomic_shot_particles(moby);
        if (*(f32 *)(vars + 0x18) == 0.0f) {
            break;
        }
        if (*(f32 *)(vars + 0x10) == 0.0f) {
            *(f32 *)(moby + 0xF0) = 0.0f;
        } else {
            *(f32 *)(moby + 0xF0) = fast_atan2(*(f32 *)(vars + 0x10), *(f32 *)(vars + 0x18));
            *(f32 *)(moby + 0xF0) = angle_add(*(f32 *)(moby + 0xF0),
                                               *(f32 *)(vars + 0x10) < 0.0f ? vidcomic_l31_shot_pitch_offset_neg_x : vidcomic_l31_shot_pitch_offset_pos_x);
        }
        *(f32 *)(moby + 0xF8) = -1.5707964f;
        moby_set_colour(moby, 0xFF, 0xFF, 0xFF);
        sound_slot = *(s32 *)(vars + 0x34);
        if (sound_slot == -1 || *(u8 **)((sound = sound_slots_base + (sound_slot << 7)) + 0xDC) != moby || sound[0xD0] == 0) {
            *(s32 *)(vars + 0x34) = moby_play_sound(1, 4, moby);
        }
        break;
    }
    case 3: {
        vu0_v4 spread_velocity, spread_accel, up_axis;
        u8 *carrier_motion = 0;
        u8 *hit_moby = *(u8 **)(vars + 0x40);
        s32 i;
        f32 blend;
        if (hit_moby != 0 && (*(u16 *)(hit_moby + 0x34) & 0x20)) {
            carrier_motion = *(u8 **)(*(u8 **)(hit_moby + 0x68) + 8);
        }
        if (moby_state_entered(moby)) {
            if (*(s32 *)(vars + 0x3C) != 0) {
                moby_play_sound(0, 0, moby);
            }
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            *(s32 *)(vars + 0x28) = vidcomic_l31_shot_burst_frames;
            if (*(s32 *)(vars + 0x3C) != 0) {
                for (i = 0; i < vidcomic_l31_shot_fan_count; i++) {
                    vu0_v4 *velocity = &spread_velocity;
                    vu0_v4 *axis = &up_axis;
                    *(vu0_q *)&up_axis = 0;
                    up_axis.y = 1.0f;
                    up_axis.w = 1.0f;
                    vec_set_length(velocity, vars + 0x10, *(f32 *)(vars + 0x38));
                    blend = lerp(2.0420351f, 4.2411504f, (f32)i / (f32)vidcomic_l31_shot_fan_count);
                    vec_rotate_axis(velocity, velocity, axis, blend);
                    if (carrier_motion != 0) {
                        vec_add_ab(velocity, velocity, carrier_motion + 0x10);
                    }
                    vec_scale(&next_pos, velocity, vidcomic_l31_shot_fan_spawn_step);
                    vec_add_ba(&next_pos, moby + 0x10, &next_pos);
                    qzero(&spread_accel);
                    spread_accel.x = *(f32 *)(vars + 0x20);
                    spread_accel.z = *(f32 *)(vars + 0x24);
                    moby_set_triggered((void *)vidcomic_l31_shot_spawn(*(void **)(vars + 0x30), velocity, &next_pos, &spread_accel,
                                                        *(s32 *)(vars + 0x44), *(s32 *)(vars + 0x48),
                                                        *(s32 *)(vars + 0x4C), *(s32 *)(vars + 0x50), 0,
                                                        1.0f, *(f32 *)(vars + 0x38), *(f32 *)(vars + 0x60)), 1);
                }
            }
        }
        if (carrier_motion != 0) {
            vec_add_ab(moby + 0x10, moby + 0x10, carrier_motion + 0x10);
            if (*(f32 *)(carrier_motion + 0x18) < 0.0f) {
                *(f32 *)(moby + 0x18) -= *(f32 *)(carrier_motion + 0x18);
            }
        }
        blend = (f32)(vidcomic_l31_shot_burst_frames - *(s32 *)(vars + 0x28)) / (f32)vidcomic_l31_shot_burst_frames;
        vidcomic_shot_particles(moby);
        if (*(s32 *)(vars + 0x3C) != 0) {
            blend = lerp(radius, end_radius, 1.0f - blend);
            ball_damage_pushed(moby, moby + 0x10, 1, 0, 1, 0, blend, 20.0f, 1.0f);
        }
        if (timer_tick(vars + 0x28)) {
            moby_set_state(moby, 4, -1);
        }
        break;
    }
    case 4:
        vidcomic_shot_remove(moby);
        return;
    }
    if (*(s32 *)(vars + 0x3C) > 0) {
        vidcomic_shot_light(moby);
    }
}
/* localdecomp:end func_L31_003A06D0 */
