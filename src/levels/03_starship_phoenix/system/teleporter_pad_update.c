#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/variants/levels/03_starship_phoenix/system/teleporter_pad_update.h"

/* declared by functions of L03_003A2328.c, which this file was cut from */
void moby_set_state(s32, s32, s32);

/* localdecomp:start func_L03_003A2398 */
/* localdecomp:start func_L03_003A2398 */
typedef struct T_003A2398 {
    char pad0[0x35C];
    void *owner;
    s32 flag;
    char pad1[0x25C0 - 0x364];
    char *cur;
} T_003A2398;
extern T_003A2398 hero_003A2398;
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
void teleporter_pad_update(char *moby) {
    char *pvars = *(char **)(moby + 0x68);
    f32 pulse;
    if (timer_tick_short(pvars + 0x24) != 0) {
        *(s16 *)(pvars + 0x24) = 50;
    }
    pulse = fast_sin((f32)*(s16 *)(pvars + 0x24) * 6.2831855f / 50.0f);
    *(s32 *)(moby + 0x78) = colour_lerp(0x80B0B0B0, 0x80505050, pulse * 0.5f + 0.5f);
    switch (*(u8 *)(moby + 0x20)) {
    case 0:
        moby_volume_table_build((void *)hero_moby[0], hero_volume_table);
        moby_set_state((s32)moby, 2, -1);
        break;
    case 1:
        break;
    case 2:
        if (hero_003A2398.flag != 0 && hero_003A2398.owner == moby) {
            if (game_mode_in_cutscene() == 0) {
                moby_set_state((s32)moby, 3, -1);
            }
        }
        break;
    case 3:
        message_slot_show(0, 12, 0xA27, 1, 0, 0, 0);
        if (hero_003A2398.flag == 0 || hero_003A2398.owner != moby) {
            moby_set_state((s32)moby, 2, -1);
        }
        if (message_slot0_owner[0] == 12) {
            char *pad_input = hero_pad;
            if (*(s32 *)(pad_input + 0x1A4) & 0x10) {
                D_00142765[0] = 1;
                objectives_refresh_all();
                if ((D_00142C1C[0] & 0x40000000) == 0) {
                    char *linked_moby = (char *)moby_array + (*(s32 *)(pvars + 8) << 8);
                    moby_set_triggered(linked_moby, 1);
                    *(u8 *)(linked_moby + 0x30) = 0xFF;
                    (*(void (**)(char *))(linked_moby + 0x64))(linked_moby);
                    moby_set_state((s32)moby, 2, -1);
                } else {
                    f32 angle;
                    f32 full = 1.0f;
                    moby_play_sound(0, 0, moby);
                    *(u16 *)(hero_003A2398.cur + 0x34) |= 0x2000;
                    angle = rand_angle();
                    *(f32 *)(pvars + 0x18) = angle;
                    *(f32 *)(pvars + 0x14) = 0.03490658849f;
                    *(f32 *)(pvars + 0x1C) = 0.8f;
                    *(f32 *)(pvars + 0x20) = 0.8f;
                    *(f32 *)(pvars + 0xC) = full;
                    *(f32 *)(pvars + 0x10) = 0.3f;
                    hero_move_to(moby + 0x10, 0, *(f32 *)(moby + 0xF8));
                    ball_damage_pushed((u8 *)moby, (u8 *)moby + 0x10, 0x10000, 0, 1, 0, 1.5f, 20.0f, full);
                    moby_set_state((s32)moby, 4, -1);
                }
            }
        }
        break;
    case 4:
        teleport_ring_effect(moby);
        hero_alpha_step(-1);
        teleport_hero_sparks(moby, &teleport_spark_colors);
        *(u16 *)(moby + 0x34) &= 0xFFBE;
        *(u16 *)(moby + 0x34) |= *(u16 *)(*(char **)(moby + 0x24) + 0x44) & 0x1000;
        *(s32 *)(moby + 0x98) = *(s32 *)(*(char **)(moby + 0x24) + 0x10);
        if (hero_move_to_status() == 2) {
            hero_change_state(0x74, 1);
            moby_set_state((s32)moby, 5, -1);
        }
        break;
    case 5: {
        char *ratchet_moby;
        *(u16 *)(moby + 0x34) &= 0xFFBE;
        *(u16 *)(moby + 0x34) |= *(u16 *)(*(char **)(moby + 0x24) + 0x44) & 0x1000;
        *(s32 *)(moby + 0x98) = *(s32 *)(*(char **)(moby + 0x24) + 0x10);
        ratchet_moby = hero_003A2398.cur;
        if ((u8)ratchet_moby[0x23] >= 0xD) {
            hero_alpha_step(-1);
            teleport_hero_sparks(moby, &teleport_spark_colors);
            teleport_ring_effect(moby);
        } else {
            char *exit_moby;
            *((u8 *)&hero_003A2398 + 0x25E5) = 1;
            exit_moby = (char *)moby_array + (*(s32 *)pvars << 8);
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
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003A2790;
typedef struct { u8 pad[0x68]; f32 *p68; } S_003A2790;
typedef struct { u8 pad[0xE0]; V4_003A2790 v; } A_003A2790;
typedef struct { u8 pad0[0x25C0]; void *q; } H_003A2790;
typedef struct { u8 pad[0xD4]; u8 *p; } G_003A2790;
extern H_003A2790 hero_003A2790;
extern G_003A2790 phoenix_particle_textures;
extern u8 hero_volume_table_003A2790[];
__asm__(".extern D_001A4BE0_003A2790, 16");
__asm__(".extern D_L03_0021F298_003A2790, 16");
__asm__(".extern D_L03_002A1420_003A2790, 16");
void moby_random_volume_point(f32, void *, void *, void *, s32);
void vec_set_length(V4_003A2790 *, V4_003A2790 *, f32);
f32 rand_range_signed(f32, f32);
f32 rand_range(f32, f32);
s32 rand_int(s32, s32);
u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* Emits 24 rising sparks in two colors from random points on the hero's body; the strength at
   pvars+0x10 ramps up to 1. */
void teleport_hero_sparks(void *moby_ptr, void *colors_ptr) {
    A_003A2790 *moby = moby_ptr;
    s32 *colors = colors_ptr;
    char point[0x10];
    V4_003A2790 velocity;
    f32 *pvars = *(f32 **)((u8 *)moby + 0x68);
    s32 i;
    for (i = 0; i < 24; i++) {
        s32 spin;
        f32 size;
        u8 *particle;
        moby_random_volume_point(0.0f, hero_003A2790.q, hero_volume_table_003A2790, point, 0);
        velocity = moby->v;
        vec_set_length(&velocity, &velocity, pvars[4] * 0.040000003f);
        spin = (s32)rand_range_signed(2.0f, 5.0f);
        size = rand_range(0.05f, 0.1f);
        particle = particle_spawn_sprite(point, &velocity, (s32)((f32)((rand_int(20, 25) * 5 + 2) / 6) * pvars[4]), colors[0], spin, 0x7F, 0x7F, size * 210000.0f, 2100.0f, -0.0012f, 1);
        spin = -(spin * 2);
        particle = particle_spawn_sprite(point, &velocity, (s32)((f32)((rand_int(20, 25) * 5 + 2) / 6) * pvars[4]), colors[1], spin, 0x30, 0x30, (size *= 4.0f) * 210000.0f, 4200.0f, -0.0012f, 0);
        if (particle) particle[2] = *phoenix_particle_textures.p;
    }
    pvars[4] = pvars[4] + 0.035000004f;
    if (pvars[4] > 1.0f) pvars[4] = 1.0f;
}
/* localdecomp:end func_L03_003A2790 */
