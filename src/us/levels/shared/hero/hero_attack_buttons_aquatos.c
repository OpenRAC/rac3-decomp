#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/aquatos_records.h"

/* localdecomp:start func_L08_004DCFC8 */
/*
 * `equipped_gun_us` is a two-word pair: [1] is read through the symbol+4 macro load (lui form).
 * The +0x234 test's empty-looking else (k = 0, dead) is what keeps cse's path from running past it
 * into the switch, so the hero base is rebuilt before `old` as in retail.
 */
extern struct Hero hero_us;
extern struct Pad *hero_pad_us;
extern s32 equipped_gun_us[2];
extern s32 hero_r1_double_tap_timer_us;
__asm__(".extern D_L08_001DBBBC, 4");
extern u8 item_owned_1d_us[];
extern u8 camera_setting_us[];
extern u8 hero_attack_anim_table_aquatos_us[];

s32 pad_pressed_within(s32 mask, s32 arg1, s32 *a2, s32 a3);
s32 pad_button_for_us(s32 a0, s32 a1);
void hero_change_state_aquatos_us(s32, s32);
s32 moby_is_wrench(u8 *object);
void wrench_throw_us(void);
void whip_throw_us(void);
s32 hero_can_enable_item_30(void);
s32 timer_tick_us(void *);


/*
 * Hero button checks for the aquatos levels (08, 27). Turns button presses into hero actions:
 * wrench (item 9) and Plasma Whip (0x7F) swings, throws and follow-ups, an action for gun 0x1E,
 * and a double tap of R1 for state 0x80 (probably the Charge Boots). Returns 1 if the hero's state
 * restarted.
 */
