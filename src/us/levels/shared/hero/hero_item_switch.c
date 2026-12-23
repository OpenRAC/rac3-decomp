#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_004EC600 (src/levels/shared/L01_004E8EE0.c). */
#include "common.h"
typedef struct {
    u8 pad0[0x18];
    s32 category;
    u8 pad1C[0x24 - 0x1C];
    s32 primary;
    s32 held;
    s32 alternate;
    s32 flags;
    u8 pad34[0xF0 - 0x34];

} HeroWeaponRow;
extern u8 D_00142CAE[];
extern u8 hero_us[];
extern u8 hero_us[];
extern u8 *hero_pad_us;
extern u8 hero_us[];
extern u8 hero_us[];
extern u8 hero_us[];
extern u8 hero_us[];
#include "vu0.h"
#include "vu0.h"
extern u8 hero_us[];
extern u8 hero_us[];
extern u8 hero_us[];
extern u8 hero_us[];
extern u8 item_weapon_rows_us[];
extern HeroWeaponRow weapon_table_l01_us[];
#include "vu0.h"
extern u8 hero_us[];
extern u8 item_weapon_rows_us[];
extern HeroWeaponRow weapon_table_l01_us[];
extern void hero_glance_reset(void);
extern u8 hero_us[];
#include "vu0.h"
extern u8 hero_us[];
extern u8 item_weapon_rows_us[];
extern HeroWeaponRow weapon_table_l01_us[];
extern void hero_fire_stop(void);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern u8 hero_us[];
extern u8 item_weapon_rows_us[];
extern s32 equipped_gun_us[2];
extern s32 equipped_suit_us[2];
extern u8 player_bolts_us[];
extern HeroWeaponRow weapon_table_l01_us[];
#include "vu0.h"
extern u8 hero_us[];
extern u8 hero_us[];
extern u8 hero_us[];
extern u8 hero_us[];

/* localdecomp:start func_L01_004E8830 */
extern u8 hero_us[];
extern u8 *hero_pad_us;
extern u8 item_weapon_rows_us[];
extern HeroWeaponRow weapon_table_l01_us[];
extern s32 equipped_gun_us[2];
extern s32 equipped_suit_us[2];
extern u8 player_bolts_us[];
extern u8 item_flags_us[];
extern u8 gravity_boots_owned_us[];
extern u8 D_00142CAE[];
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 hero_hand_blocks_firing(void);
extern s32 hero_camera_allowed(void);
extern s32 func_0037DC58(void);
extern s32 func_L01_004E87C8(void);
extern void hero_item_layer_trigger_us(s32 a0);
extern void hero_fire_stop(void);
extern void hero_glance_reset(void);
extern s32 func_0037E208();
extern s32 fast_subtract_rotations_cf(void *);
extern s32 func_00395E18(s32);
extern void func_00395C48(s32);
extern void shield_charger_fire_us(s32);
extern void func_003BE4F0(u8 *, s32, s32, s32);

