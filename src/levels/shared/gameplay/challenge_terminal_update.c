#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001df950.h"
#include "names/variants/levels/shared/gameplay/challenge_terminal_update.h"

/* localdecomp:start func_L01_003B1F50 */
typedef struct {
    u8 p0[0x1C];
    s32 (*f1C)(void);
    u8 p20[0xC];
    void (*f2C)(void *, f32);
    s32 (*f30)(s32);
    s32 (*f34)(void);
    s32 (*f38)(void);
    s32 (*f3C)(s32);
    s32 (*f40)(void);
} ChallengeTerminalInterface;

typedef struct {
    u8 p0[0x10];
    s32 w10;
    u8 p14[0x18];
    f32 f2C;
    s32 w30;
    s32 w34;
    u8 p38[4];
    s32 w3C;
    u8 p40[0x10];
    u8 b50;
    u8 p51[0x13];
    s32 w64;
} ChallengeTerminalVars;

typedef struct {
    u8 p0[0x20];
    u8 state;
    u8 p21[0x13];
    u16 h34;
    u8 p36[0x32];
    ChallengeTerminalVars *p68;
} ChallengeTerminalMoby;

extern u8 *moby_array;
__asm__(".extern D_L01_001E001C_3B1F50, 4");
extern f32 screen_fade_level;
__asm__(".extern D_L01_001DF950, 16");
extern u8 hero[];
/* Returns the address of the hero's data block. */
static __inline__ u8 *hero_base(void) {
    return hero;
}

