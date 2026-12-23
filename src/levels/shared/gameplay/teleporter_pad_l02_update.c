#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l02_001de99c.h"
#include "names/variants/levels/shared/gameplay/teleporter_pad_l02_update.h"

typedef struct { u8 p0[0x23]; u8 f23; u8 p24[0x10]; u16 f34; } HeroOpacityMoby;

typedef struct { char pad[0x10]; unsigned int kind; } B;
typedef struct { char pad[0x68]; B *b; } A;

typedef struct { u8 p0[0x23]; s8 f23; } HeroFadeMoby;
typedef struct { u8 p0[0x1200]; HeroFadeMoby *e[3]; u8 pad[0x50 - 0xC]; } HeroAttachmentFadeSlot;
typedef struct { u8 p0[0x25C0]; HeroFadeMoby *g; } HeroFadeRecord;

/* localdecomp:start func_L02_00317D28 */
/* `teleporter_pad_l02_update` log:
 * v1: written from the PAL asm, with the NTSC-U draft (func_L02_00317890) as the skeleton: 580 diff.
 * $gp slots 0x1DC6B0-0x1DC6E8: section(".sdata") + .extern size hints (ps2as gave lui $at without): 361.
 * case 1 store order, case 3 x/y/z store order, divs row 2 0: 353.
 * case 4: the 0x21E0D8 table pointer in a local, set in the loop (loop.c hoists the full address): 108.
 * case 5: if/else around the two `level_chunk_load` calls instead of ?: : 2.
 * case 4: life * 0.0004f at each argument instead of life *= 0.0004f: MATCH (needs -mvu0-use-vf0-vf2).
 */
#include "vu0.h"

typedef union { s32 i[24]; f32 f[24]; } TeleporterPadVars;
typedef struct TeleporterPadMoby {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[3];
    u8 *data;
    u8 pad28[8];
    u8 opacity;
    u8 pad31[3];
    u16 flags;
    u8 pad36[0x32];
    TeleporterPadVars *vars;
    u8 pad6c[0xC];
    s32 color;
    u8 pad7c[0x1C];
    s32 f98;
    u8 pad9c[0x24];
    u8 matrix[0x20];
    vu0_v4 rot;
    u8 padf0[8];
    f32 angle;
} TeleporterPadMoby;

