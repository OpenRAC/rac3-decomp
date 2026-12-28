#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/shared_gameplay_records.h"
#include "structs/gameplay_types.h"
#include "structs/particle.h"


/* localdecomp:start func_L02_00317890 */
#include "vu0.h"


extern void *hero_moby[];
extern u8 hero_volume_table_florana_us[];
extern u8 progress_flags_us[];
extern s32 level_current_us;
extern struct Hero hero_us;
extern struct Pad *hero_pad_us;
extern s32 message_slot0_owner_florana_us[];
extern s32 D_L02_001D6694_00317890;
extern s32 D_L02_001D673C_00317890;
extern u8 *moby_array_base_l02_us;
extern vu0_v4 teleporter_gravity_point_florana_us __attribute__((section(".sdata")));
extern vu0_v4 hero_gravity_center;
extern f32 teleport_arrival_fade_florana_us;
extern u8 particle_type_textures_florana_us[];
extern u8 look_ready_us[];
extern u8 teleporter_pad_spark_colors_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC6F0, 8");
extern s32 teleporter_arrival_particle_count_us __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC6F8, 4");
extern s32 teleporter_arrival_particle_life_min_us __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC6FC, 4");
extern s32 teleporter_arrival_particle_life_max_us __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC700, 4");
extern f32 teleporter_arrival_particle_speed_us __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC704, 4");
extern f32 teleporter_arrival_particle_speed_spread_us __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC708, 4");
extern f32 teleporter_arrival_particle_size_us __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC70C, 4");
extern f32 teleporter_arrival_particle_size_spread_us __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC710, 4");
extern f32 D_L02_001DC714 __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC714, 4");
extern f32 D_L02_001DC718 __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC718, 4");
extern f32 D_L02_001DC71C __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC71C, 4");
extern f32 D_L02_001DC720 __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC720, 4");
extern f32 teleporter_arrival_glow_size_scale_us __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC724, 4");

