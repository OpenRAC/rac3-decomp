#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/challenge_terminal_update.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L01_003B1F50 */


extern u8 *moby_array;
__asm__(".extern D_L01_001E001C_3B1F50, 4");
extern f32 screen_fade_level;
__asm__(".extern D_L01_001DF950, 16");
extern struct Hero hero;
/* Returns the address of the hero's data block. */
static __inline__ u8 *hero_base(void) {
    return ((u8 *)&hero);
}

extern void challenge_terminal_init(void *, void *);
extern void challenge_start(void *, void *);
extern void challenge_terminal_show_help(void *, void *);
extern s32 timer_tick(void *);
extern ChallengeTerminalInterface *class_vtable_get_kind0(s32, s32);
extern s32 mission_data_value_get(void);
extern void moby_set_triggered(void *, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 game_mode_in_cutscene(void);
extern s32 moby_state_entered(void *);
extern s32 hero_move_to_status(void);

/* Update of a challenge terminal: runs the confirmation, loading and fade states that lead into
   the challenge, using the class 0x19E1 interface, and drives the screen fade from a frame
   timer. */
void challenge_terminal_update(struct Moby *moby) {
    ChallengeTerminalVars *vars;
    ChallengeTerminalInterface *iface;
    s32 scene_id;
    struct Moby *linked_moby;

    vars = moby->pvar;
    if (moby->state == 0) {
        challenge_terminal_init(moby, vars);
    }
    switch (moby->state) {
    case 1:
        moby->mode_flags |= 2;
        break;
    case 2:
        if (vars->unk_64 != 0) {
            if (timer_tick(&vars->unk_64)) {
                screen_fade_level = 0.0f;
            } else {
                screen_fade_level = (f32)vars->unk_64 / 17.0f * 1.1f;
            }
        }
        iface = class_vtable_get_kind0(0x19E1, 0x6C);
        if (!iface->unk_38()) {
            return;
        }
        if (!mission_data_value_get() && vars->unk_3C != -1) {
            linked_moby = moby_array + (vars->unk_3C << 8);
            linked_moby->update_dist = 0xFF;
            linked_moby->mode_flags &= 0xFFFD;
            moby_set_triggered(linked_moby, 1);
            moby_set_state(moby, 4, -1);
            screen_fade_level = 2.0f;
            break;
        }
        scene_id = -2;
        if (vars->unk_30 != 0) {
            scene_id = -3;
            if (vars->unk_50 == 0) {
                scene_id = vars->scene_id;
            }
        }
        if (scene_id == -3 || iface->unk_30(scene_id)) {
            challenge_start(moby, vars);
            return;
        }
        if (iface->unk_3C(scene_id)) {
            screen_fade_level = 2.0f;
            vars->unk_64 = 0x11;
            moby_set_state(moby, 3, -1);
            return;
        }
        challenge_start(moby, vars);
        return;
    case 3:
        if (vars->unk_64 != 0) {
            if (timer_tick(&vars->unk_64)) {
                screen_fade_level = 0.0f;
            } else {
                screen_fade_level = (f32)vars->unk_64 / 17.0f * 1.1f;
            }
        }
        if (class_vtable_get_kind0(0x19E1, 0x6C)->unk_40()) {
            screen_fade_level = 2.0f;
            challenge_start(moby, vars);
            return;
        }
        break;
    case 4:
        if (game_mode_in_cutscene()) {
            return;
        }
        screen_fade_level = 2.0f;
        if (mission_data_value_get()) {
            scene_id = -2;
            if (vars->unk_30 != 0) {
                scene_id = -3;
                if (vars->unk_50 == 0) {
                    scene_id = vars->scene_id;
                }
            }
            iface = class_vtable_get_kind0(0x19E1, 0x6C);
            if (!iface->unk_30(scene_id)) {
                if (iface->unk_34()) {
                    vars->unk_64 = 0x11;
                    moby_set_state(moby, 2, -1);
                    return;
                }
            }
        }
        challenge_start(moby, vars);
        return;
    case 5:
        if (moby_state_entered(moby)) {
            vars->unk_64 = 0x11;
        }
        iface = class_vtable_get_kind0(0x19E1, 0x6C);
        if (((struct Hero *)hero_base())->state != 0xB0 && iface->unk_1C() && !hero_move_to_status()) {
            iface->unk_2C(0, -100.0f);
        }
        if (timer_tick(&vars->unk_64)) {
            screen_fade_level = 0.0f;
            if (*(s32 *)&((struct Hero *)hero_base())->state != 0xB0 && iface->unk_1C()) {
                moby_set_state(moby, 6, -1);
            } else {
                moby_set_state(moby, 9, -1);
            }
            return;
        }
        screen_fade_level = (f32)vars->unk_64 / 17.0f * 1.1f;
        break;
    case 6:
        if (moby_state_entered(moby)) {
            vars->unk_64 = 0x32;
        }
        if (!hero_move_to_status()) {
            class_vtable_get_kind0(0x19E1, 0x6C)->unk_2C(0, -100.0f);
        }
        if (timer_tick(&vars->unk_64)) {
            class_vtable_get_kind0(0x19E1, 0x6C)->unk_2C(0, vars->unk_2C);
            moby_set_state(moby, 9, -1);
            return;
        }
        break;
    case 7:
        if (moby_state_entered(moby)) {
            vars->unk_64 = 0x11;
        }
        if (vars->unk_10 == -1) {
            iface = class_vtable_get_kind0(0x19E1, 0x6C);
            if (iface->unk_1C() && !hero_move_to_status()) {
                iface->unk_2C(0, -100.0f);
            }
        }
        if (timer_tick(&vars->unk_64)) {
            screen_fade_level = 0.0f;
            iface = class_vtable_get_kind0(0x19E1, 0x6C);
            if (vars->unk_10 == -1 && iface->unk_1C()) {
                moby_set_state(moby, 8, -1);
            } else {
                moby_set_state(moby, 9, -1);
            }
            challenge_terminal_show_help(moby, vars);
            return;
        }
        screen_fade_level = (f32)vars->unk_64 / 17.0f * 1.1f;
        break;
    case 8:
        if (moby_state_entered(moby)) {
            vars->unk_64 = 0x32;
        }
        if (!hero_move_to_status()) {
            class_vtable_get_kind0(0x19E1, 0x6C)->unk_2C(0, -100.0f);
        }
        if (!timer_tick(&vars->unk_64)) {
            return;
        }
        if (vars->unk_30 == 0 || vars->unk_2C != 0.0f) {
            class_vtable_get_kind0(0x19E1, 0x6C)->unk_2C(0, vars->unk_2C);
        }
        moby_set_state(moby, 9, -1);
        return;
    case 11:
        if (moby_state_entered(moby)) {
            vars->unk_64 = 0x11;
        }
        iface = class_vtable_get_kind0(0x19E1, 0x6C);
        if (((struct Hero *)hero_base())->state != 0xB0 && iface->unk_1C() && !hero_move_to_status()) {
            iface->unk_2C(0, -100.0f);
        }
        if (timer_tick(&vars->unk_64)) {
            screen_fade_level = 0.0f;
            if (*(s32 *)&((struct Hero *)hero_base())->state != 0xB0 && iface->unk_1C()) {
                moby_set_state(moby, 0xC, -1);
            } else {
                moby_set_state(moby, 0xA, -1);
            }
            return;
        }
        screen_fade_level = (f32)vars->unk_64 / 17.0f * 1.1f;
        break;
    case 12:
        if (moby_state_entered(moby)) {
            vars->unk_64 = 0x32;
        }
        if (!hero_move_to_status()) {
            class_vtable_get_kind0(0x19E1, 0x6C)->unk_2C(0, -100.0f);
        }
        if (timer_tick(&vars->unk_64)) {
            class_vtable_get_kind0(0x19E1, 0x6C)->unk_2C(&hero, vars->unk_2C);
            moby_set_state(moby, 0xA, -1);
            return;
        }
        break;
    }
}
/* localdecomp:end func_L01_003B1F50 */
