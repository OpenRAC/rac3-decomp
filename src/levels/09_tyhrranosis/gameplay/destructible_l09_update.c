#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L09_003D9E60 */
extern void destructible_take_damage(u8 *);
extern s32 challenge_mode_active(void);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern void mat3_from_euler_vu0(void *, void *);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern void vec_set_length(void *, void *, f32);
extern void objectives_refresh_all(void);
extern void objective_count_add(void *);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 moby_debris_throw(void *, s32, void *, s32, s32, f32, f32, f32, f32, s32, f32, f32, s32, s32, f32);
extern void moby_killed(void *, s32, s32);
extern void turret_trigger_destruction(void *, s32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_remove(void *);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);
extern u8 *moby_array;
extern f32 destructible_challenge_health_scale_tyhrranosis __attribute__((section(".data")));
extern u8 story_flags[];
extern s32 zero_vector[2];

/* Update for a destructible object with health in its pvars (scaled up in challenge mode). While
   drawn it wobbles with a squash and stretch; when destroyed it awards a flag, notifies linked
   mobys, explodes and removes itself. */
void destructible_l09_update(u8 *moby) {
    u8 *pvars;
    u8 *linked;
    destructible_take_damage(moby);
    *(u16 *)(moby + 0x34) &= ~0x100;
    pvars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0: {
        u16 health;
        *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        *(s16 *)(pvars + 0x8A) = *(s16 *)(pvars + 0x88);
        if (challenge_mode_active() != 0) {
            *(s16 *)(pvars + 0x8A) = *(s16 *)(pvars + 0x8A) * (s32)destructible_challenge_health_scale_tyhrranosis;
        }
        health = *(u16 *)(pvars + 0x8A);
        pvars[0x38] = 1;
        pvars[0x39] = 0;
        pvars[0x3F] = 0;
        pvars[0x64] = 0;
        *(f32 *)(pvars + 0x40) = 0.5f;
        pvars[0x3E] = 3;
        *(f32 *)(pvars + 0x30) = (f32)(s16)health;
        pvars[0x58] = 0x14;
        pvars[0x5A] = 0xE;
        *(u16 *)(pvars + 0x34) = health;
        moby_set_state(moby, 1, -1);
        break;
    }
    case 1:
        if (moby_state_entered(moby) != 0) {
            break;
        }
        if (moby[0x31] != 0) {
            f32 f;
            f32 stretch;
            *(u16 *)(moby + 0x34) |= 0x100;
            mat3_from_euler_vu0(moby + 0xC0, moby + 0xF0);
            f = angle_add(*(f32 *)(pvars + 0x94), *(f32 *)(pvars + 0x98));
            *(f32 *)(pvars + 0x94) = f;
            *(f32 *)(pvars + 0x98) = (*(f32 *)(pvars + 0x98) - 0.13962635f) * 0.97600001f + 0.13962635f;
            stretch = fast_sin(f) * 0.02f + 0.99f;
            vec_set_length(moby + 0xC0, moby + 0xC0, stretch);
            vec_set_length(moby + 0xD0, moby + 0xD0, stretch);
            vec_set_length(moby + 0xE0, moby + 0xE0, 1.0f / (stretch * stretch));
        }
        if (*(s32 *)(pvars + 0x80) != -1) {
            linked = moby_array + (*(s32 *)(pvars + 0x80) << 8);
            if (*(s16 *)(linked + 0xAA) == 0x1A77) {
                *(s32 *)(*(u8 **)(linked + 0x68) + 0xC) = 0;
            }
        }
        break;
    case 2: {
        s16 award_index = *(s16 *)(pvars + 0x8E);
        if (award_index < 2) {
            s32 i = award_index + 0x1A;
            if (story_flags[i] == 0) {
                story_flags[i] = 1;
                objectives_refresh_all();
            }
        }
        if (*(s32 *)(pvars + 0x84) != -1) {
            u8 *linked_other = moby_array + (*(s32 *)(pvars + 0x84) << 8);
            if (*(s16 *)(linked_other + 0xAA) == 0xC2B) {
                objective_count_add(linked_other);
            }
        }
        moby_play_sound(0, 0, moby);
        moby_debris_throw(moby, 0x1FFF, zero_vector, 2, 3, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 1.0f);
        moby_killed(moby, 0, 3);
        if (*(s32 *)(pvars + 0x80) != -1) {
            s16 linked_class;
            linked = moby_array + (*(s32 *)(pvars + 0x80) << 8);
            linked_class = *(s16 *)(linked + 0xAA);
            if (linked_class == 0x1A77) {
                *(s32 *)(*(u8 **)(linked + 0x68) + 0xC) = 1;
            } else if (linked_class == 0x1A19) {
                turret_trigger_destruction(linked, *(s16 *)(pvars + 0x8E) + 0x1A);
            }
        }
        explosion_spawn(moby + 0x10, 0, 0x19, 0x14, 0x14, 0x14, 0x14, 0, 1.25f, 0.0f, 0.0f, 2.0f,
            0, 1, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
            0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        moby_remove(moby);
        return;
    }
    }
    if (moby[0x31] != 0) {
        moby_colour_pulse(moby, pvars + 0x90, 0x8A909090, 0x8A303030, 0.12566371f);
    }
}
/* localdecomp:end func_L09_003D9E60 */

/* localdecomp:start func_L09_003DA2A8 */
extern f32 hero_position[];
extern void moby_colour_pulse_update(void *, void *);
extern s32 timer_tick_short(void *);
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_hit_flash_start_front(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
/* Takes a pending hit on the destructible: ignores attackers of class 0xABC and 0x1A17 and hits
   while the object is 10 units or more above the hero, subtracts the damage, flashes it and
   moves it to state 2 when health runs out. */
void destructible_take_damage(u8 *moby) {
    u8 *pvars;
    u8 *hit;
    u8 *attacker;
    if (moby[0x20] == 0) {
        return;
    }
    pvars = *(u8 **)(moby + 0x68);
    moby_colour_pulse_update(moby, pvars + 0x70);
    if (timer_tick_short(pvars + 0x8C) != 0 && *(f32 *)(moby + 0x18) - hero_position[2] < 10.0f) {
        hit = (u8 *)damage_queue_get(moby, 0x30000, 0);
        if (hit != 0 && (attacker = *(u8 **)(hit + 0x20)) != 0 && *(s16 *)(attacker + 0xAA) != 0xABC && *(s16 *)(attacker + 0xAA) != 0x1A17) {
            f32 damage = *(f32 *)(hit + 0x2C);
            *(s16 *)(pvars + 0x8C) = 10;
            pvars[0x77] = 0xFF;
            *(s16 *)(pvars + 0x8A) -= (s32)damage;
            moby_hit_flash_start_front(moby, pvars + 0x70);
            *(f32 *)(pvars + 0x98) = 0.31415927f;
            if (*(s16 *)(pvars + 0x8A) <= 0) {
                moby_set_state(moby, 2, -1);
            } else {
                moby_play_sound(1, 0, moby);
            }
        }
    }
    moby[0xA8] = 0xFF;
    *(f32 *)(pvars + 0x30) = (f32)*(s16 *)(pvars + 0x8A);
}
/* localdecomp:end func_L09_003DA2A8 */