/* One of the hero's seven item slots (0 the hand, 1..6 the back, suit, boots and others) */
typedef struct {
    u8 *moby;
    u8 *back_moby;
    u8 pad8[0x19 - 0x8];
    u8 b19;
    u8 b1A;
    u8 pad1B;
    u8 b1C;
    u8 b1D;
    u8 pad1E[2];
    s32 held_frames;
    s32 hand_state;
    s32 item;
    u8 pad2C[0x50 - 0x2C];
} HeroEquipSlot;
/* The hero's block seen from slot i's own place, `hero_us` + i * 0x50 */
typedef struct {
    u8 pad0[0x1200];
    u8 *moby;
    u8 *back_moby;
    u8 pad1208[0x1219 - 0x1208];
    u8 b19;
    u8 b1A;
    u8 pad121B;
    u8 b1C;
    u8 b1D;
    u8 pad121E[2];
    s32 held_frames;
    s32 hand_state;
    s32 item;
} HS_4EC600;
typedef struct {
    u8 pad0[0x368];
    s16 h368;
    u8 pad36A[0x69C - 0x36A];
    s32 zip_found;
    u8 pad6A0[0xE70 - 0x6A0];
    u8 *hold_layer[2];
    u8 padE78[0x1180 - 0xE78];
    s32 idle_timer;
    u8 pad1184[0x1200 - 0x1184];
    HeroEquipSlot slot[7];
    u8 pad1430[0x1479 - 0x1430];
    u8 walk_slow_flag;
    u8 pad147A[0x1660 - 0x147A];
    f32 look_cam_range;
    u8 pad1664[0x25C4 - 0x1664];
    s32 state;
    u8 pad25C8[4];
    s32 state_type;
    u8 pad25D0[0x25E6 - 0x25D0];
    u8 wrench_request;
    u8 gun_request;
    u8 b25E8;
    u8 firing;
    u8 pad25EA[2];
    u8 hold_type;
    u8 no_firing;
    u8 pad25EE[0x25F8 - 0x25EE];
    s32 request[7];
    s32 item[7];
    s32 remembered[7];
    s32 restore[7];
    s32 pending_gadget;
    u8 pad266C[0x2878 - 0x266C];
    u8 b2878;
    u8 pad2879[0x2888 - 0x2879];
    s16 h2888;
    s16 h288A;
    s16 guise_timer;
    u8 pad288E[0x28C9 - 0x288E];
    u8 b28C9;
    u8 b28CA;
} HeroItemSwitchState;
typedef struct {
    u8 pad0[0x30];
    u8 wrench_out;
    u8 b31;
    u8 pad32[0x40 - 0x32];
    s16 h40;
    u8 pad42[0x4C - 0x42];
    s16 h4C;
} G_4EC600;
typedef struct {
    u8 pad0;
    u8 b1;
    u8 pad2[0x10 - 0x2];
    s32 gadget;
    u8 pad14[0x18 - 0x14];
    s32 hold_type;
    u8 pad1C[0x20 - 0x1C];
    s32 w20;
    u8 pad24[0xF0 - 0x24];
} Row_4EC600;
typedef struct {
    u8 pad0[0x1A0];
    s32 held;
    s32 pressed;
} HeroPadButtons;
typedef struct {
    u8 pad0[0x24];
    u8 *cls;
} Moby_4EC600;

/* hero_item_switch: brings out the item asked for in slot `slot`: Square the wrench, Circle the
   equipped gun, L2+R2 with the wrench out the gun when its lock-on mod is set; then the
   requests, the slot's change and the per-gun camera range. */
