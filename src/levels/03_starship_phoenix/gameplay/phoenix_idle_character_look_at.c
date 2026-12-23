#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/variants/levels/03_starship_phoenix/gameplay/phoenix_idle_character_look_at.h"
#include "vu0.h"

/* localdecomp:start func_L03_003B8570 */
typedef struct PhoenixIdleCharacterMoby {
    char p0[0x20]; u8 mode; char p1[0x10]; u8 f31; char p2[2]; u16 flags; char p3[0xD]; u8 f43;
    char p4[0x1C]; u8 f60; char p5[7]; struct PhoenixIdleCharacterVars *t;
} PhoenixIdleCharacterMoby;
typedef struct PhoenixIdleCharacterVars { char p[0x11C]; s32 a; char b[1]; } PhoenixIdleCharacterVars;
extern s32 D_00142C5C[];
extern s32 game_mode_current;
__asm__(".extern D_L03_001D6694, 16");
__asm__(".extern D_00142C5C, 16");
extern s32 game_mode_current_sda;
__asm__(".extern D_001D6694_sda, 4");
extern void moby_anim_blend(PhoenixIdleCharacterMoby *, s32, s32, s32);
extern void moby_set_state(PhoenixIdleCharacterMoby *, s32, s32);
extern void moby_remove(PhoenixIdleCharacterMoby *);
extern s32 game_mode_in_cutscene();
extern s32 timer_tick(s32 *);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern void phoenix_idle_character_look_at(u8 *);
extern void moby_colour_pulse(f32, PhoenixIdleCharacterMoby *, char *, s32, s32);

/* Update of a character that idles, plays one of two fidget animations every 10 to 20 seconds
   and turns to look at things. In state 0 it removes itself unless a flag at D_00142C5C is set;
   it is hidden while the word at 0x1D6694 (probably the game mode) is 2. */
void phoenix_idle_character_update(PhoenixIdleCharacterMoby *moby) {
    PhoenixIdleCharacterVars *pvars = moby->t;
    s32 mode;
    if (moby->mode == 0) {
        if (D_00142C5C[0] & 0x40000000) {
            if (moby->f43 != 1) moby_anim_blend(moby, 1, 0, 8);
            moby_set_state(moby, 1, -1);
            mode = game_mode_current_sda;
        } else {
            moby_remove(moby);
            return;
        }
    } else {
        mode = game_mode_current;
    }
    if (mode == 2) {
        moby->f31 = 0;
        moby->flags |= 1;
        return;
    }
    if (game_mode_in_cutscene() == 0) {
        moby->f31 = 1;
        moby->flags &= 0xFFFE;
    }
    switch (moby->mode) {
    case 1:
        if (timer_tick(&pvars->a)) {
            s32 fidget_sequence;
            pvars->a = (s32)((rand_range(600.0f, 1200.0f) * 5.0f + 2.0f) / 6.0f);
            fidget_sequence = rand_below(3) ? 2 : 3;
            if (moby->f43 != fidget_sequence) moby_anim_blend(moby, fidget_sequence, 0, 8);
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby->f60 & 2) {
            if (moby->f43 != 1) moby_anim_blend(moby, 1, 0, 8);
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    phoenix_idle_character_look_at((u8 *)moby);
    moby_colour_pulse(0.06283186f, moby, pvars->b, 0x80A0A0A0, 0x80404040);
}
/* localdecomp:end func_L03_003B8570 */

/* localdecomp:start func_L03_003B8770 */
typedef int u128_t __attribute__((mode(TI)));
extern u8 hero[];
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 vec_length(void *);
extern s32 timer_tick(s32 *);
extern f32 rand_range(f32, f32);
extern f32 angle_add(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 vec_length_xy(void *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* Drives the character's two look-at joint layers (pvars and pvars+0x80). In state 1 it watches
   the hero when he is within 8 units in front of it and has moved in the last 100 ticks;
   otherwise it looks at random points it picks every few seconds. The turn is split 60/40
   between the layers and limited to 90 degrees of yaw and 30 of pitch. */
void phoenix_idle_character_look_at(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 has_target = 0;
    f32 gain = 0.02f;
    f32 damping = 0.3f;
    f32 look_target[4];
    f32 eye_position[4];
    f32 to_target[4];
    u8 *ratchet;
    f32 hero_angle;
    f32 yaw;
    f32 pitch;
    f32 random_yaw;
    f32 random_pitch;
    if (moby[0x20] == 1) {
        has_target = 1;
        if (vec_distance_xy(moby + 0x10, hero + 0x80) < 8.0f) {
            ratchet = hero;
            hero_angle = fast_atan2(*(f32 *)(ratchet + 0xE0) - *(f32 *)(moby + 0x10), *(f32 *)(ratchet + 0xE4) - *(f32 *)(moby + 0x14));
            if (angle_between(*(f32 *)(moby + 0xF8), hero_angle) < 1.5707964f) {
                if (vec_length(hero + 0x110) > 0.01f) {
                    *(s32 *)(pvars + 0x114) = 100;
                } else {
                    timer_tick((s32 *)(pvars + 0x114));
                }
                goto timer;
            }
        }
        if (*(s32 *)(pvars + 0x114) != 0) {
            *(s32 *)(pvars + 0x114) = 0;
            *(u128_t *)(pvars + 0x100) = *(u128_t *)(hero + 0xE0);
        }
    timer:
        if (timer_tick((s32 *)(pvars + 0x118))) {
            *(s32 *)(pvars + 0x118) = (s32)((rand_range(180.0f, 300.0f) * 5.0f + 2.0f) / 6.0f);
            random_yaw = angle_add(*(f32 *)(moby + 0xF8), rand_range(-90.0f, 90.0f) * 0.017453292f);
            random_pitch = rand_range(0.0f, 30.0f) * 0.017453292f;
            dir_from_angles(pvars + 0x100, 6.0f, random_yaw, random_pitch);
            vec_add_ab(pvars + 0x100, pvars + 0x100, moby + 0x10);
        }
        if (*(s32 *)(pvars + 0x114) != 0) {
            gain = 0.04f;
            damping = 0.3f;
            *(u128_t *)look_target = *(u128_t *)(hero + 0xE0);
        } else {
            *(u128_t *)look_target = *(u128_t *)(pvars + 0x100);
        }
    }
    if (has_target) {
        *(u128_t *)eye_position = *(u128_t *)(moby + 0x10);
        eye_position[2] += 2.0f;
        vec_sub_ab(to_target, look_target, eye_position);
        yaw = angle_sub(fast_atan2(to_target[0], to_target[1]), *(f32 *)(moby + 0xF8));
        pitch = -fast_atan2(vec_length_xy(to_target), to_target[2]);
        if (yaw > 1.5707964f) yaw = 1.5707964f;
        else if (yaw < -1.5707964f) yaw = -1.5707964f;
        if (pitch > 0.5235988f) pitch = 0.5235988f;
        else if (pitch < -0.5235988f) pitch = -0.5235988f;
        *(f32 *)(pvars + 0x64) = pitch;
        *(f32 *)(pvars + 0x68) = yaw * 0.6f;
        *(f32 *)(pvars + 0xE8) = yaw * 0.4f;
    }
    joint_layer_drive(moby, pvars, 0, gain * 1.44f, damping * 1.44f);
    joint_layer_drive(moby, pvars + 0x80, 1, gain * 1.44f, damping * 1.44f);
}
/* localdecomp:end func_L03_003B8770 */
