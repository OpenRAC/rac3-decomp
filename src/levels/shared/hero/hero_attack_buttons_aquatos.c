#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/aquatos_records.h"

/* localdecomp:start func_L08_004E1388 */
/*
 * `equipped_gun` is a two-word pair: [1] is read through the symbol+4 macro load (lui form). The
 * hero.234 test's empty-looking else (k = 0, dead) is what keeps cse's path from running past it
 * into the switch, so the hero base is rebuilt before `old` as in retail.
 */
extern struct Hero hero;
extern struct Pad *hero_pad;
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
s32 hero_can_enable_item_30(void);
s32 timer_tick(void *);


/*
 * Hero button checks for the aquatos levels (08, 27). Turns button presses into hero actions:
 * wrench (item 9) and Plasma Whip (0x7F) swings, throws and follow-ups, an action for gun 0x1E,
 * and a double tap of R1 for state 0x80 (probably the Charge Boots). Returns 1 if the hero's state
 * restarted.
 */
s32 hero_attack_buttons_aquatos(void) {
    s32 wrench_press_age;
    s32 whip_press_age;
    s32 item_in_hand;
    s32 buttons;
    s32 old_state_timer;
    u8 *held_moby;
    struct HeroTransitionsAquatosRec *wrench_anim;
    struct HeroTransitionsAquatosRec *whip_anim;
    s32 whip_late;
    s32 whip_window;
    s32 wrench_late;
    s32 b;
    s32 wrench_window;
    s32 z;
    s32 z2;
    s32 press_window;
    f32 lim;

    if (hero.no_firing != 0) {
        if (hero.item_slots[0].item != 9) {
            return 0;
        }
        if (hero.gravity_boots_on != 1) {
            return 0;
        }
    }
    if (hero.body_kind != 0) {
        return 0;
    }
    if (hero.item_slots[0].moby == 0) {
        return 0;
    }
    if (hero.item_slots[0].thrown != 0) {
        return 0;
    }
    if (hero.item_slots[0].state != 2) {
        return 0;
    }
    item_in_hand = hero.item_slots[0].item;
    buttons = hero.item_slots[0].fire_button;
    if (camera_setting[0] != 0 && (buttons & 0x20)) {
        buttons |= 8;
    }
    if (hero.giant_clank != 0) {
        if (buttons & 0x80) {
            buttons |= 0x20;
        }
    } else {
        press_window = 0;
    }
    old_state_timer = hero.state_timer;
    switch (item_in_hand) {
    case 9:
        if (hero.on_no_jump_ground != 0) {
            break;
        }
        if (hero.land_lockout != 0) {
            break;
        }
        if ((u32)hero.state_type < 2 || (hero.state_type == 4 && hero.landed_frames != 0)) {
            if (pad_pressed_within(buttons, 8, &wrench_press_age, 0) == 0) {
                break;
            }
            held_moby = hero.item_slots[0].moby;
            if (held_moby == 0) {
                break;
            }
            if (moby_is_wrench(held_moby) == 0) {
                break;
            }
            if (held_moby[0x20] != 0) {
                break;
            }
            if ((b = hero_pad->held, hero.look_cam_mode == 0 ? b & pad_button_for(8, 0) : b & 0xA) == 0) {
                if ((hero.state != 1 && hero.state != 0x1D) || hero.state_timer < 0x12) {
                    hero_change_state_aquatos(0x13, 1);
                    break;
                }
            }
            if ((hero.state != 1 && hero.state != 0x1D) || hero.state_timer < 0x12) {
                hero_change_state_aquatos(0x15, 1);
                break;
            }
            wrench_throw();
            break;
        }
        if ((hero.state == 7 || hero.state == 9 || hero.state == 0xF || hero.state == 0xA
             || hero.state == 0xD || hero.state == 8 || hero.state == 6
             || (hero.state == 0xE && 32.0f < hero.anim_frame)
             || (hero.state == 0xB && ((hero.flip_direction != 3 && 18.0f < hero.anim_frame)
                                             || (*(s32 *)&hero.flip_direction == 3 && 20.0f < hero.anim_frame)))
             || hero.state == 0x2C || hero.state == 0x11)
            && hero.state_timer >= 9) {
            press_window = 0xC;
            if (hero.state == 0xB || hero.state == 0xE) {
                press_window = 0xF;
            }
            if (pad_pressed_within(buttons, press_window, 0, 0) == 0) {
                break;
            }
            if ((hero.past_jump_apex == 0 ? 0.1f < hero.ground_clearance : 0.57f < hero.ground_clearance)
                || (hero.state == 8 && 0.57f < hero.ground_clearance)) {
                if (hero.zipline_found == 0) {
                    hero_change_state_aquatos(0x14, 1);
                }
            } else {
                hero_change_state_aquatos(0x13, 1);
            }
            break;
        }
        if (hero.state_type != 6) {
            break;
        }
        wrench_anim = (struct HeroTransitionsAquatosRec *)(hero_attack_anim_table_aquatos + hero.attack_record * 0x2C);
        if (hero.state == 0x15 && hero.state_timer >= 0x1A && hero.item_slots[0].thrown == 0) {
            if (hero.anim_changing != 0) {
                break;
            }
            if ((f32)(wrench_anim)->unk_10 <= hero.anim_frame
                && (b = hero_pad->held, hero.look_cam_mode == 0 ? b & pad_button_for(8, 0) : b & 0xA)
                && pad_pressed_within(buttons, 0xC, 0, 0) != 0) {
                hero_change_state_aquatos(0x15, 1);
                break;
            }
        }
        if (hero.anim_changing != 0) {
            break;
        }
        if ((z = hero.item_slots[0].thrown) != 0) {
            break;
        }
        if (!((f32)(wrench_anim)->unk_10 <= hero.anim_frame)) {
            break;
        }
        wrench_late = ((s32)hero.anim_frame - wrench_anim->unk_0C) * 2;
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
        hero_change_state_aquatos((b = hero_pad->held, hero.look_cam_mode == 0 ? b & pad_button_for(8, 0) : b & 0xA) ? 0x15 : 0x13, 1);
        break;
    case 0x7F:
        if (hero.on_no_jump_ground != 0) {
            break;
        }
        if ((u32)hero.state_type < 2 || (hero.state_type == 4 && hero.landed_frames != 0)) {
            if (pad_pressed_within(buttons, 8, &whip_press_age, 0) == 0) {
                break;
            }
            held_moby = hero.item_slots[0].moby;
            if (held_moby == 0) {
                break;
            }
            if (moby_is_wrench(held_moby) == 0) {
                break;
            }
            if (held_moby[0x20] != 0) {
                break;
            }
            if ((hero_pad->held & pad_button_for(8, 0)) == 0) {
                if ((hero.state != 1 && hero.state != 0x1D) || hero.state_timer < 0x12) {
                    hero_change_state_aquatos(0x13, 1);
                    break;
                }
            }
            if ((hero.state != 1 && hero.state != 0x1D) || hero.state_timer < 0x12) {
                hero_change_state_aquatos(0x15, 1);
                break;
            }
            whip_throw();
            break;
        }
        if ((hero.state == 7 || hero.state == 9 || hero.state == 8 || hero.state == 6
             || (hero.state == 0xE && 32.0f < hero.anim_frame)
             || (hero.state == 0xB && ((hero.flip_direction != 3 && 18.0f < hero.anim_frame)
                                             || (*(s32 *)&hero.flip_direction == 3 && 20.0f < hero.anim_frame)))
             || hero.state == 0x2C || hero.state == 0x11)
            && hero.state_timer >= 9) {
            press_window = 0xC;
            if (hero.state == 0xB || hero.state == 0xE) {
                press_window = 0xF;
            }
            if (pad_pressed_within(buttons, press_window, 0, 0) == 0) {
                break;
            }
            if ((hero.past_jump_apex == 0 ? 0.1f < hero.ground_clearance : 0.57f < hero.ground_clearance)
                || (hero.state == 8 && 0.57f < hero.ground_clearance)) {
                if (hero.zipline_found == 0) {
                    hero_change_state_aquatos(0x14, 1);
                }
            } else {
                hero_change_state_aquatos(0x13, 1);
            }
            break;
        }
        if (hero.state_type != 6) {
            break;
        }
        whip_anim = (struct HeroTransitionsAquatosRec *)(hero_attack_anim_table_aquatos + hero.attack_record * 0x2C);
        if (hero.state == 0x15 && hero.state_timer >= 0x1A && hero.item_slots[0].thrown == 0) {
            if (hero.anim_changing != 0) {
                break;
            }
            if ((f32)(whip_anim)->unk_10 <= hero.anim_frame
                && (hero_pad->held & pad_button_for(8, 0))
                && pad_pressed_within(buttons, 0xC, 0, 0) != 0) {
                hero_change_state_aquatos(0x15, 1);
                break;
            }
        }
        if (hero.anim_changing != 0) {
            break;
        }
        if ((z2 = hero.item_slots[0].thrown) != 0) {
            break;
        }
        if (!((f32)(whip_anim)->unk_10 <= hero.anim_frame)) {
            break;
        }
        whip_late = ((s32)hero.anim_frame - whip_anim->unk_0C) * 2;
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
        if (hero_pad->held & pad_button_for(8, 0)) {
            hero_change_state_aquatos(0x15, 1);
        } else {
            hero_change_state_aquatos(0x13, 1);
        }
        break;
    case 0x1E:
        if (hero.body_kind != 0) {
            break;
        }
        if (hero_can_enable_item_30() == 0) {
            break;
        }
        if (pad_pressed_within(buttons, 6, 0, 0) == 0) {
            break;
        }
        if (equipped_gun[0] != 0x1E) {
            break;
        }
        if (hero.item_slots[0].moby->oclass != 0x1D7E) {
            break;
        }
        if (hero.guise_timer != 0) {
            break;
        }
        hero.unk_2888 = 1;
        hero.guise_timer = 0x12;
        hero.scale_step = 1;
        break;
    }
    if (hero.state_timer == old_state_timer && item_owned_1d[0] != 0 && equipped_gun[1] == 0x1D
        && hero.state != 0x1D && hero.state != 1
        && (*(unsigned long *)&hero.unk_210 & 0xFFFFFFFF00000000UL) == 0) {
        timer_tick(&hero_r1_double_tap_timer);
        if (hero_r1_double_tap_timer != 0) {
            if ((u32)hero.state_type < 2 || hero.state_type == 0xC
                || ((hero.state_type == 2 || hero.state_type == 4) && hero.ground_frames != 0)) {
                if ((hero_pad->held & pad_button_for(8, 0)) && (hero_pad->pressed & pad_button_for(8, 0))) {
                    hero_change_state_aquatos(0x80, 1);
                }
            }
        }
        if (hero_pad->pressed & pad_button_for(8, 0)) {
            hero_r1_double_tap_timer = 0xC;
        }
    }
    return hero.state_timer < old_state_timer;
}
/* localdecomp:end func_L08_004E1388 */
