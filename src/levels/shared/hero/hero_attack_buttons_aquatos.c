#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L08_004E1388 */
/* Hero button checks for the aquatos levels (08, 27). `equipped_gun` is a two-word pair: [1] is read through the
 * symbol+4 macro load (lui form). The H.234 test's empty-looking else (k = 0, dead) is what keeps cse's path from
 * running past it into the switch, so the hero base is rebuilt before `old` as in retail. */
#define FLD(base, T, off) (((struct { u8 pad[off]; T v; } *)(base))->v)
extern char hero[];
extern u8 *hero_pad;
extern s32 equipped_gun[2];
extern s32 hero_r1_double_tap_timer;
__asm__(".extern D_L08_001DBB7C, 4");
extern u8 item_owned_1d[];
extern u8 camera_setting[];
extern u8 hero_attack_anim_table_aquatos[];

s32 pad_pressed_within(s32 mask, s32 arg1, s32 *a2, s32 a3);
s32 pad_button_for(s32 a0, s32 a1);
void hero_change_state_aquatos(s32, s32);
s32 moby_is_wrench(u8 *object);
void wrench_throw(void);
void whip_throw(void);
s32 func_L01_004EC598(void);
s32 timer_tick(void *);

#define H D_001A4BE0
#define PAD(o) FLD(D_001D52FC, s32, o)

/* Turns button presses into hero actions: wrench (item 9) and Plasma Whip (0x7F) swings, throws
   and follow-ups, an action for gun 0x1E, and a double tap of R1 for state 0x80 (probably the
   Charge Boots). Returns 1 if the hero's state restarted. */
