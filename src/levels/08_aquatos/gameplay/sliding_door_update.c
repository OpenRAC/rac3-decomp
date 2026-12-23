#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L08_003C7660 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3C7660;
extern u8 sound_slots_base[];
extern void vec_scale(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void sprite_jet_emit(void *, void *, void *);
extern s32 timer_tick(void *);
extern void sound_stop(s32);

/* Updates a timed emitter: in state 1 it throws spinning sprites along the reverse of its +0xD0
   axis until its timer of 90 to 170 sixtieths of a second runs out. */
void sprite_jet_timed_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    V4_3C7660 origin;
    s32 slot;
    u8 *sound;

    switch (moby[0x20]) {
    case 0:
        *(f32 *)(pvars + 0x14) = *(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
        vec_scale(pvars, moby + 0xD0, -1.0f);
        *(s32 *)(pvars + 0x10) = (rand_int(0x5A, 0xAA) * 5 + 2) / 6;
        moby_set_state(moby, 1, -1);
        break;
    case 1: {
        s32 i = *(s32 *)(pvars + 0x18);
        if (i == -1 || (sound = sound_slots_base + (i << 7), *(void **)(sound + 0xDC) != moby) || sound[0xD0] == 0) {
            *(s32 *)(pvars + 0x18) = moby_play_sound(0, 4, moby);
        }
        vec_scale(&origin, moby + 0xD0, *(f32 *)(pvars + 0x14) * -0.75199997f);
        vec_add_ba(&origin, moby + 0x10, &origin);
        sprite_jet_emit(moby, &origin, pvars);
        if (timer_tick(pvars + 0x10) != 0) {
            moby_set_state(moby, 2, -1);
        }
    }
    /* State 1 falls through to here, so the sound it has just found or started is stopped in the
       same frame. */
    case 2:
        slot = *(s32 *)(pvars + 0x18);
        if (slot != -1) {
            sound = sound_slots_base + (slot << 7);
            if (*(void **)(sound + 0xDC) == moby && sound[0xD0] != 0) {
                sound_stop(slot);
            }
        }
        *(s32 *)(pvars + 0x18) = -1;
        break;
    }
    moby[0xA8] = 0xFF;
}
/* localdecomp:end func_L08_003C7660 */

/* localdecomp:start func_L08_003C7828 */
#include "vu0.h"
#include "structs/hero.h"

typedef struct {
    u8 pad_0[0x68];
    s32 s68;
    u8 pad_6C[0x774 - 0x6C];
    s32 s774;
} G_003C7828;

typedef struct {
    u8 pad_0[0xBF4];
    u16 hBF4;
    u8 pad_BF6[0xC0C - 0xBF6];
    u16 hC0C;
    u8 pad_C0E[0xC18 - 0xC0E];
    u16 hC18;
    u8 pad_C1A[0xC24 - 0xC1A];
    u16 hC24;
    u8 pad_C26[0xD20 - 0xC26];
    u16 hD20;
} HelpSlotShownCounts;

extern struct Hero hero;
extern G_003C7828 D_L08_00242140;
extern HelpSlotShownCounts help_slots;
extern u8 *hero_pad;
__asm__(".extern D_001D52FC, 16");
extern f32 help_terminal_hero_facing_dot;
extern f32 help_terminal_hero_side_dot;
__asm__(".extern D_L08_001E1748, 4");
__asm__(".extern D_L08_001E174C, 4");

extern void mat3_from_euler_vu0(void *, void *);
extern s32 timer_tick(void *);
extern s32 points_within_radius(f32, void *, void *);
extern f32 vec3_dot(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern s32 game_mode_push(s32, s32, s32, s32, u8 *);
extern void moby_set_state(void *, s32, s32);
extern s32 help_show(s32, s32);

/* Updates a terminal the hero can use from one side: it shows a prompt, opens a screen on the
   button press and then, while waiting, shows the first help message not yet seen. */
void aquatos_help_terminal_update(u8 *moby) {
    s32 *pvars = *(s32 **)(moby + 0x68);
    f32 side;
    vu0_v4 to_hero;

    switch (moby[0x20]) {
    case 0:
        *(s32 *)(moby + 0xF8) = 0;
        mat3_from_euler_vu0(moby + 0xC0, moby + 0xF0);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (timer_tick(pvars) == 0)
            break;
        if (points_within_radius(4.0f, &hero.pos, moby + 0x10) == 0)
            break;
        help_terminal_hero_facing_dot = vec3_dot(moby + 0xD0, (u8 *)hero.body_moby + 0xC0);
        vec_sub_ab(&to_hero, &hero.pos, moby + 0x10);
        vec_set_length(&to_hero, &to_hero, 1.0f);
        side = vec3_dot(moby + 0xD0, &to_hero);
        help_terminal_hero_side_dot = side;
        if (hero.body_kind != 0)
            break;
        if (hero.guise_timer != 0)
            break;
        if (help_terminal_hero_facing_dot > 0.25f && side < -0.25f) {
            if (*(s32 *)((u8 *)&hero + 0x360) != 0) {
                message_slot_show(0, 1, 0x856, 1, 0, 0, 0);
                if (*(s32 *)(hero_pad + 0x1A4) & 0x10) {
                    game_mode_push(5, 1, 6, 0, 0);
                    pvars[0] = 0x19;
                    moby_set_state(moby, 2, -1);
                }
            }
        }
        break;
    case 2:
        if (D_L08_00242140.s68 >= 0 && D_L08_00242140.s774 != 0) {
            if (help_slots.hBF4 == 0) {
                if (help_show(0x13CB, 0xFF) != 0)
                    pvars[1] = 1;
            } else if (help_slots.hD20 == 0) {
                if (help_show(0x149F, 0x118) != 0)
                    pvars[1] = 1;
            } else if (help_slots.hC0C == 0) {
                if (help_show(0x13CD, 0x101) != 0)
                    pvars[1] = 1;
            } else if (help_slots.hC18 == 0) {
                if (help_show(0x13CE, 0x102) != 0)
                    pvars[1] = 1;
            } else if (help_slots.hC24 == 0) {
                if (help_show(0x13CF, 0x103) != 0)
                    pvars[1] = 1;
            }
        }
        if (timer_tick(pvars) != 0 || pvars[1] != 0)
            moby_set_state(moby, 1, -1);
        break;
    }
}
/* localdecomp:end func_L08_003C7828 */

/* localdecomp:start func_L08_003C7AC0 */
#include "vu0.h"
typedef struct {
    u8 p0[0x10]; vu0_v4 pos; u8 b20; u8 b21; u8 p22[0x74]; u16 h96; u8 p98[0x24]; u8 bBC; u8 pBD[3];
    vu0_v4 vC0; u8 pD0[0x10]; vu0_v4 vE0;
} SlidingDoorMoby;
extern u8 hero_position[];
extern s32 moby_play_sound(s32, s32, void *);
extern void alert_group_e81e0(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_set_triggered(void *, s32);
extern f32 vec_distance_xy(void *, void *);
extern void vec_set_length(void *, void *, f32);

/* Opens a sliding door: it waits for its group's signal (byte +0xBC), or for the hero to come
   within 7 units when it has no group, then slides for 30 frames. */
void sliding_door_update(SlidingDoorMoby *moby) {
    vu0_v4 lift;
    vu0_v4 slide;

    if (moby->b20 == 0) {
        if (moby->b21 != 0xFF) {
            if (moby->bBC != 0) {
                if (moby->bBC != 2) {
                    moby_play_sound(0, 0, moby);
                    alert_group_e81e0(moby->b21, 2);
                }
                moby_set_state(moby, 1, -1);
                moby_set_triggered(moby, 1);
            }
        } else if (vec_distance_xy(&moby->pos, hero_position) < 7.0f) {
            moby_play_sound(0, 0, moby);
            moby_set_state(moby, 1, -1);
            moby_set_triggered(moby, 1);
        }
    }
    if (moby->b20 == 1) {
        moby->h96++;
        vec_set_length(&lift, &moby->vE0, 0.070000008f);
        vec_set_length(&slide, &moby->vC0, -0.070000008f);
        vec_add_ab(&moby->pos, &moby->pos, &lift);
        vec_add_ab(&moby->pos, &moby->pos, &slide);
        if (moby->h96 > 30) {
            moby_set_state(moby, 2, -1);
        }
    }
}
/* localdecomp:end func_L08_003C7AC0 */