s32 hero_attack_buttons_aquatos_us(void) {
    s32 sp0;
    s32 sp4;
    s32 st;
    s32 mask;
    s32 old;
    u8 *o;
    struct HeroTransitionsAquatosRec *e;
    struct HeroTransitionsAquatosRec *e2;
    s32 n2;
    s32 c2;
    s32 n;
    s32 b;
    s32 c;
    s32 z;
    s32 z2;
    s32 k;
    f32 lim;

    if (hero_us.no_firing != 0) {
        if (hero_us.item_slots[0].item != 9) {
            return 0;
        }
        if (hero_us.gravity_boots_on != 1) {
            return 0;
        }
    }
    if (hero_us.body_kind != 0) {
        return 0;
    }
    if (hero_us.item_slots[0].moby == 0) {
        return 0;
    }
    if (hero_us.item_slots[0].thrown != 0) {
        return 0;
    }
    if (hero_us.item_slots[0].state != 2) {
        return 0;
    }
    st = hero_us.item_slots[0].item;
    mask = hero_us.item_slots[0].fire_button;
    if (camera_setting_us[0] != 0 && (mask & 0x20)) {
        mask |= 8;
    }
    if (hero_us.giant_clank != 0) {
        if (mask & 0x80) {
            mask |= 0x20;
        }
    } else {
        k = 0;
    }
    old = hero_us.state_timer;
    switch (st) {
    case 9:
        if (hero_us.on_no_jump_ground != 0) {
            break;
        }
        if (hero_us.land_lockout != 0) {
            break;
        }
        if ((u32)hero_us.state_type < 2 || (hero_us.state_type == 4 && hero_us.landed_frames != 0)) {
            if (pad_pressed_within(mask, 0xA, &sp0, 0) == 0) {
                break;
            }
            o = hero_us.item_slots[0].moby;
            if (o == 0) {
                break;
            }
            if (moby_is_wrench(o) == 0) {
                break;
            }
            if (o[0x20] != 0) {
                break;
            }
            if ((b = hero_pad_us->held, hero_us.look_cam_mode == 0 ? b & pad_button_for_us(8, 0) : b & 0xA) == 0) {
                if ((hero_us.state != 1 && hero_us.state != 0x1D) || hero_us.state_timer < 0x15) {
                    hero_change_state_aquatos_us(0x13, 1);
                    break;
                }
            }
            if ((hero_us.state != 1 && hero_us.state != 0x1D) || hero_us.state_timer < 0x15) {
                hero_change_state_aquatos_us(0x15, 1);
                break;
            }
            wrench_throw_us();
            break;
        }
        if ((hero_us.state == 7 || hero_us.state == 9 || hero_us.state == 0xF || hero_us.state == 0xA
             || hero_us.state == 0xD || hero_us.state == 8 || hero_us.state == 6
             || (hero_us.state == 0xE && 32.0f < hero_us.anim_frame)
             || (hero_us.state == 0xB && ((hero_us.flip_direction != 3 && 18.0f < hero_us.anim_frame)
                                             || (*(s32 *)&hero_us.flip_direction == 3 && 20.0f < hero_us.anim_frame)))
             || hero_us.state == 0x2C || hero_us.state == 0x11)
            && hero_us.state_timer >= 0xB) {
            k = 0xE;
            if (hero_us.state == 0xB || hero_us.state == 0xE) {
                k = 0x12;
            }
            if (pad_pressed_within(mask, k, 0, 0) == 0) {
                break;
            }
            if ((hero_us.past_jump_apex == 0 ? 0.1f < hero_us.ground_clearance : 0.57f < hero_us.ground_clearance)
                || (hero_us.state == 8 && 0.57f < hero_us.ground_clearance)) {
                if (hero_us.zipline_found == 0) {
                    hero_change_state_aquatos_us(0x14, 1);
                }
            } else {
                hero_change_state_aquatos_us(0x13, 1);
            }
            break;
        }
        if (hero_us.state_type != 6) {
            break;
        }
        e = (struct HeroTransitionsAquatosRec *)(hero_attack_anim_table_aquatos_us + hero_us.attack_record * 0x2C);
        if (hero_us.state == 0x15 && hero_us.state_timer >= 0x1F && hero_us.item_slots[0].thrown == 0) {
            if (hero_us.anim_changing != 0) {
                break;
            }
            if ((f32)(e)->unk_10 <= hero_us.anim_frame
                && (b = hero_pad_us->held, hero_us.look_cam_mode == 0 ? b & pad_button_for_us(8, 0) : b & 0xA)
                && pad_pressed_within(mask, 0xF, 0, 0) != 0) {
                hero_change_state_aquatos_us(0x15, 1);
                break;
            }
        }
        if (hero_us.anim_changing != 0) {
            break;
        }
        if ((z = hero_us.item_slots[0].thrown) != 0) {
            break;
        }
        if ((f32)(e)->unk_10 <= hero_us.anim_frame) {
        } else {
            break;
        }
        n = ((s32)hero_us.anim_frame - e->unk_0C) * 2;
        c = 1;
        if (n > z) {
            c = n;
        }
        if (c > 15) {
            c = 15;
        }
        if (pad_pressed_within(mask, c, 0, 0) == 0) {
            break;
        }
        hero_change_state_aquatos_us((b = hero_pad_us->held, hero_us.look_cam_mode == 0 ? b & pad_button_for_us(8, 0) : b & 0xA) ? 0x15 : 0x13, 1);
        break;
    case 0x7F:
        if (hero_us.on_no_jump_ground != 0) {
            break;
        }
        if ((u32)hero_us.state_type < 2 || (hero_us.state_type == 4 && hero_us.landed_frames != 0)) {
            if (pad_pressed_within(mask, 0xA, &sp4, 0) == 0) {
                break;
            }
            o = hero_us.item_slots[0].moby;
            if (o == 0) {
                break;
            }
            if (moby_is_wrench(o) == 0) {
                break;
            }
            if (o[0x20] != 0) {
                break;
            }
            if ((hero_pad_us->held & pad_button_for_us(8, 0)) == 0) {
                if ((hero_us.state != 1 && hero_us.state != 0x1D) || hero_us.state_timer < 0x15) {
                    hero_change_state_aquatos_us(0x13, 1);
                    break;
                }
            }
            if ((hero_us.state != 1 && hero_us.state != 0x1D) || hero_us.state_timer < 0x15) {
                hero_change_state_aquatos_us(0x15, 1);
                break;
            }
            whip_throw_us();
            break;
        }
        if ((hero_us.state == 7 || hero_us.state == 9 || hero_us.state == 8 || hero_us.state == 6
             || (hero_us.state == 0xE && 32.0f < hero_us.anim_frame)
             || (hero_us.state == 0xB && ((hero_us.flip_direction != 3 && 18.0f < hero_us.anim_frame)
                                             || (*(s32 *)&hero_us.flip_direction == 3 && 20.0f < hero_us.anim_frame)))
             || hero_us.state == 0x2C || hero_us.state == 0x11)
            && hero_us.state_timer >= 0xB) {
            k = 0xE;
            if (hero_us.state == 0xB || hero_us.state == 0xE) {
                k = 0x12;
            }
            if (pad_pressed_within(mask, k, 0, 0) == 0) {
                break;
            }
            if ((hero_us.past_jump_apex == 0 ? 0.1f < hero_us.ground_clearance : 0.57f < hero_us.ground_clearance)
                || (hero_us.state == 8 && 0.57f < hero_us.ground_clearance)) {
                if (hero_us.zipline_found == 0) {
                    hero_change_state_aquatos_us(0x14, 1);
                }
            } else {
                hero_change_state_aquatos_us(0x13, 1);
            }
            break;
        }
        if (hero_us.state_type != 6) {
            break;
        }
        e2 = (struct HeroTransitionsAquatosRec *)(hero_attack_anim_table_aquatos_us + hero_us.attack_record * 0x2C);
        if (hero_us.state == 0x15 && hero_us.state_timer >= 0x1F && hero_us.item_slots[0].thrown == 0) {
            if (hero_us.anim_changing != 0) {
                break;
            }
            if ((f32)(e2)->unk_10 <= hero_us.anim_frame
                && (hero_pad_us->held & pad_button_for_us(8, 0))
                && pad_pressed_within(mask, 0xF, 0, 0) != 0) {
                hero_change_state_aquatos_us(0x15, 1);
                break;
            }
        }
        if (hero_us.anim_changing != 0) {
            break;
        }
        if ((z2 = hero_us.item_slots[0].thrown) != 0) {
            break;
        }
        if ((f32)(e2)->unk_10 <= hero_us.anim_frame) {
        } else {
            break;
        }
        n2 = ((s32)hero_us.anim_frame - e2->unk_0C) * 2;
        c2 = 1;
        if (n2 > z2) {
            c2 = n2;
        }
        if (c2 > 15) {
            c2 = 15;
        }
        if (pad_pressed_within(mask, c2, 0, 0) == 0) {
            break;
        }
        if (hero_pad_us->held & pad_button_for_us(8, 0)) {
            hero_change_state_aquatos_us(0x15, 1);
        } else {
            hero_change_state_aquatos_us(0x13, 1);
        }
        break;
    case 0x1E:
        if (hero_us.body_kind != 0) {
            break;
        }
        if (hero_can_enable_item_30() == 0) {
            break;
        }
        if (pad_pressed_within(mask, 7, 0, 0) == 0) {
            break;
        }
        if (equipped_gun_us[0] != 0x1E) {
            break;
        }
        if (hero_us.item_slots[0].moby->oclass != 0x1D7E) {
            break;
        }
        if (hero_us.guise_timer != 0) {
            break;
        }
        hero_us.unk_2888 = 1;
        hero_us.guise_timer = 0x12;
        hero_us.scale_step = 1;
        break;
    }
    if (hero_us.state_timer == old && item_owned_1d_us[0] != 0 && equipped_gun_us[1] == 0x1D
        && hero_us.state != 0x1D && hero_us.state != 1
        && (*(unsigned long *)&hero_us.unk_210 & 0xFFFFFFFF00000000UL) == 0) {
        timer_tick_us(&hero_r1_double_tap_timer_us);
        if (hero_r1_double_tap_timer_us != 0) {
            if ((u32)hero_us.state_type < 2 || hero_us.state_type == 0xC
                || ((hero_us.state_type == 2 || hero_us.state_type == 4) && hero_us.ground_frames != 0)) {
                if ((hero_pad_us->held & pad_button_for_us(8, 0)) && (hero_pad_us->pressed & pad_button_for_us(8, 0))) {
                    hero_change_state_aquatos_us(0x80, 1);
                }
            }
        }
        if (hero_pad_us->pressed & pad_button_for_us(8, 0)) {
            hero_r1_double_tap_timer_us = 0xF;
        }
    }
    return hero_us.state_timer < old;
}
/* localdecomp:end func_L08_004DCFC8 */