s32 hero_attack_buttons_aquatos(void) {
    s32 wrench_press_age;
    s32 whip_press_age;
    s32 item_in_hand;
    s32 buttons;
    s32 old_state_timer;
    u8 *held_moby;
    u8 *wrench_anim;
    u8 *whip_anim;
    s32 whip_late;
    s32 whip_window;
    s32 wrench_late;
    s32 b;
    s32 wrench_window;
    s32 z;
    s32 z2;
    s32 press_window;
    f32 lim;

    if (FLD(H, u8, 0x25ED) != 0) {
        if (FLD(H, s32, 0x1228) != 9) {
            return 0;
        }
        if (FLD(H, s16, 0x368) != 1) {
            return 0;
        }
    }
    if (FLD(H, u8, 0x25E4) != 0) {
        return 0;
    }
    if (FLD(H, u8 *, 0x1200) == 0) {
        return 0;
    }
    if (FLD(H, u8, 0x121A) != 0) {
        return 0;
    }
    if (FLD(H, s32, 0x1224) != 2) {
        return 0;
    }
    item_in_hand = FLD(H, s32, 0x1228);
    buttons = FLD(H, s32, 0x1210);
    if (camera_setting[0] != 0 && (buttons & 0x20)) {
        buttons |= 8;
    }
    if (FLD(H, s32, 0x234) != 0) {
        if (buttons & 0x80) {
            buttons |= 0x20;
        }
    } else {
        press_window = 0;
    }
    old_state_timer = FLD(H, s32, 0x1B8);
    switch (item_in_hand) {
    case 9:
        if (FLD(H, u8, 0x147C) != 0) {
            break;
        }
        if (FLD(H, s16, 0x1E0) != 0) {
            break;
        }
        if ((u32)FLD(H, s32, 0x25CC) < 2 || (FLD(H, s32, 0x25CC) == 4 && FLD(H, u8, 0x46C) != 0)) {
            if (pad_pressed_within(buttons, 8, &wrench_press_age, 0) == 0) {
                break;
            }
            held_moby = FLD(H, u8 *, 0x1200);
            if (held_moby == 0) {
                break;
            }
            if (moby_is_wrench(held_moby) == 0) {
                break;
            }
            if (held_moby[0x20] != 0) {
                break;
            }
            if ((b = PAD(0x1A0), FLD(H, s32, 0x16B0) == 0 ? b & pad_button_for(8, 0) : b & 0xA) == 0) {
                if ((FLD(H, s32, 0x25C4) != 1 && FLD(H, s32, 0x25C4) != 0x1D) || FLD(H, s32, 0x1B8) < 0x12) {
                    hero_change_state_aquatos(0x13, 1);
                    break;
                }
            }
            if ((FLD(H, s32, 0x25C4) != 1 && FLD(H, s32, 0x25C4) != 0x1D) || FLD(H, s32, 0x1B8) < 0x12) {
                hero_change_state_aquatos(0x15, 1);
                break;
            }
            wrench_throw();
            break;
        }
        if ((FLD(H, s32, 0x25C4) == 7 || FLD(H, s32, 0x25C4) == 9 || FLD(H, s32, 0x25C4) == 0xF || FLD(H, s32, 0x25C4) == 0xA
             || FLD(H, s32, 0x25C4) == 0xD || FLD(H, s32, 0x25C4) == 8 || FLD(H, s32, 0x25C4) == 6
             || (FLD(H, s32, 0x25C4) == 0xE && 32.0f < FLD(H, f32, 0xC18))
             || (FLD(H, s32, 0x25C4) == 0xB && ((FLD(H, s32, 0x4A4) != 3 && 18.0f < FLD(H, f32, 0xC18))
                                             || (*(s32 *)(H + 0x4A4) == 3 && 20.0f < FLD(H, f32, 0xC18))))
             || FLD(H, s32, 0x25C4) == 0x2C || FLD(H, s32, 0x25C4) == 0x11)
            && FLD(H, s32, 0x1B8) >= 9) {
            press_window = 0xC;
            if (FLD(H, s32, 0x25C4) == 0xB || FLD(H, s32, 0x25C4) == 0xE) {
                press_window = 0xF;
            }
            if (pad_pressed_within(buttons, press_window, 0, 0) == 0) {
                break;
            }
            if ((FLD(H, u8, 0x46E) == 0 ? 0.1f < FLD(H, f32, 0x33C) : 0.57f < FLD(H, f32, 0x33C))
                || (FLD(H, s32, 0x25C4) == 8 && 0.57f < FLD(H, f32, 0x33C))) {
                if (FLD(H, s32, 0x69C) == 0) {
                    hero_change_state_aquatos(0x14, 1);
                }
            } else {
                hero_change_state_aquatos(0x13, 1);
            }
            break;
        }
        if (FLD(H, s32, 0x25CC) != 6) {
            break;
        }
        wrench_anim = hero_attack_anim_table_aquatos + FLD(H, s16, 0xBDC) * 0x2C;
        if (FLD(H, s32, 0x25C4) == 0x15 && FLD(H, s32, 0x1B8) >= 0x1A && FLD(H, u8, 0x121A) == 0) {
            if (FLD(H, s32, 0xC0C) != 0) {
                break;
            }
            if ((f32)FLD(wrench_anim, s32, 0x10) <= FLD(H, f32, 0xC18)
                && (b = PAD(0x1A0), FLD(H, s32, 0x16B0) == 0 ? b & pad_button_for(8, 0) : b & 0xA)
                && pad_pressed_within(buttons, 0xC, 0, 0) != 0) {
                hero_change_state_aquatos(0x15, 1);
                break;
            }
        }
        if (FLD(H, s32, 0xC0C) != 0) {
            break;
        }
        if ((z = FLD(H, u8, 0x121A)) != 0) {
            break;
        }
        if (!((f32)FLD(wrench_anim, s32, 0x10) <= FLD(H, f32, 0xC18))) {
            break;
        }
        wrench_late = ((s32)FLD(H, f32, 0xC18) - FLD(wrench_anim, s32, 0xC)) * 2;
        wrench_window = 1;
        if (wrench_late > z) {
            wrench_window = wrench_late;
        }
        if (wrench_window > 12) {
            wrench_window = 12;
        }
        if (pad_pressed_within(buttons, wrench_window, 0, 0) == 0) {
            break;
        }
        hero_change_state_aquatos((b = PAD(0x1A0), FLD(H, s32, 0x16B0) == 0 ? b & pad_button_for(8, 0) : b & 0xA) ? 0x15 : 0x13, 1);
        break;
    case 0x7F:
        if (FLD(H, u8, 0x147C) != 0) {
            break;
        }
        if ((u32)FLD(H, s32, 0x25CC) < 2 || (FLD(H, s32, 0x25CC) == 4 && FLD(H, u8, 0x46C) != 0)) {
            if (pad_pressed_within(buttons, 8, &whip_press_age, 0) == 0) {
                break;
            }
            held_moby = FLD(H, u8 *, 0x1200);
            if (held_moby == 0) {
                break;
            }
            if (moby_is_wrench(held_moby) == 0) {
                break;
            }
            if (held_moby[0x20] != 0) {
                break;
            }
            if ((PAD(0x1A0) & pad_button_for(8, 0)) == 0) {
                if ((FLD(H, s32, 0x25C4) != 1 && FLD(H, s32, 0x25C4) != 0x1D) || FLD(H, s32, 0x1B8) < 0x12) {
                    hero_change_state_aquatos(0x13, 1);
                    break;
                }
            }
            if ((FLD(H, s32, 0x25C4) != 1 && FLD(H, s32, 0x25C4) != 0x1D) || FLD(H, s32, 0x1B8) < 0x12) {
                hero_change_state_aquatos(0x15, 1);
                break;
            }
            whip_throw();
            break;
        }
        if ((FLD(H, s32, 0x25C4) == 7 || FLD(H, s32, 0x25C4) == 9 || FLD(H, s32, 0x25C4) == 8 || FLD(H, s32, 0x25C4) == 6
             || (FLD(H, s32, 0x25C4) == 0xE && 32.0f < FLD(H, f32, 0xC18))
             || (FLD(H, s32, 0x25C4) == 0xB && ((FLD(H, s32, 0x4A4) != 3 && 18.0f < FLD(H, f32, 0xC18))
                                             || (*(s32 *)(H + 0x4A4) == 3 && 20.0f < FLD(H, f32, 0xC18))))
             || FLD(H, s32, 0x25C4) == 0x2C || FLD(H, s32, 0x25C4) == 0x11)
            && FLD(H, s32, 0x1B8) >= 9) {
            press_window = 0xC;
            if (FLD(H, s32, 0x25C4) == 0xB || FLD(H, s32, 0x25C4) == 0xE) {
                press_window = 0xF;
            }
            if (pad_pressed_within(buttons, press_window, 0, 0) == 0) {
                break;
            }
            if ((FLD(H, u8, 0x46E) == 0 ? 0.1f < FLD(H, f32, 0x33C) : 0.57f < FLD(H, f32, 0x33C))
                || (FLD(H, s32, 0x25C4) == 8 && 0.57f < FLD(H, f32, 0x33C))) {
                if (FLD(H, s32, 0x69C) == 0) {
                    hero_change_state_aquatos(0x14, 1);
                }
            } else {
                hero_change_state_aquatos(0x13, 1);
            }
            break;
        }
        if (FLD(H, s32, 0x25CC) != 6) {
            break;
        }
        whip_anim = hero_attack_anim_table_aquatos + FLD(H, s16, 0xBDC) * 0x2C;
        if (FLD(H, s32, 0x25C4) == 0x15 && FLD(H, s32, 0x1B8) >= 0x1A && FLD(H, u8, 0x121A) == 0) {
            if (FLD(H, s32, 0xC0C) != 0) {
                break;
            }
            if ((f32)FLD(whip_anim, s32, 0x10) <= FLD(H, f32, 0xC18)
                && (PAD(0x1A0) & pad_button_for(8, 0))
                && pad_pressed_within(buttons, 0xC, 0, 0) != 0) {
                hero_change_state_aquatos(0x15, 1);
                break;
            }
        }
        if (FLD(H, s32, 0xC0C) != 0) {
            break;
        }
        if ((z2 = FLD(H, u8, 0x121A)) != 0) {
            break;
        }
        if (!((f32)FLD(whip_anim, s32, 0x10) <= FLD(H, f32, 0xC18))) {
            break;
        }
        whip_late = ((s32)FLD(H, f32, 0xC18) - FLD(whip_anim, s32, 0xC)) * 2;
        whip_window = 1;
        if (whip_late > z2) {
            whip_window = whip_late;
        }
        if (whip_window > 12) {
            whip_window = 12;
        }
        if (pad_pressed_within(buttons, whip_window, 0, 0) == 0) {
            break;
        }
        if (PAD(0x1A0) & pad_button_for(8, 0)) {
            hero_change_state_aquatos(0x15, 1);
        } else {
            hero_change_state_aquatos(0x13, 1);
        }
        break;
    case 0x1E:
        if (FLD(H, u8, 0x25E4) != 0) {
            break;
        }
        if (func_L01_004EC598() == 0) {
            break;
        }
        if (pad_pressed_within(buttons, 6, 0, 0) == 0) {
            break;
        }
        if (equipped_gun[0] != 0x1E) {
            break;
        }
        if (FLD(FLD(H, u8 *, 0x1200), s16, 0xAA) != 0x1D7E) {
            break;
        }
        if (FLD(H, s16, 0x288C) != 0) {
            break;
        }
        FLD(H, s16, 0x2888) = 1;
        FLD(H, s16, 0x288C) = 0x12;
        FLD(H, s16, 0x288A) = 1;
        break;
    }
    if (FLD(H, s32, 0x1B8) == old_state_timer && item_owned_1d[0] != 0 && equipped_gun[1] == 0x1D
        && FLD(H, s32, 0x25C4) != 0x1D && FLD(H, s32, 0x25C4) != 1
        && (FLD(H, unsigned long, 0x210) & 0xFFFFFFFF00000000UL) == 0) {
        timer_tick(&hero_r1_double_tap_timer);
        if (hero_r1_double_tap_timer != 0) {
            if ((u32)FLD(H, s32, 0x25CC) < 2 || FLD(H, s32, 0x25CC) == 0xC
                || ((FLD(H, s32, 0x25CC) == 2 || FLD(H, s32, 0x25CC) == 4) && FLD(H, s32, 0x360) != 0)) {
                if ((PAD(0x1A0) & pad_button_for(8, 0)) && (PAD(0x1A4) & pad_button_for(8, 0))) {
                    hero_change_state_aquatos(0x80, 1);
                }
            }
        }
        if (PAD(0x1A4) & pad_button_for(8, 0)) {
            hero_r1_double_tap_timer = 0xC;
        }
    }
    return FLD(H, s32, 0x1B8) < old_state_timer;
}
/* localdecomp:end func_L08_004E1388 */
