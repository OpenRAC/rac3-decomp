#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/variants/levels/03_starship_phoenix/system/teleporter_pad_update.h"
#include "pvars/starship_phoenix.h"
#include "structs/hero.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/pad.h"
#include "structs/particle.h"

/* declared by functions of L03_003A2328.c, which this file was cut from */
void moby_set_state(s32, s32, s32);

/* localdecomp:start func_L03_003A2398 */
/* localdecomp:start func_L03_003A2398 */
extern struct Hero hero_003A2398;
extern s32 hero_volume_table[];
extern s32 message_slot0_owner[];
extern s32 hero_moby[];
extern s32 moby_array;
extern s32 teleport_spark_colors; __asm__(".extern D_001DE3F0_sda, 4");
extern char *hero_pad;
extern u8 D_00142765[];
extern u32 D_00142C1C[];

extern s32 timer_tick_short(void *);
extern f32 fast_sin(f32);
extern s32 colour_lerp(s32, s32, f32);
extern void moby_volume_table_build(void *, void *);
extern s32 game_mode_in_cutscene(void);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void objectives_refresh_all(void);
extern void moby_set_triggered(void *, s32);
extern void moby_play_sound(s32, s32, void *);
extern f32 rand_angle(void);
extern void hero_move_to(void *, s32, f32);
extern void ball_damage_pushed(u8 *, u8 *, s32, s32, s32, s32, f32, f32, f32);
extern void teleport_ring_effect(void *);
extern void hero_alpha_step(s32);
extern void teleport_hero_sparks(void *, void *);
extern s32 hero_move_to_status(void);
extern void hero_change_state(s32, s32);
extern void teleport_hero_to(void *, int);
extern s32 class_sound_play(s32, s32, s32, s32);

/* Update for a teleporter pad, its color pulsing. The hero stands on it and confirms the prompt;
   spark rings and a fade dissolve him, then he is moved to the linked exit moby. A missing
   progress flag instead has the pad activate another moby. */
void teleporter_pad_update(struct Moby *moby) {
    struct TeleporterPadL03Vars *pvars = moby->pvar;
    f32 pulse;
    if (timer_tick_short(&pvars->timer) != 0) {
        pvars->timer = 50;
    }
    pulse = fast_sin((f32)pvars->timer * 6.2831855f / 50.0f);
    moby->glow_color = colour_lerp(0x80B0B0B0, 0x80505050, pulse * 0.5f + 0.5f);
    switch (moby->state) {
    case 0:
        moby_volume_table_build((void *)hero_moby[0], hero_volume_table);
        moby_set_state((s32)moby, 2, -1);
        break;
    case 1:
        break;
    case 2:
        if (hero_003A2398.ground_frames != 0 && hero_003A2398.ground_moby == moby) {
            if (game_mode_in_cutscene() == 0) {
                moby_set_state((s32)moby, 3, -1);
            }
        }
        break;
    case 3:
        message_slot_show(0, 12, 0xA27, 1, 0, 0, 0);
        if (hero_003A2398.ground_frames == 0 || hero_003A2398.ground_moby != moby) {
            moby_set_state((s32)moby, 2, -1);
        }
        if (message_slot0_owner[0] == 12) {
            struct Pad *pad_input = hero_pad;
            if (pad_input->pressed & 0x10) {
                D_00142765[0] = 1;
                objectives_refresh_all();
                if ((D_00142C1C[0] & 0x40000000) == 0) {
                    struct Moby *linked_moby = (char *)moby_array + (pvars->moby_index2 << 8);
                    moby_set_triggered(linked_moby, 1);
                    linked_moby->update_dist = 0xFF;
                    (*(void (**)(char *))(&linked_moby->update))(linked_moby);
                    moby_set_state((s32)moby, 2, -1);
                } else {
                    f32 angle;
                    f32 full = 1.0f;
                    moby_play_sound(0, 0, moby);
                    hero_003A2398.body_moby->mode_flags |= 0x2000;
                    angle = rand_angle();
                    pvars->angle = angle;
                    pvars->unk_14 = 0.03490658849f;
                    pvars->unk_1C = 0.8f;
                    pvars->unk_20 = 0.8f;
                    pvars->full = full;
                    pvars->unk_10 = 0.3f;
                    hero_move_to(&moby->position, 0, moby->rotation.z);
                    ball_damage_pushed((u8 *)moby, &moby->position, 0x10000, 0, 1, 0, 1.5f, 20.0f, full);
                    moby_set_state((s32)moby, 4, -1);
                }
            }
        }
        break;
    case 4:
        teleport_ring_effect(moby);
        hero_alpha_step(-1);
        teleport_hero_sparks(moby, &teleport_spark_colors);
        moby->mode_flags &= 0xFFBE;
        moby->mode_flags |= moby->pclass->mode_flags & 0x1000;
        moby->collision = moby->pclass->collision;
        if (hero_move_to_status() == 2) {
            hero_change_state(0x74, 1);
            moby_set_state((s32)moby, 5, -1);
        }
        break;
    case 5: {
        char *ratchet_moby;
        moby->mode_flags &= 0xFFBE;
        moby->mode_flags |= moby->pclass->mode_flags & 0x1000;
        moby->collision = moby->pclass->collision;
        ratchet_moby = (s8 *)hero_003A2398.body_moby;
        if ((u8)ratchet_moby[0x23] >= 0xD) {
            hero_alpha_step(-1);
            teleport_hero_sparks(moby, &teleport_spark_colors);
            teleport_ring_effect(moby);
        } else {
            char *exit_moby;
            hero_003A2398.look_cam_ready = 1;
            exit_moby = (char *)moby_array + (pvars->moby_index << 8);
            teleport_hero_to(exit_moby, 1);
            class_sound_play(1, 0, (s32)exit_moby, 0x19CD);
            moby_set_state((s32)moby, 2, -1);
        }
        break;
    }
    }
}
/* localdecomp:end func_L03_003A2398 */
/* localdecomp:end func_L03_003A2398 */
/* localdecomp:end func_L03_003A2398 */
/* localdecomp:end func_L03_003A2398 */