extern void challenge_terminal_init(void *, void *);
extern void challenge_start(void *, void *);
extern void challenge_terminal_show_help(void *, void *);
extern s32 timer_tick(void *);
extern ChallengeTerminalInterface *class_vtable_get_kind0(s32, s32);
extern s32 func_L01_00327408(void);
extern void moby_set_triggered(void *, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 game_mode_in_cutscene(void);
extern s32 moby_state_entered(void *);
extern s32 hero_move_to_status(void);

/* Update of a challenge terminal: runs the confirmation, loading and fade states that lead into
   the challenge, using the class 0x19E1 interface, and drives the screen fade from a frame
   timer. */
void challenge_terminal_update(ChallengeTerminalMoby *moby) {
    ChallengeTerminalVars *vars;
    ChallengeTerminalInterface *iface;
    s32 scene_id;
    u8 *linked_moby;

    vars = moby->p68;
    if (moby->state == 0) {
        challenge_terminal_init(moby, vars);
    }
    switch (moby->state) {
    case 1:
        moby->h34 |= 2;
        break;
    case 2:
        if (vars->w64 != 0) {
            if (timer_tick(&vars->w64)) {
                screen_fade_level = 0.0f;
            } else {
                screen_fade_level = (f32)vars->w64 / 17.0f * 1.1f;
            }
        }
        iface = class_vtable_get_kind0(0x19E1, 0x6C);
        if (!iface->f38()) {
            return;
        }
        if (!func_L01_00327408() && vars->w3C != -1) {
            linked_moby = moby_array + (vars->w3C << 8);
            linked_moby[0x30] = 0xFF;
            *(u16 *)(linked_moby + 0x34) &= 0xFFFD;
            moby_set_triggered(linked_moby, 1);
            moby_set_state(moby, 4, -1);
            screen_fade_level = 2.0f;
            break;
        }
        scene_id = -2;
        if (vars->w30 != 0) {
            scene_id = -3;
            if (vars->b50 == 0) {
                scene_id = vars->w34;
            }
        }
        if (scene_id == -3 || iface->f30(scene_id)) {
            challenge_start(moby, vars);
            return;
        }
        if (iface->f3C(scene_id)) {
            screen_fade_level = 2.0f;
            vars->w64 = 0x11;
            moby_set_state(moby, 3, -1);
            return;
        }
        challenge_start(moby, vars);
        return;
    case 3:
        if (vars->w64 != 0) {
            if (timer_tick(&vars->w64)) {
                screen_fade_level = 0.0f;
            } else {
                screen_fade_level = (f32)vars->w64 / 17.0f * 1.1f;
            }
        }
        if (class_vtable_get_kind0(0x19E1, 0x6C)->f40()) {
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
        if (func_L01_00327408()) {
            scene_id = -2;
            if (vars->w30 != 0) {
                scene_id = -3;
                if (vars->b50 == 0) {
                    scene_id = vars->w34;
                }
            }
            iface = class_vtable_get_kind0(0x19E1, 0x6C);
            if (!iface->f30(scene_id)) {
                if (iface->f34()) {
                    vars->w64 = 0x11;
                    moby_set_state(moby, 2, -1);
                    return;
                }
            }
        }
        challenge_start(moby, vars);
        return;
    case 5:
        if (moby_state_entered(moby)) {
            vars->w64 = 0x11;
        }
        iface = class_vtable_get_kind0(0x19E1, 0x6C);
        if (*(s32 *)(hero_base() + 0x25C4) != 0xB0 && iface->f1C() && !hero_move_to_status()) {
            iface->f2C(0, -100.0f);
        }
        if (timer_tick(&vars->w64)) {
            screen_fade_level = 0.0f;
            if (*(s32 *)(hero_base() + 0x25C4) != 0xB0 && iface->f1C()) {
                moby_set_state(moby, 6, -1);
            } else {
                moby_set_state(moby, 9, -1);
            }
            return;
        }
        screen_fade_level = (f32)vars->w64 / 17.0f * 1.1f;
        break;
    case 6:
        if (moby_state_entered(moby)) {
            vars->w64 = 0x32;
        }
        if (!hero_move_to_status()) {
            class_vtable_get_kind0(0x19E1, 0x6C)->f2C(0, -100.0f);
        }
        if (timer_tick(&vars->w64)) {
            class_vtable_get_kind0(0x19E1, 0x6C)->f2C(0, vars->f2C);
            moby_set_state(moby, 9, -1);
            return;
        }
        break;
    case 7:
        if (moby_state_entered(moby)) {
            vars->w64 = 0x11;
        }
        if (vars->w10 == -1) {
            iface = class_vtable_get_kind0(0x19E1, 0x6C);
            if (iface->f1C() && !hero_move_to_status()) {
                iface->f2C(0, -100.0f);
            }
        }
        if (timer_tick(&vars->w64)) {
            screen_fade_level = 0.0f;
            iface = class_vtable_get_kind0(0x19E1, 0x6C);
            if (vars->w10 == -1 && iface->f1C()) {
                moby_set_state(moby, 8, -1);
            } else {
                moby_set_state(moby, 9, -1);
            }
            challenge_terminal_show_help(moby, vars);
            return;
        }
        screen_fade_level = (f32)vars->w64 / 17.0f * 1.1f;
        break;
    case 8:
        if (moby_state_entered(moby)) {
            vars->w64 = 0x32;
        }
        if (!hero_move_to_status()) {
            class_vtable_get_kind0(0x19E1, 0x6C)->f2C(0, -100.0f);
        }
        if (!timer_tick(&vars->w64)) {
            return;
        }
        if (vars->w30 == 0 || vars->f2C != 0.0f) {
            class_vtable_get_kind0(0x19E1, 0x6C)->f2C(0, vars->f2C);
        }
        moby_set_state(moby, 9, -1);
        return;
    case 11:
        if (moby_state_entered(moby)) {
            vars->w64 = 0x11;
        }
        iface = class_vtable_get_kind0(0x19E1, 0x6C);
        if (*(s32 *)(hero_base() + 0x25C4) != 0xB0 && iface->f1C() && !hero_move_to_status()) {
            iface->f2C(0, -100.0f);
        }
        if (timer_tick(&vars->w64)) {
            screen_fade_level = 0.0f;
            if (*(s32 *)(hero_base() + 0x25C4) != 0xB0 && iface->f1C()) {
                moby_set_state(moby, 0xC, -1);
            } else {
                moby_set_state(moby, 0xA, -1);
            }
            return;
        }
        screen_fade_level = (f32)vars->w64 / 17.0f * 1.1f;
        break;
    case 12:
        if (moby_state_entered(moby)) {
            vars->w64 = 0x32;
        }
        if (!hero_move_to_status()) {
            class_vtable_get_kind0(0x19E1, 0x6C)->f2C(0, -100.0f);
        }
        if (timer_tick(&vars->w64)) {
            class_vtable_get_kind0(0x19E1, 0x6C)->f2C(hero, vars->f2C);
            moby_set_state(moby, 0xA, -1);
            return;
        }
        break;
    }
}
/* localdecomp:end func_L01_003B1F50 */