void hero_item_switch_us(s32 slot)
{
    s32 changed;
    s32 locked;
    s32 forced;
    s32 v;
    s32 req;
    s32 busy;
    s32 held;
    unsigned long flag_bits;

    if (slot == 0) {
        if (((HeroItemSwitchState *)hero_us)->b25E8 != 0 && ((HeroItemSwitchState *)hero_us)->slot[0].item != 9) {
            ((HeroItemSwitchState *)hero_us)->gun_request = 0;
            ((HeroItemSwitchState *)hero_us)->wrench_request = 1;
        }
    }
    if (slot == 0) {
        if (((HeroItemSwitchState *)hero_us)->b25E8 != 0 && ((HeroItemSwitchState *)hero_us)->slot[0].item == 9) {
            if (((HeroItemSwitchState *)hero_us)->state == 0xB0) {
                ((HeroItemSwitchState *)hero_us)->request[0] = 0;
            }
            if (((HeroItemSwitchState *)hero_us)->request[0] == 0x16) {
                shield_charger_fire_us(((Row_4EC600 *)weapon_table_l01_us)[item_weapon_rows_us[0x16]].b1);
                ((HeroItemSwitchState *)hero_us)->request[0] = 0;
            }
        }
    }
    if (((HeroItemSwitchState *)hero_us)->no_firing != 0 && slot == 0
        && (((HeroItemSwitchState *)hero_us)->wrench_request == 0 || ((HeroItemSwitchState *)hero_us)->slot[0].item == 9)) {
        ((HeroItemSwitchState *)hero_us)->wrench_request = 0;
    } else if (((HeroItemSwitchState *)hero_us)->b28C9 != 0 && slot == 0
        && (((HeroItemSwitchState *)hero_us)->wrench_request == 0 || ((HeroItemSwitchState *)hero_us)->slot[0].item == 9)) {
        ((HeroItemSwitchState *)hero_us)->wrench_request = 0;
    } else {
        changed = 0;
        /* Square: the wrench */
        if (pad_pressed_within(0x80, 3, 0, 0) != 0 || ((HeroItemSwitchState *)hero_us)->wrench_request != 0) {
            if (slot == 0 && ((HeroItemSwitchState *)hero_us)->slot[0].item != 9 && ((HeroItemSwitchState *)hero_us)->b28CA == 0) {
                if (((HeroItemSwitchState *)hero_us)->wrench_request != 0) {
                    s32 gun = ((HeroItemSwitchState *)hero_us)->slot[0].item;

                    if (gun != 0 && gun != 0x1E && gun != 0x16) {
                        ((HeroItemSwitchState *)hero_us)->remembered[0] = gun;
                    }
                }
                ((HeroItemSwitchState *)hero_us)->item[slot] = 9;
                changed = 1;
            }
        }
        ((HeroItemSwitchState *)hero_us)->b28CA = 0;
        if (((HeroItemSwitchState *)hero_us)->gun_request != 0) {
            s32 gun = ((HeroItemSwitchState *)hero_us)->slot[0].item;

            if (gun != 0xB && ((HeroItemSwitchState *)hero_us)->item[0] != 0xB) {
                if (gun != 0) {
                    ((HeroItemSwitchState *)hero_us)->remembered[0] = gun;
                }
                ((HeroItemSwitchState *)hero_us)->item[0] = 0xB;
                changed = 1;
            }
        }
        if (((HeroItemSwitchState *)hero_us)->item[slot] == 9 && changed != 0 && ((HeroItemSwitchState *)hero_us)->zip_found != 0
            && ((HeroItemSwitchState *)hero_us)->slot[0].item != 0 && ((HeroItemSwitchState *)hero_us)->slot[0].item != 9) {
            ((HeroItemSwitchState *)hero_us)->remembered[0] = ((HeroItemSwitchState *)hero_us)->slot[0].item;
        }
        /* Circle (or R1): the equipped gun; L2+R2 with the lock-on mod */
        if (slot == 0) {
            locked = 0;
            if (((HeroItemSwitchState *)hero_us)->slot[0].item == 9 && equipped_gun_us[0] != 0
                && (((flag_bits = item_flags_us[equipped_gun_us[0]]) >> 5) & 1) == 1
                && (((HeroPadButtons *)hero_pad_us)->held & 3) == 3) {
                if ((((HeroPadButtons *)hero_pad_us)->pressed & 3) != 0) {
                    locked = 1;
                }
            }
            if ((((HeroPadButtons *)hero_pad_us)->pressed & 0x20) != 0
                || ((((HeroPadButtons *)hero_pad_us)->pressed & 8) != 0 && hero_camera_allowed() != 0) || locked != 0) {
                if (((HeroItemSwitchState *)hero_us)->b25E8 == 0 && ((HeroItemSwitchState *)hero_us)->gun_request == 0
                    && ((HeroItemSwitchState *)hero_us)->slot[0].item != equipped_gun_us[slot] && equipped_gun_us[slot] != 0) {
                    changed = 1;
                    ((HeroItemSwitchState *)hero_us)->item[slot] = equipped_gun_us[slot];
                }
            }
        }
        busy = 0;
        if (((G_4EC600 *)player_bolts_us)->h40 == 4 || func_0037DC58() > 0) {
            busy = 1;
        }
        if (slot == 1 && busy == 0) {
            if (((HeroItemSwitchState *)hero_us)->state_type == 0xF && D_00142CAE[0] != 0
                && (equipped_gun_us[1] != 0xE || ((HS_4EC600 *)(hero_us + slot * 0x50))->item == 0)) {
                ((HeroItemSwitchState *)hero_us)->request[1] = 0xE;
                if (((HS_4EC600 *)(hero_us + slot * 0x50))->item == 0) {
                    ((HeroItemSwitchState *)hero_us)->remembered[slot] = 0xCC;
                } else {
                    ((HeroItemSwitchState *)hero_us)->remembered[slot] = ((HS_4EC600 *)(hero_us + slot * 0x50))->item;
                }
            }
            if (((HeroItemSwitchState *)hero_us)->walk_slow_flag != 0 && gravity_boots_owned_us[0] != 0
                && (equipped_gun_us[1] != 0xD || ((HS_4EC600 *)(hero_us + slot * 0x50))->item == 0)) {
                ((HeroItemSwitchState *)hero_us)->request[1] = 0xD;
                if (((HS_4EC600 *)(hero_us + slot * 0x50))->item != 0) {
                    ((HeroItemSwitchState *)hero_us)->remembered[slot] = ((HS_4EC600 *)(hero_us + slot * 0x50))->item;
                } else {
                    ((HeroItemSwitchState *)hero_us)->remembered[slot] = 0xCC;
                }
            }
        }
        if (slot == 2) {
            u8 *moby = ((HeroItemSwitchState *)hero_us)->slot[2].moby;

            if (moby != 0) {
                if (((HeroItemSwitchState *)hero_us)->state_type == 0x11 || ((HeroItemSwitchState *)hero_us)->state == 0x78
                    || ((HeroItemSwitchState *)hero_us)->state == 0x6C || ((HeroItemSwitchState *)hero_us)->state == 0x84
                    || ((HeroItemSwitchState *)hero_us)->b2878 != 0) {
                    *(s16 *)(((HS_4EC600 *)(hero_us + slot * 0x50))->moby + 0x7C) = 1;
                } else {
                    *(s16 *)(moby + 0x7C) = 0;
                }
            }
        }
        forced = 0;
        if (slot == 3) {
            if (hero_hand_blocks_firing() != 0 || ((HeroItemSwitchState *)hero_us)->state == 0x12) {
                if (equipped_suit_us[1] != 4 && ((HeroItemSwitchState *)hero_us)->slot[3].item != 4) {
                    ((HeroItemSwitchState *)hero_us)->remembered[3] = ((HeroItemSwitchState *)hero_us)->slot[3].item;
                    forced = 1;
                    ((HeroItemSwitchState *)hero_us)->request[3] = 4;
                }
            } else if (((HeroItemSwitchState *)hero_us)->slot[3].item == 4 && ((HeroItemSwitchState *)hero_us)->remembered[3] != 0) {
                ((HeroItemSwitchState *)hero_us)->restore[3] = 1;
            }
            if (((HeroItemSwitchState *)hero_us)->state == 8 && equipped_gun_us[slot] == 4) {
                if (((G_4EC600 *)player_bolts_us)->b31 != 0) {
                    ((HeroItemSwitchState *)hero_us)->request[slot] = 3;
                } else {
                    ((HeroItemSwitchState *)hero_us)->request[slot] = 2;
                }
            }
        }
        /* Put back the remembered item */
        if (((HeroItemSwitchState *)hero_us)->restore[slot] != 0) {
            ((HeroItemSwitchState *)hero_us)->restore[slot] = 0;
            v = ((HeroItemSwitchState *)hero_us)->remembered[slot];
            if (v != 0 && v != ((HS_4EC600 *)(hero_us + slot * 0x50))->item) {
                s32 item = v;

                if (v == 0xCC) {
                    item = 0;
                }

                if (v != 9) {
                    equipped_gun_us[slot] = item;
                }
                ((HeroItemSwitchState *)hero_us)->item[slot] = item;
                ((HeroItemSwitchState *)hero_us)->remembered[slot] = 0;
                if (slot == 0) {
                    ((Row_4EC600 *)weapon_table_l01_us)[item_weapon_rows_us[((HeroItemSwitchState *)hero_us)->item[0]]].w20 = 0x20;
                }
                changed = 1;
            }
        }
        if (((HeroItemSwitchState *)hero_us)->request[slot] == 0x1E) {
            if (func_L01_004E87C8() != 0) {
                if (((HeroItemSwitchState *)hero_us)->guise_timer == 0) {
                    ((HeroItemSwitchState *)hero_us)->h2888 = 1;
                    ((HeroItemSwitchState *)hero_us)->guise_timer = 0x12;
                    ((HeroItemSwitchState *)hero_us)->h288A = 1;
                }
                changed = 1;
            }
            ((HeroItemSwitchState *)hero_us)->request[slot] = 0;
        }
        if (((HeroItemSwitchState *)hero_us)->request[slot] == 0x16) {
            shield_charger_fire_us(((Row_4EC600 *)weapon_table_l01_us)[item_weapon_rows_us[0x16]].b1);
            ((HeroItemSwitchState *)hero_us)->request[slot] = 0;
        }
        if (((HeroItemSwitchState *)hero_us)->request[slot] != 0) {
            if (((HeroItemSwitchState *)hero_us)->request[slot] != ((HeroItemSwitchState *)hero_us)->item[slot]) {
                if (slot == 1
                    && (((HeroItemSwitchState *)hero_us)->h368 == 0 || ((HeroItemSwitchState *)hero_us)->request[1] == 0xD)
                    && ((HeroItemSwitchState *)hero_us)->remembered[1] == 0) {
                    ((G_4EC600 *)player_bolts_us)->h4C = ((HeroItemSwitchState *)hero_us)->request[1];
                    if (((G_4EC600 *)player_bolts_us)->h4C == 0xCC) {
                        ((G_4EC600 *)player_bolts_us)->h4C = 0;
                    }
                }
                req = ((HeroItemSwitchState *)hero_us)->request[slot];
                if (req == 0xCC) {
                    ((HeroItemSwitchState *)hero_us)->item[slot] = 0;
                    equipped_gun_us[slot] = 0;
                } else {
                    ((HeroItemSwitchState *)hero_us)->item[slot] = req;
                    if (forced == 0 || req != 4) {
                        equipped_gun_us[slot] = req;
                    }
                    if (slot == 0) {
                        ((Row_4EC600 *)weapon_table_l01_us)[item_weapon_rows_us[((HeroItemSwitchState *)hero_us)->item[0]]].w20 = 0x20;
                    }
                }
                changed = 1;
            } else {
                ((HeroItemSwitchState *)hero_us)->request[slot] = 0;
            }
        }
        if (((HS_4EC600 *)(hero_us + slot * 0x50))->b1C == 2) {
            changed = 0;
        }
        if (((HS_4EC600 *)(hero_us + slot * 0x50))->b1C == 1 && ((HS_4EC600 *)(hero_us + slot * 0x50))->b19 == 0) {
            ((HS_4EC600 *)(hero_us + slot * 0x50))->b19 = ((HS_4EC600 *)(hero_us + slot * 0x50))->b1D;
        }
        if (fast_subtract_rotations_cf(&((HS_4EC600 *)(hero_us + slot * 0x50))->b19) == 0) {
            changed = 0;
        }
        /* A gadget waits until its class has streamed in */
        if (slot == 0) {
            if (changed != 0) {
                ((HeroItemSwitchState *)hero_us)->pending_gadget = ((HeroItemSwitchState *)hero_us)->item[slot];
                changed = 0;
            }
            if (((HeroItemSwitchState *)hero_us)->pending_gadget != 0) {
                s32 gadget = ((Row_4EC600 *)weapon_table_l01_us)[item_weapon_rows_us[((HeroItemSwitchState *)hero_us)->pending_gadget]].gadget;

                if (func_00395E18(gadget) == 0) {
                    func_00395C48(gadget);
                } else {
                    changed = 1;
                    ((HeroItemSwitchState *)hero_us)->item[slot] = ((HeroItemSwitchState *)hero_us)->pending_gadget;
                    ((HeroItemSwitchState *)hero_us)->pending_gadget = 0;
                }
            }
        }
        if (changed != 0) {
            ((HS_4EC600 *)(hero_us + slot * 0x50))->held_frames = 3;
            hero_glance_reset();
            ((HeroItemSwitchState *)hero_us)->idle_timer = func_0037E208(0x32, 0x5A);
            hero_item_layer_trigger_us(((HeroItemSwitchState *)hero_us)->item[slot]);
            if (((HeroItemSwitchState *)hero_us)->firing != 0) {
                hero_fire_stop();
            }
            if (slot == 0) {
                if (((HeroItemSwitchState *)hero_us)->item[0] == 9) {
                    ((G_4EC600 *)player_bolts_us)->wrench_out = 1;
                } else {
                    ((G_4EC600 *)player_bolts_us)->wrench_out = 0;
                    switch (((HeroItemSwitchState *)hero_us)->item[0]) {
                    case 0x6F:
                        ((HeroItemSwitchState *)hero_us)->look_cam_range = 120.0f;
                        break;
                    case 0x2F:
                        ((HeroItemSwitchState *)hero_us)->look_cam_range = 33.0f;
                        break;
                    case 0x27:
                        ((HeroItemSwitchState *)hero_us)->look_cam_range = 20.0f;
                        break;
                    case 0x37:
                        ((HeroItemSwitchState *)hero_us)->look_cam_range = 20.0f;
                        break;
                    case 0x3F:
                        ((HeroItemSwitchState *)hero_us)->look_cam_range = 80.0f;
                        break;
                    case 0x4F:
                        ((HeroItemSwitchState *)hero_us)->look_cam_range = 80.0f;
                        break;
                    case 0x87:
                        ((HeroItemSwitchState *)hero_us)->look_cam_range = 40.0f;
                        break;
                    case 0x97:
                        ((HeroItemSwitchState *)hero_us)->look_cam_range = 60.0f;
                        break;
                    default:
                        ((HeroItemSwitchState *)hero_us)->look_cam_range = 60.0f;
                        break;
                    }
                }
            }
            if (slot == 3) {
                if (((HeroItemSwitchState *)hero_us)->slot[3].item == 3) {
                    ((G_4EC600 *)player_bolts_us)->b31 = 1;
                } else {
                    ((G_4EC600 *)player_bolts_us)->b31 = 0;
                }
            }
            ((HS_4EC600 *)(hero_us + slot * 0x50))->b1A = 0;
            ((HeroItemSwitchState *)hero_us)->request[slot] = 0;
            ((HeroItemSwitchState *)hero_us)->wrench_request = 0;
            ((HeroItemSwitchState *)hero_us)->gun_request = 0;
            held = ((HeroItemSwitchState *)hero_us)->item[slot];
            if (slot == 0
                && ((Row_4EC600 *)weapon_table_l01_us)[item_weapon_rows_us[held]].hold_type
                       != ((HeroItemSwitchState *)hero_us)->hold_type) {
                if (((HeroItemSwitchState *)hero_us)->hold_layer[0] != 0) {
                    *(s32 *)(((HeroItemSwitchState *)hero_us)->hold_layer[0] + 0x34) = 1;
                }
                if (((HeroItemSwitchState *)hero_us)->hold_layer[1] != 0) {
                    *(s32 *)(((HeroItemSwitchState *)hero_us)->hold_layer[1] + 0x34) = 1;
                }
            }
            if (((HS_4EC600 *)(hero_us + slot * 0x50))->moby != 0
                && ((Moby_4EC600 *)((HS_4EC600 *)(hero_us + slot * 0x50))->moby)->cls[0xC] >= 3) {
                func_003BE4F0(((HS_4EC600 *)(hero_us + slot * 0x50))->moby, 2, 0, 2);
            }
            if (((HS_4EC600 *)(hero_us + slot * 0x50))->back_moby != 0 && slot != 3
                && ((Moby_4EC600 *)((HS_4EC600 *)(hero_us + slot * 0x50))->back_moby)->cls[0xC] >= 3) {
                func_003BE4F0(((HS_4EC600 *)(hero_us + slot * 0x50))->back_moby, 2, 0, 2);
            }
            ((HS_4EC600 *)(hero_us + slot * 0x50))->hand_state = 3;
        }
        if (slot == 2 && equipped_suit_us[0] == 0 && ((HeroItemSwitchState *)hero_us)->slot[2].moby == 0) {
            ((HeroItemSwitchState *)hero_us)->request[2] = 0x17;
        }
    }
}
/* localdecomp:end func_L01_004E8830 */