/* localdecomp:start func_L03_003A2790 */
extern struct Hero hero_003A2790;
extern struct PhoenixParticleTextures phoenix_particle_textures;
extern u8 hero_volume_table_003A2790[];
__asm__(".extern D_001A4BE0_003A2790, 16");
__asm__(".extern D_L03_0021F298_003A2790, 16");
__asm__(".extern D_L03_002A1420_003A2790, 16");
void moby_random_volume_point(f32, void *, void *, void *, s32);
void vec_set_length(vu0_v4 *, vu0_v4 *, f32);
f32 rand_range_signed(f32, f32);
f32 rand_range(f32, f32);
s32 rand_int(s32, s32);
u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* Emits 24 rising sparks in two colors from random points on the hero's body; the strength at
   pvars+0x10 ramps up to 1. */
void teleport_hero_sparks(void *moby_ptr, void *colors_ptr) {
    struct Moby *moby = moby_ptr;
    s32 *colors = colors_ptr;
    char point[0x10];
    vu0_v4 velocity;
    f32 *pvars = moby->pvar;
    s32 i;
    for (i = 0; i < 24; i++) {
        s32 spin;
        f32 size;
        struct Particle *particle;
        moby_random_volume_point(0.0f, hero_003A2790.body_moby, hero_volume_table_003A2790, point, 0);
        velocity = moby->matrix[2];
        vec_set_length(&velocity, &velocity, pvars[4] * 0.040000003f);
        spin = (s32)rand_range_signed(2.0f, 5.0f);
        size = rand_range(0.05f, 0.1f);
        particle = particle_spawn_sprite(point, &velocity, (s32)((f32)((rand_int(20, 25) * 5 + 2) / 6) * pvars[4]), colors[0], spin, 0x7F, 0x7F, size * 210000.0f, 2100.0f, -0.0012f, 1);
        spin = -(spin * 2);
        particle = particle_spawn_sprite(point, &velocity, (s32)((f32)((rand_int(20, 25) * 5 + 2) / 6) * pvars[4]), colors[1], spin, 0x30, 0x30, (size *= 4.0f) * 210000.0f, 4200.0f, -0.0012f, 0);
        if (particle) particle->texture = *phoenix_particle_textures.unk_D4;
    }
    pvars[4] = pvars[4] + 0.035000004f;
    if (pvars[4] > 1.0f) pvars[4] = 1.0f;
}
/* localdecomp:end func_L03_003A2790 */