extern void *hero_moby[];
extern u8 hero_volume_table[];
extern u8 progress_flags[];
extern s32 level_current;
extern u8 hero[];
extern u8 *hero_pad;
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
extern void teleporter_show_prompt(A *);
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
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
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
void teleporter_pad_l02_update(TeleporterPadMoby *moby) {
    vu0_v4 pos, temp;
    f32 matrix[12] __attribute__((aligned(16)));
    TeleporterPadVars *pvars = moby->vars;
    TeleporterPadVars *target_pvars;

    switch (moby->state) {
    case 0:
        moby->opacity = 255;
        moby_volume_table_build(hero_moby[0], hero_volume_table);
        moby_set_state(moby, 1, -1);
        break;
    /* Idle: hidden while the progress flags say so, otherwise waiting for the hero. */
    case 1: {
        u8 *ratchet;
        if ((pvars->i[2] >= 0 && !(progress_flags[pvars->i[2] + level_current * 16] & 0x80)) ||
            (pvars->i[3] >= 0 && (progress_flags[pvars->i[3] + level_current * 16] & 0x80) && pvars->i[1] == -1)) {
            moby->f98 = 0;
            moby->flags = (moby->flags | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            break;
        }
        moby->flags &= 0xFFBE;
        moby->flags |= *(u16 *)(moby->data + 0x44) & 0x1000;
        moby->f98 = *(s32 *)(moby->data + 0x10);
        if (pvars->i[0] == -1) break;
        ratchet = hero;
        if (*(TeleporterPadMoby **)(ratchet + 0x35C) != moby || *(s16 *)(ratchet + 0x36E) != 0 ||
            *(s32 *)(ratchet + 0x25C4) == 20 || ratchet[0x25E4] != 0) break;
        if (!(vec_distance_xy(&moby->pos, ratchet + 0x80) < 0.5f) || *(s32 *)(ratchet + 0x25C4) == 128) break;
        teleporter_show_prompt((A *)moby);
        if (!(*(s32 *)(hero_pad + 0x1A4) & 0x10) || message_slot0_owner[0] != 12 || game_mode_current == 2) break;
        moby_play_sound(0, 0, moby);
        *(u16 *)(*(u8 **)(ratchet + 0x25C0) + 0x34) |= 0x2000;
        moby_set_state(moby, 2, -1);
        pvars->f[0x44 / 4] = rand_angle();
        pvars->f[0x48 / 4] = 0.03490659f;
        pvars->f[0x4C / 4] = 0.8f;
        pvars->f[0x18 / 4] = 0.8f;
        pvars->f[0x1C / 4] = 1.0f;
        pvars->f[0x14 / 4] = 0.3f;
        pvars->f[0x54 / 4] = 1.0f;
        if (level_custom_gravity) {
            vec_sub_ba(&pos, &moby->pos, ratchet + 0x80);
            hero_move_to_with_vector(&moby->pos, &pos, 0);
        } else {
            hero_move_to(&moby->pos, 0, moby->angle);
        }
        ball_damage_pushed((u8 *)moby, (u8 *)&moby->pos, 0x10000, 0, 1, 0, 1.5f, 20.0f, 1.0f);
        break;
    }
    case 2: {
        s32 n;
        teleporter_pad_departure_effect(moby);
        hero_fade_step(&pvars->f[0x54 / 4], -teleporter_hero_fade_step);
        teleporter_pad_hero_sparks(moby, teleporter_pad_spark_colors);
        n = hero_move_to_status();
        if (n == 2) {
            hero_change_state_florana(0x74, 1);
            pvars->f[0x24 / 4] = 1.95f;
            moby_set_state(moby, 3, -1);
        } else if (n == 0) {
            moby_set_state(moby, 4, -1);
        }
        break;
    }
    case 3: {
        u8 *ratchet;
        u8 *target;
        vu0_v4 *target_pos;
        ratchet = hero;
        if (*(*(u8 **)(ratchet + 0x25C0) + 0x23) >= 13) {
            hero_fade_step(&pvars->f[0x54 / 4], -teleporter_hero_fade_step);
            teleporter_pad_hero_sparks(moby, teleporter_pad_spark_colors);
            teleporter_pad_departure_effect(moby);
            break;
        }
        ratchet[0x25E5] = 1;
        if (pvars->i[0x28 / 4] >= 0) {
            moby_set_state(moby, 5, -1);
            break;
        }
        target = moby_array + pvars->i[0] * 256;
        if (pvars->i[1] != -1 && (progress_flags[pvars->i[3] + level_current * 16] & 0x80)) {
            target = moby_array + pvars->i[1] * 256;
        }
        target_pvars = *(TeleporterPadVars **)(target + 0x68);
        target_pos = (vu0_v4 *)(target + 0x10);
        pos = *target_pos;
        if (pvars->i[0x50 / 4] == 1) {
            teleporter_gravity_point_florana.x = 200.0f;
            teleporter_gravity_point_florana.y = 400.0f;
            teleporter_gravity_point_florana.z = 200.0f;
            hero_gravity_center = teleporter_gravity_point_florana;
            gravity_direction(&moby->pos, &temp, 0);
            matrix_align_to_down(moby->matrix, &temp, matrix);
            gravity_direction(target_pos, &temp, 0);
            matrix_align_to_down(target + 0xC0, &temp, matrix);
        } else if (pvars->i[0x50 / 4] == 2) {
            teleporter_gravity_point_florana.x = 526.922f;
            teleporter_gravity_point_florana.y = 200.0f;
            teleporter_gravity_point_florana.z = 819.262f;
            hero_gravity_center = teleporter_gravity_point_florana;
            gravity_direction(&moby->pos, &temp, 0);
            matrix_align_to_down(moby->matrix, &temp, matrix);
            gravity_direction(target_pos, &temp, 0);
            matrix_align_to_down(target + 0xC0, &temp, matrix);
        }
        if (!level_custom_gravity) {
            pos.z += 0.2f;
        } else {
            vec_set_length(&temp, target + 0xE0, 0.75f);
            vec_add_ab(&pos, &temp, &pos);
        }
        hero_teleport(&pos, target + 0xF0, 0, 1);
        pvars->f[0x40 / 4] = 0.6f;
        if (pvars->i[0x28 / 4] < 0) teleport_arrival_fade_florana = 0.6f;
        target[0x20] = 4;
        target_pvars->i[0x24 / 4] = 0;
        target_pvars->f[0x44 / 4] = pvars->f[0x44 / 4];
        target_pvars->f[0x48 / 4] = pvars->f[0x48 / 4];
        target_pvars->f[0x4C / 4] = pvars->f[0x4C / 4];
        target_pvars->f[0x14 / 4] = pvars->f[0x14 / 4];
        target_pvars->f[0x18 / 4] = pvars->f[0x18 / 4];
        target_pvars->f[0x1C / 4] = pvars->f[0x1C / 4];
        moby_play_sound(1, 0, target);
        moby_set_state(moby, 1, -1);
        pvars->f[0x24 / 4] = 1.95f;
        break;
    }
    /* Arrival: a ring of particles on the first frame, then the hero fades back in. */
    case 4: {
        u8 *particle;
        f32 angle, step, size, life;
        s32 i, n, extra;
        u8 *fx_table;
        if (moby_state_entered(moby)) {
            pvars->f[0x40 / 4] = 0.6f;
            angle = 0.0f;
            step = 6.2831855f / (f32)teleporter_arrival_particle_count;
            for (i = 0; i < teleporter_arrival_particle_count; i++) {
                *(vu0_q *)&temp = 0;
                extra = 0;
                temp.x = D_L02_001DC6DC * fast_sin(angle);
                temp.y = D_L02_001DC6DC * fast_cos(angle);
                temp.z = D_L02_001DC6E0;
                pos = temp;
                temp = moby->pos;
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
                    extra = particle[8] + 32;
                    particle[2] = **(u8 **)(fx_table + 0x164);
                }
                particle = particle_spawn_flame(&temp, &pos, n, 0xF7F7F7, rand_below(2) ? -1 : 1, 48, 48,
                                             size * teleporter_arrival_glow_size_scale * 210000.0f,
                                             size * teleporter_arrival_glow_size_scale * 210000.0f, life * 0.00040000002f, 0);
                if (particle) {
                    particle[2] = **(u8 **)(fx_table + 0x164);
                    particle[8] = extra;
                }
                angle = angle_add(angle, step);
            }
        }
        pvars->f[0x40 / 4] -= 0.075f;
        if (pvars->f[0x40 / 4] < 0.0f) pvars->f[0x40 / 4] = 0.0f;
        if (pvars->i[0x28 / 4] < 0) teleport_arrival_fade_florana = pvars->f[0x40 / 4];
        if (pvars->f[0x24 / 4] < 1.95f && *((u8 *)hero_moby[0] + 0x23) < 110) {
            hero_fade_step(&pvars->f[0x54 / 4], teleporter_hero_fade_step);
            teleporter_pad_hero_sparks(moby, teleporter_pad_spark_colors);
            teleporter_pad_arrival_effect(moby);
            approach_float(&pvars->f[0x24 / 4], 1.95f, 0.020000001f);
        } else {
            hero_restore_opacity();
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    /* Fades back in after a chunk load, then goes on to the arrival state. */
    case 6:
        if (moby_state_entered(moby)) pvars->i[0x2C / 4] = 0;
        pvars->f[0x2C / 4] += 0.02f;
        look_ready[0] = 1;
        if (pvars->f[0x2C / 4] >= 1.2f) {
            hero_reset_state(0);
            moby_set_state(moby, 4, -1);
            pvars->i[0x24 / 4] = 0;
            moby_play_sound(1, 0, moby);
        }
        draw_callback_add(teleporter_pad_chunk_fade_draw, moby);
        break;
    /* Fades out, then loads the other chunk and hands over to the destination pad. */
    case 5: {
        u8 *target;
        if (moby_state_entered(moby)) pvars->f[0x2C / 4] = 1.0f;
        pvars->f[0x2C / 4] -= 0.02f;
        look_ready[0] = 1;
        if (pvars->f[0x2C / 4] <= -0.2f) {
            target = moby_array + pvars->i[0] * 256;
            target[0x20] = 6;
            moby_set_state(moby, 1, -1);
            pvars->f[0x24 / 4] = 1.95f;
            if (pvars->i[0x30 / 4] >= 0) {
                level_chunk_load(pvars->i[0x28 / 4], pvars->i[0x30 / 4]);
            } else {
                level_chunk_load(pvars->i[0x28 / 4], 0);
            }
            pos = *(vu0_v4 *)(target + 0x10);
            pos.z += 0.2f;
            hero_teleport(&pos, target + 0xF0, 0x74, 1);
            moby_set_state(moby, 1, -1);
        }
        draw_callback_add(teleporter_pad_chunk_fade_draw, moby);
        break;
    }
    }
    if (timer_tick(&pvars->i[0x38 / 4])) pvars->i[0x38 / 4] = 50;
    moby->color = colour_lerp(0x80B0B0B0, 0x80505050,
                             fast_sin((f32)pvars->i[0x38 / 4] * 6.2831855f / 50.0f) * 0.5f + 0.5f);
}
/* localdecomp:end func_L02_00317D28 */
