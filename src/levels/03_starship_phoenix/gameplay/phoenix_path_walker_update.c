#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L03_003CF7B0 */
extern u8 item_owned_1e_us[];
extern s32 game_mode_current_splitters;
extern s32 hero_state[];
extern u8 hero_position[];
extern void moby_remove(void *);
extern void phoenix_path_walker_init(u8 *);
extern void phoenix_path_walker_take_hit(u8 *);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 moby_state_entered(void *);
extern void walker_set_spline_index(void *, s32, s32, s32);
extern s32 timer_tick(void *);
extern s32 points_within_radius(f32, void *, void *);
extern f32 vec3_dot(void *, void *);
extern void walker_follow_spline_index(void *, s32);
extern f32 fast_atan2(f32, f32);
extern void walker_turn_towards(void *, f32);
extern void func_L01_00451E78(void *, s32, f32);
extern void skill_point_award(s32);
extern void moby_hit_flash_start_front(void *, void *);
extern void walker_step_in_place(void *);
/* Update of a character that walks a path (removed unless the flag at `item_owned_1e_us` is set). State
   1 walks, turning back and pausing when the hero is within 5 units ahead; state 2 is the
   reaction to being hit, with a color flash. It is hidden while the word at 0x1D6694 is 2 or the
   hero is in state 0x65. */
void phoenix_path_walker_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 state;
    f32 to_hero[4];
    s32 direction;
    if (item_owned_1e_us[0] == 0) {
        moby_remove(moby);
        return;
    }
    if (game_mode_current_splitters == 2 || hero_state[0] == 0x65) {
        moby[0x31] = 0;
        *(u16 *)(moby + 0x34) |= 1;
    } else {
        moby[0x31] = 1;
        *(u16 *)(moby + 0x34) &= ~1;
    }
    state = moby[0x20];
    switch (state) {
    case 0:
        phoenix_path_walker_init(moby);
        moby_set_state(moby, 1, -1);
        if (moby[0x43] != 2) {
            moby_anim_blend(moby, 2, 0, 10);
        }
        break;
    case 1:
        if (moby_state_entered(moby) != 0) {
            walker_set_spline_index(moby, *(s32 *)(pvars + 0x2A0), 1, -1);
        }
        if (timer_tick(pvars + 0x2C8) != 0) {
            if (points_within_radius(5.0f, moby + 0x10, hero_position) != 0) {
                vec_sub_ba(to_hero, hero_position, moby + 0x10);
                if (vec3_dot(to_hero, pvars + 0xD0) > 0.0f) {
                    direction = -*(s32 *)(pvars + 0x2CC);
                    *(s32 *)(pvars + 0x2CC) = direction;
                    walker_set_spline_index(moby, *(s32 *)(pvars + 0x2A0), (direction == 1) ? 1 : -1, -1);
                }
                *(s32 *)(pvars + 0x2C8) = 0x53;
            }
        }
        if (*(s32 *)(pvars + 0x2C8) != 0) {
            if (moby[0x43] != 0) {
                moby_anim_blend(moby, 0, 0, 10);
            }
        } else {
            if (moby[0x43] != 2) {
                moby_anim_blend(moby, 2, 0, 10);
            }
        }
        walker_follow_spline_index(moby, *(s32 *)(pvars + 0x2A0));
        walker_turn_towards(moby, fast_atan2(*(f32 *)(pvars + 0xD0), *(f32 *)(pvars + 0xD4)));
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            moby[0xBC] = 0;
            *(s32 *)(pvars + 0x2D0) = (*(s32 *)(pvars + 0x2D4) != 0) ? 0xFA : 0x7D;
            if (moby[0x43] != 3) {
                moby_anim_blend(moby, 3, 0, 10);
            }
            *(s32 *)(pvars + 0x2D8) = *(s32 *)(pvars + 0x2D8) + 1;
            if (*(s32 *)(pvars + 0x2D8) < 6) {
                func_L01_00451E78(moby, 1, 0.0f);
            }
            if (*(s32 *)(pvars + 0x2D4) != 0) {
                skill_point_award(5);
            }
            pvars[0x297] = 0xFF;
            moby_hit_flash_start_front(moby, pvars + 0x290);
        }
        if (moby[0x60] & 2) {
            if (moby[0xBC] == 0 && *(s32 *)(pvars + 0x2D4) != 0) {
                moby[0xBC] = 1;
                if (moby[0x43] != 1) {
                    moby_anim_blend(moby, 1, 0, 10);
                }
            } else {
                moby_set_state(moby, 1, -1);
            }
        }
        walker_step_in_place(moby);
        break;
    }
    phoenix_path_walker_take_hit(moby);
}
/* localdecomp:end func_L03_003CF7B0 */

/* localdecomp:start func_L03_003CFAE8 */
extern s32 timer_tick(void *);
extern void *damage_queue_get(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_colour_pulse_update(void *, void *);
extern s32 hero_state[];

/* Takes a pending hit on the walking character once its hit cooldown at pvars+0x2D0 has run out,
   noting at pvars+0x2D4 whether it came from class 0x47 with the hero not in state 0x15, and
   switches to state 2. Also runs its color pulse. */
void phoenix_path_walker_take_hit(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    void *hit;

    if (timer_tick(pvars + 0x2D0) != 0) {
        s32 from_class_47;
        hit = damage_queue_get(moby, 0x10000, 0);
        from_class_47 = 0;
        if (hit != 0) {
            void *attacker = *(void **)((u8 *)hit + 0x20);
            if (attacker != 0 && *(s16 *)((u8 *)attacker + 0xAA) == 0x47) {
                from_class_47 = hero_state[0] != 0x15;
            }
        }
        *(s32 *)(pvars + 0x2D4) = from_class_47;
        if (hit != 0) {
            moby_set_state(moby, 2, -1);
        }
    }
    *(u8 *)(moby + 0xA8) = 0xFF;
    moby_colour_pulse_update(moby, pvars + 0x290);
}
/* localdecomp:end func_L03_003CFAE8 */

/* localdecomp:start func_L03_003CFB90 */
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void func_L01_00477ED0(void *);

/* Sets up the walking character: its walker block's flags and tuning values, speed and turn
   limits, a path direction of 1, and func_L01_00477ED0 on the two words at pvars+0x2A0. */
void phoenix_path_walker_init(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    void **p;
    s32 i;

    *(s32 *)(pvars + 0x68) |= 0x90;
    *(f32 *)(pvars + 0x30) = 0.3f;
    *(f32 *)(pvars + 0x38) = 0.8f;
    *(f32 *)(pvars + 0x34) = 0.3f;
    *(f32 *)(pvars + 0x64) = 0.2f;
    *(f32 *)(pvars + 0x3C) = 0.8f;
    *(f32 *)(pvars + 0x40) = 1.4835298f;
    *(f32 *)(pvars + 0x60) = 0.08726646f;
    *(f32 *)(pvars + 0x5C) = 0.00392f;
    walker_set_params(moby, 0.051200002f, 0.16000001f, 0.015079645f, 0.33510324f);
    *(s32 *)(pvars + 0x2CC) = 1;
    p = (void **)(pvars + 0x2A0);
    i = 1;
    do {
        i--;
        func_L01_00477ED0(*p);
        p++;
    } while (i >= 0);
}
/* localdecomp:end func_L03_003CFB90 */
