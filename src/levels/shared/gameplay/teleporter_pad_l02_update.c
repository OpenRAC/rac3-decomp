#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l02_001de99c.h"
#include "names/variants/levels/shared/gameplay/teleporter_pad_l02_update.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/shared_gameplay_records.h"
#include "structs/gameplay_types.h"
#include "structs/particle.h"


/* localdecomp:start func_L02_00317D28 */
#include "vu0.h"


extern void *hero_moby[];
extern u8 hero_volume_table[];
extern u8 progress_flags[];
extern s32 level_current;
extern struct Hero hero;
extern struct Pad *hero_pad;
extern s32 message_slot0_owner[];
extern s32 game_mode_current;
extern s32 level_custom_gravity;
extern u8 *moby_array;
extern vu0_v4 teleporter_gravity_point_florana __attribute__((section(".sdata")));
extern vu0_v4 hero_gravity_center;
extern f32 teleport_arrival_fade_florana;
extern u8 particle_type_textures[];
extern u8 look_ready[];
extern u8 teleporter_pad_spark_colors[] __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC6B0, 8");
extern s32 teleporter_arrival_particle_count __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC6B8, 4");
extern s32 teleporter_arrival_particle_life_min __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC6BC, 4");
extern s32 teleporter_arrival_particle_life_max __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC6C0, 4");
extern f32 teleporter_arrival_particle_speed __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC6C4, 4");
extern f32 teleporter_arrival_particle_speed_spread __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC6C8, 4");
extern f32 teleporter_arrival_particle_size __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC6CC, 4");
extern f32 teleporter_arrival_particle_size_spread __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC6D0, 4");
extern f32 D_L02_001DC6D4 __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC6D4, 4");
extern f32 D_L02_001DC6D8 __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC6D8, 4");
extern f32 D_L02_001DC6DC __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC6DC, 4");
extern f32 D_L02_001DC6E0 __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC6E0, 4");
extern f32 teleporter_arrival_glow_size_scale __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC6E4, 4");
extern f32 teleporter_hero_fade_step __attribute__((section(".sdata")));
__asm__(".extern D_L02_001DC6E8, 4");