extern void moby_volume_table_build(void *, void *);
extern void moby_sounds_stop(void *, s32);
extern f32 vec_distance_xy_us(void *, void *);
extern void teleporter_show_prompt(TeleporterShowPromptView *);
extern void moby_play_sound_us(s32, s32, void *);
extern void moby_set_state(void *, s32, s32);
extern f32 rand_angle_us(void);
extern void hero_move_to_with_vector(void *, void *, s32);
extern void hero_move_to(void *, s32, f32);
extern void ball_damage_pushed(u8 *, u8 *, s32, s32, s32, s32, f32, f32, f32);
extern void teleporter_pad_departure_effect_us(void *);
#ifdef VERSION_ASIA
extern void hero_fade_step_us(f32 *, f32);
extern f32 teleporter_hero_fade_step;
__asm__(".extern teleporter_hero_fade_step, 4");
#else
extern void hero_fade_step_us(s32);
#endif
extern void teleporter_pad_hero_sparks_us(void *, void *);
extern s32 hero_move_to_status(void);
extern void hero_change_state_florana_us(s32, s32);
extern void gravity_direction_us(void *, void *, s32);
extern void matrix_align_to_down(void *, void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void hero_teleport(void *, void *, s32, s32);
extern s32 moby_state_entered(void *);
extern f32 fast_sin_us(f32);
extern f32 fast_cos_us(f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern f32 angle_add_us(f32, f32);
extern void teleporter_pad_arrival_effect_us(void *);
extern f32 approach_float_us(f32 *, f32, f32);
extern void func_L02_00318910_00317890(void);
extern void hero_reset_state(s32);
extern void func_L01_004026A0_00317890(void *, void *);
extern void teleporter_pad_chunk_fade_draw();
extern void level_chunk_load(s32, s32);
extern s32 timer_tick_us(void *);
extern s32 colour_lerp_us(s32, s32, f32);


/* Update function of what is probably a teleporter pad. Depending on its state it waits for the
   hero to stand on it and accept the prompt, fades the hero out, moves them to the destination
   pad (loading another level chunk first if one is set), and plays the arrival effects before
   going idle again. */
void teleporter_pad_l02_update_us(struct Moby *m) {
    vu0_v4 pos, temp;
    f32 matrix[12] __attribute__((aligned(16)));
    struct TeleporterPadVars *pvars = m->pvar;
    struct TeleporterPadVars *target_pvars;

    switch (m->state) {
    case 0:
        m->update_dist = 255;
        moby_volume_table_build(hero_moby[0], hero_volume_table_florana_us);
        moby_set_state(m, 1, -1);
        break;
    case 1: {
        struct Hero *hero;
        if ((pvars->opening_flag >= 0 && !(progress_flags_us[pvars->opening_flag + level_current_us * 16] & 0x80)) ||
            (pvars->closing_flag >= 0 && (progress_flags_us[pvars->closing_flag + level_current_us * 16] & 0x80) && pvars->other_target == -1)) {
            m->collision = 0;
            m->mode_flags = (m->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(m, 1);
            break;
        }
        m->mode_flags &= 0xFFBE;
        m->mode_flags |= ((struct TeleporterPadL02Data *)m->pclass)->unk_44 & 0x1000;
        m->collision = ((struct TeleporterPadL02Data *)m->pclass)->unk_10;
        if (pvars->target == -1) break;
        hero = &hero_us;
        if ((struct Moby *)hero->ground_moby != m || hero->air_frames != 0 ||
            hero->state == 20 || hero->body_kind != 0) break;
        if (vec_distance_xy_us(&m->position, &hero->pos) < 0.5f && hero->state != 128) {
        } else {
            break;
        }
        teleporter_show_prompt((TeleporterShowPromptView *)m);
        if (!(hero_pad_us->pressed & 0x10) || message_slot0_owner_florana_us[0] != 12 || D_L02_001D6694_00317890 == 2) break;
        moby_play_sound_us(0, 0, m);
        hero->body_moby->mode_flags |= 0x2000;
        moby_set_state(m, 2, -1);
        pvars->spin_angle = rand_angle_us();
        pvars->spin_step = DEG_TO_RAD(100.0f) * NTSC_FRAME_TIME;
        pvars->unk_4C = 0.8f;
        pvars->unk_18 = 0.8f;
        pvars->unk_1C = 1.0f;
        pvars->unk_14 = 0.3f;
#ifdef VERSION_ASIA
        pvars->hero_fade = 1.0f;
#endif
        if (D_L02_001D673C_00317890) {
            vec_sub_ba(&pos, &m->position, &hero->pos);
            hero_move_to_with_vector(&m->position, &pos, 0);
        } else {
            hero_move_to(&m->position, 0, m->rotation.z);
        }
        ball_damage_pushed((u8 *)m, (u8 *)&m->position, 0x10000, 0, 1, 0, 1.5f, 20.0f, 1.0f);
        break;
    }
    case 2: {
        s32 n;
        teleporter_pad_departure_effect_us(m);
#ifdef VERSION_ASIA
        hero_fade_step_us(&pvars->hero_fade, -teleporter_hero_fade_step);
#else
        hero_fade_step_us(-1);
#endif
        teleporter_pad_hero_sparks_us(m, teleporter_pad_spark_colors_us);
        n = hero_move_to_status();
        if (n == 2) {
            hero_change_state_florana_us(0x74, 1);
            pvars->arrival_height = 1.95f;
            moby_set_state(m, 3, -1);
        } else if (n == 0) {
            moby_set_state(m, 4, -1);
        }
        break;
    }
    case 3: {
        struct Hero *hero;
        struct Moby *target;
        vu0_v4 *targetpos;
        hero = &hero_us;
        if (hero->body_moby->opacity >= 13) {
#ifdef VERSION_ASIA
            hero_fade_step_us(&pvars->hero_fade, -teleporter_hero_fade_step);
#else
            hero_fade_step_us(-1);
#endif
            teleporter_pad_hero_sparks_us(m, teleporter_pad_spark_colors_us);
            teleporter_pad_departure_effect_us(m);
            break;
        }
        hero->look_cam_ready = 1;
        if (pvars->chunk >= 0) {
            moby_set_state(m, 5, -1);
            break;
        }
        target = moby_array_base_l02_us + pvars->target * 256;
        if (pvars->other_target != -1 && (progress_flags_us[pvars->closing_flag + level_current_us * 16] & 0x80)) {
            target = moby_array_base_l02_us + pvars->other_target * 256;
        }
        target_pvars = target->pvar;
        targetpos = &target->position;
        pos = *targetpos;
        if (pvars->gravity_point == 1) {
            teleporter_gravity_point_florana_us.x = 200.0f;
            teleporter_gravity_point_florana_us.y = 400.0f;
            teleporter_gravity_point_florana_us.z = 200.0f;
            hero_gravity_center = teleporter_gravity_point_florana_us;
            gravity_direction_us(&m->position, &temp, 0);
            matrix_align_to_down(m->matrix, &temp, matrix);
            gravity_direction_us(targetpos, &temp, 0);
            matrix_align_to_down(target->matrix, &temp, matrix);
        } else if (pvars->gravity_point == 2) {
            teleporter_gravity_point_florana_us.x = 526.922f;
            teleporter_gravity_point_florana_us.y = 200.0f;
            teleporter_gravity_point_florana_us.z = 819.262f;
            hero_gravity_center = teleporter_gravity_point_florana_us;
            gravity_direction_us(&m->position, &temp, 0);
            matrix_align_to_down(m->matrix, &temp, matrix);
            gravity_direction_us(targetpos, &temp, 0);
            matrix_align_to_down(target->matrix, &temp, matrix);
        }
        if (!D_L02_001D673C_00317890) {
            pos.z += 0.2f;
        } else {
            vec_set_length_us(&temp, &target->matrix[2], 0.75f);
            vec_add_ab(&pos, &temp, &pos);
        }
        hero_teleport(&pos, &target->rotation, 0, 1);
        pvars->arrival_fade = 0.6f;
        if (pvars->chunk < 0) teleport_arrival_fade_florana_us = 0.6f;
        target->state = 4;
        target_pvars->arrival_height = 0.0f;
        target_pvars->spin_angle = pvars->spin_angle;
        target_pvars->spin_step = pvars->spin_step;
        target_pvars->unk_4C = pvars->unk_4C;
        target_pvars->unk_14 = pvars->unk_14;
        target_pvars->unk_18 = pvars->unk_18;
        target_pvars->unk_1C = pvars->unk_1C;
        moby_play_sound_us(1, 0, target);
        moby_set_state(m, 1, -1);
        pvars->arrival_height = 1.95f;
        break;
    }
    case 4: {
        struct Particle *particle;
        f32 angle, step, size, life;
        s32 i, n, extra;
        TeleporterPadL02UpdateFxTable *fx;
        if (moby_state_entered(m)) {
            pvars->arrival_fade = 0.6f;
            angle = 0.0f;
            step = 6.2831855f / (f32)teleporter_arrival_particle_count_us;
            for (i = 0; i < teleporter_arrival_particle_count_us; i++) {
                *(vu0_q *)&temp = 0;
                extra = 0;
                temp.x = D_L02_001DC71C * fast_sin_us(angle);
                temp.y = D_L02_001DC71C * fast_cos_us(angle);
                temp.z = D_L02_001DC720;
                pos = temp;
                temp = m->position;
                temp.z += rand_range_us(0.3f, 1.6f);
                pos.z = 0.0f;
                vec_set_length_us(&pos, &pos, (teleporter_arrival_particle_speed_us + rand_range_us(-teleporter_arrival_particle_speed_spread_us, teleporter_arrival_particle_speed_spread_us)) * NTSC_FRAME_TIME);
                n = rand_int_us(teleporter_arrival_particle_life_min_us, teleporter_arrival_particle_life_max_us);
                size = teleporter_arrival_particle_size_us + rand_range_us(-teleporter_arrival_particle_size_spread_us, teleporter_arrival_particle_size_spread_us);
                life = D_L02_001DC714 + rand_range_us(-D_L02_001DC718, D_L02_001DC718);
                {
                    s32 variant = rand_below_us(2);
                    particle = particle_spawn_flame(&temp, &pos, n, 0x108F10, variant ? -1 : 1, 64, 32,
                                                 size * 210000.0f, size * 210000.0f, life * 0.00027777778f, 0);
                }
                fx = particle_type_textures_florana_us;
                if (particle) {
                    extra = particle->spin + 32;
                    particle->texture = *fx->unk_164;
                }
                particle = particle_spawn_flame(&temp, &pos, n, 0xF7F7F7, rand_below_us(2) ? -1 : 1, 48, 48,
                                             size * teleporter_arrival_glow_size_scale_us * 210000.0f,
                                             size * teleporter_arrival_glow_size_scale_us * 210000.0f, life * 0.00027777778f, 0);
                if (particle) {
                    particle->texture = *fx->unk_164;
                    particle->spin = extra;
                }
                angle = angle_add_us(angle, step);
            }
        }
        pvars->arrival_fade -= 0.075f;
        if (pvars->arrival_fade < 0.0f) pvars->arrival_fade = 0.0f;
        if (pvars->chunk < 0) teleport_arrival_fade_florana_us = pvars->arrival_fade;
        if (pvars->arrival_height < 1.95f && *((u8 *)hero_moby[0] + 0x23) < 110) {
#ifdef VERSION_ASIA
            hero_fade_step_us(&pvars->hero_fade, teleporter_hero_fade_step);
#else
            hero_fade_step_us(1);
#endif
            teleporter_pad_hero_sparks_us(m, teleporter_pad_spark_colors_us);
            teleporter_pad_arrival_effect_us(m);
            approach_float_us(&pvars->arrival_height, 1.95f, NTSC_FRAME_TIME);
        } else {
            func_L02_00318910_00317890();
            moby_set_state(m, 1, -1);
        }
        break;
    }
    case 6:
        if (moby_state_entered(m)) pvars->screen_fade = 0.0f;
        pvars->screen_fade += 0.02f;
        look_ready_us[0] = 1;
        if (pvars->screen_fade >= 1.2f) {
            hero_reset_state(0);
            moby_set_state(m, 4, -1);
            pvars->arrival_height = 0.0f;
            moby_play_sound_us(1, 0, m);
        }
        func_L01_004026A0_00317890(teleporter_pad_chunk_fade_draw, m);
        break;
    case 5: {
        struct Moby *target;
        if (moby_state_entered(m)) pvars->screen_fade = 1.0f;
        pvars->screen_fade -= 0.02f;
        look_ready_us[0] = 1;
        if (pvars->screen_fade <= -0.2f) {
            target = moby_array_base_l02_us + pvars->target * 256;
            target->state = 6;
            moby_set_state(m, 1, -1);
            pvars->arrival_height = 1.95f;
            if (pvars->chunk_option >= 0) {
                level_chunk_load(pvars->chunk, pvars->chunk_option);
            } else {
                level_chunk_load(pvars->chunk, 0);
            }
            pos = target->position;
            pos.z += 0.2f;
            hero_teleport(&pos, &target->rotation, 0x74, 1);
            moby_set_state(m, 1, -1);
        }
        func_L01_004026A0_00317890(teleporter_pad_chunk_fade_draw, m);
        break;
    }
    }
    if (timer_tick_us(&pvars->pulse_timer)) pvars->pulse_timer = 60;
    m->glow_color = colour_lerp_us(0x80B0B0B0, 0x80505050,
                             fast_sin_us((f32)pvars->pulse_timer * 6.2831855f / 60.0f) * 0.5f + 0.5f);
}
/* localdecomp:end func_L02_00317890 */