extern void moby_volume_table_build(void *, void *);
extern void moby_sounds_stop(void *, s32);
extern f32 vec_distance_xy(void *, void *);
extern void teleporter_show_prompt(TeleporterShowPromptView *);
extern void moby_play_sound(s32, s32, void *);
extern void moby_set_state(void *, s32, s32);
extern f32 rand_angle(void);
extern void hero_move_to_with_vector(void *, void *, s32);
extern void hero_move_to(void *, s32, f32);
extern void ball_damage_pushed(u8 *, u8 *, s32, s32, s32, s32, f32, f32, f32);
extern void teleporter_pad_departure_effect(void *);
extern void hero_fade_step(f32 *, f32);
extern void teleporter_pad_hero_sparks(void *, void *);
extern s32 hero_move_to_status(void);
extern void hero_change_state_florana(s32, s32);
extern void gravity_direction(void *, void *, s32);
extern void matrix_align_to_down(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void hero_teleport(void *, void *, s32, s32);
extern s32 moby_state_entered(void *);
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern f32 angle_add(f32, f32);
extern void teleporter_pad_arrival_effect(void *);
extern f32 approach_float(f32 *, f32, f32);
extern void hero_restore_opacity(void);
extern void hero_reset_state(s32);
extern void draw_callback_add(void *, void *);
extern void teleporter_pad_chunk_fade_draw();
extern void level_chunk_load(s32, s32);
extern s32 timer_tick(void *);
extern s32 colour_lerp(s32, s32, f32);


/* Update function of what is probably a teleporter pad. Depending on its state it waits for the
   hero to stand on it and accept the prompt, fades the hero out, moves them to the destination
   pad (loading another level chunk first if one is set), and plays the arrival effects before
   going idle again. */
void teleporter_pad_l02_update(struct Moby *moby) {
    vu0_v4 pos, temp;
    f32 matrix[12] __attribute__((aligned(16)));
    struct TeleporterPadVars *pvars = moby->pvar;
    struct TeleporterPadVars *target_pvars;

    switch (moby->state) {
    case 0:
        moby->update_dist = 255;
        moby_volume_table_build(hero_moby[0], hero_volume_table);
        moby_set_state(moby, 1, -1);
        break;
    /* Idle: hidden while the progress flags say so, otherwise waiting for the hero. */
    case 1: {
        struct Hero *ratchet;
        if ((pvars->opening_flag >= 0 && !(progress_flags[pvars->opening_flag + level_current * 16] & 0x80)) ||
            (pvars->closing_flag >= 0 && (progress_flags[pvars->closing_flag + level_current * 16] & 0x80) && pvars->other_target == -1)) {
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            break;
        }
        moby->mode_flags &= 0xFFBE;
        moby->mode_flags |= ((struct TeleporterPadL02Data *)moby->pclass)->unk_44 & 0x1000;
        moby->collision = ((struct TeleporterPadL02Data *)moby->pclass)->unk_10;
        if (pvars->target == -1) break;
        ratchet = &hero;
        if ((struct Moby *)ratchet->ground_moby != moby || ratchet->air_frames != 0 ||
            ratchet->state == 20 || ratchet->body_kind != 0) break;
        if (!(vec_distance_xy(&moby->position, &ratchet->pos) < 0.5f) || ratchet->state == 128) break;
        teleporter_show_prompt((TeleporterShowPromptView *)moby);
        if (!(hero_pad->pressed & 0x10) || message_slot0_owner[0] != 12 || game_mode_current == 2) break;
        moby_play_sound(0, 0, moby);
        ratchet->body_moby->mode_flags |= 0x2000;
        moby_set_state(moby, 2, -1);
        pvars->spin_angle = rand_angle();
        pvars->spin_step = 0.03490659f;
        pvars->unk_4C = 0.8f;
        pvars->unk_18 = 0.8f;
        pvars->unk_1C = 1.0f;
        pvars->unk_14 = 0.3f;
        pvars->hero_fade = 1.0f;
        if (level_custom_gravity) {
            vec_sub_ba(&pos, &moby->position, &ratchet->pos);
            hero_move_to_with_vector(&moby->position, &pos, 0);
        } else {
            hero_move_to(&moby->position, 0, moby->rotation.z);
        }
        ball_damage_pushed((u8 *)moby, (u8 *)&moby->position, 0x10000, 0, 1, 0, 1.5f, 20.0f, 1.0f);
        break;
    }
    case 2: {
        s32 n;
        teleporter_pad_departure_effect(moby);
        hero_fade_step(&pvars->hero_fade, -teleporter_hero_fade_step);
        teleporter_pad_hero_sparks(moby, teleporter_pad_spark_colors);
        n = hero_move_to_status();
        if (n == 2) {
            hero_change_state_florana(0x74, 1);
            pvars->arrival_height = 1.95f;
            moby_set_state(moby, 3, -1);
        } else if (n == 0) {
            moby_set_state(moby, 4, -1);
        }
        break;
    }
    case 3: {
        struct Hero *ratchet;
        struct Moby *target;
        vu0_v4 *target_pos;
        ratchet = &hero;
        if (ratchet->body_moby->opacity >= 13) {
            hero_fade_step(&pvars->hero_fade, -teleporter_hero_fade_step);
            teleporter_pad_hero_sparks(moby, teleporter_pad_spark_colors);
            teleporter_pad_departure_effect(moby);
            break;
        }
        ratchet->look_cam_ready = 1;
        if (pvars->chunk >= 0) {
            moby_set_state(moby, 5, -1);
            break;
        }
        target = moby_array + pvars->target * 256;
        if (pvars->other_target != -1 && (progress_flags[pvars->closing_flag + level_current * 16] & 0x80)) {
            target = moby_array + pvars->other_target * 256;
        }
        target_pvars = target->pvar;
        target_pos = &target->position;
        pos = *target_pos;
        if (pvars->gravity_point == 1) {
            teleporter_gravity_point_florana.x = 200.0f;
            teleporter_gravity_point_florana.y = 400.0f;
            teleporter_gravity_point_florana.z = 200.0f;
            hero_gravity_center = teleporter_gravity_point_florana;
            gravity_direction(&moby->position, &temp, 0);
            matrix_align_to_down(moby->matrix, &temp, matrix);
            gravity_direction(target_pos, &temp, 0);
            matrix_align_to_down(target->matrix, &temp, matrix);
        } else if (pvars->gravity_point == 2) {
            teleporter_gravity_point_florana.x = 526.922f;
            teleporter_gravity_point_florana.y = 200.0f;
            teleporter_gravity_point_florana.z = 819.262f;
            hero_gravity_center = teleporter_gravity_point_florana;
            gravity_direction(&moby->position, &temp, 0);
            matrix_align_to_down(moby->matrix, &temp, matrix);
            gravity_direction(target_pos, &temp, 0);
            matrix_align_to_down(target->matrix, &temp, matrix);
        }
        if (!level_custom_gravity) {
            pos.z += 0.2f;
        } else {
            vec_set_length(&temp, &target->matrix[2], 0.75f);
            vec_add_ab(&pos, &temp, &pos);
        }
        hero_teleport(&pos, &target->rotation, 0, 1);
        pvars->arrival_fade = 0.6f;
        if (pvars->chunk < 0) teleport_arrival_fade_florana = 0.6f;
        target->state = 4;
        target_pvars->arrival_height = 0.0f;
        target_pvars->spin_angle = pvars->spin_angle;
        target_pvars->spin_step = pvars->spin_step;
        target_pvars->unk_4C = pvars->unk_4C;
        target_pvars->unk_14 = pvars->unk_14;
        target_pvars->unk_18 = pvars->unk_18;
        target_pvars->unk_1C = pvars->unk_1C;
        moby_play_sound(1, 0, target);
        moby_set_state(moby, 1, -1);
        pvars->arrival_height = 1.95f;
        break;
    }
    /* Arrival: a ring of particles on the first frame, then the hero fades back in. */
    case 4: {
        struct Particle *particle;
        f32 angle, step, size, life;
        s32 i, n, extra;
        TeleporterPadL02UpdateFxTable *fx_table;
        if (moby_state_entered(moby)) {
            pvars->arrival_fade = 0.6f;
            angle = 0.0f;
            step = 6.2831855f / (f32)teleporter_arrival_particle_count;
            for (i = 0; i < teleporter_arrival_particle_count; i++) {
                *(vu0_q *)&temp = 0;
                extra = 0;
                temp.x = D_L02_001DC6DC * fast_sin(angle);
                temp.y = D_L02_001DC6DC * fast_cos(angle);
                temp.z = D_L02_001DC6E0;
                pos = temp;
                temp = moby->position;
                temp.z += rand_range(0.3f, 1.6f);
                pos.z = 0.0f;
                vec_set_length(&pos, &pos, (teleporter_arrival_particle_speed + rand_range(-teleporter_arrival_particle_speed_spread, teleporter_arrival_particle_speed_spread)) * 0.020000001f);
                n = rand_int(teleporter_arrival_particle_life_min, teleporter_arrival_particle_life_max);
                size = teleporter_arrival_particle_size + rand_range(-teleporter_arrival_particle_size_spread, teleporter_arrival_particle_size_spread);
                life = D_L02_001DC6D4 + rand_range(-D_L02_001DC6D8, D_L02_001DC6D8);
                {
                    s32 variant = rand_below(2);
                    particle = particle_spawn_flame(&temp, &pos, n, 0x108F10, variant ? -1 : 1, 64, 32,
                                                 size * 210000.0f, size * 210000.0f, life * 0.00040000002f, 0);
                }
                fx_table = particle_type_textures;
                if (particle) {
                    extra = particle->spin + 32;
                    particle->texture = *fx_table->unk_164;
                }
                particle = particle_spawn_flame(&temp, &pos, n, 0xF7F7F7, rand_below(2) ? -1 : 1, 48, 48,
                                             size * teleporter_arrival_glow_size_scale * 210000.0f,
                                             size * teleporter_arrival_glow_size_scale * 210000.0f, life * 0.00040000002f, 0);
                if (particle) {
                    particle->texture = *fx_table->unk_164;
                    particle->spin = extra;
                }
                angle = angle_add(angle, step);
            }
        }
        pvars->arrival_fade -= 0.075f;
        if (pvars->arrival_fade < 0.0f) pvars->arrival_fade = 0.0f;
        if (pvars->chunk < 0) teleport_arrival_fade_florana = pvars->arrival_fade;
        if (pvars->arrival_height < 1.95f && *((u8 *)hero_moby[0] + 0x23) < 110) {
            hero_fade_step(&pvars->hero_fade, teleporter_hero_fade_step);
            teleporter_pad_hero_sparks(moby, teleporter_pad_spark_colors);
            teleporter_pad_arrival_effect(moby);
            approach_float(&pvars->arrival_height, 1.95f, 0.020000001f);
        } else {
            hero_restore_opacity();
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    /* Fades back in after a chunk load, then goes on to the arrival state. */
    case 6:
        if (moby_state_entered(moby)) pvars->screen_fade = 0.0f;
        pvars->screen_fade += 0.02f;
        look_ready[0] = 1;
        if (pvars->screen_fade >= 1.2f) {
            hero_reset_state(0);
            moby_set_state(moby, 4, -1);
            pvars->arrival_height = 0.0f;
            moby_play_sound(1, 0, moby);
        }
        draw_callback_add(teleporter_pad_chunk_fade_draw, moby);
        break;
    /* Fades out, then loads the other chunk and hands over to the destination pad. */
    case 5: {
        struct Moby *target;
        if (moby_state_entered(moby)) pvars->screen_fade = 1.0f;
        pvars->screen_fade -= 0.02f;
        look_ready[0] = 1;
        if (pvars->screen_fade <= -0.2f) {
            target = moby_array + pvars->target * 256;
            target->state = 6;
            moby_set_state(moby, 1, -1);
            pvars->arrival_height = 1.95f;
            if (pvars->chunk_option >= 0) {
                level_chunk_load(pvars->chunk, pvars->chunk_option);
            } else {
                level_chunk_load(pvars->chunk, 0);
            }
            pos = target->position;
            pos.z += 0.2f;
            hero_teleport(&pos, &target->rotation, 0x74, 1);
            moby_set_state(moby, 1, -1);
        }
        draw_callback_add(teleporter_pad_chunk_fade_draw, moby);
        break;
    }
    }
    if (timer_tick(&pvars->pulse_timer)) pvars->pulse_timer = 50;
    moby->glow_color = colour_lerp(0x80B0B0B0, 0x80505050,
                             fast_sin((f32)pvars->pulse_timer * 6.2831855f / 50.0f) * 0.5f + 0.5f);
}
/* localdecomp:end func_L02_00317D28 */
