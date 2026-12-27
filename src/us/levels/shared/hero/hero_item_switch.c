#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"
extern u8 D_00142CAE[];
extern struct Hero hero_us;
extern u8 *hero_pad_us;
#include "vu0.h"
#include "vu0.h"
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
#include "vu0.h"
extern void hero_glance_reset(void);
#include "vu0.h"
extern void hero_fire_stop(void);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 equipped_gun_us[2];
extern s32 equipped_suit_us[2];
extern u8 player_bolts_us[];
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/hero_types.h"
#include "structs/pad.h"

/* localdecomp:start func_L01_004E8830 */
extern u8 item_flags_us[];
extern u8 gravity_boots_owned_us[];
extern s32 hero_hand_blocks_firing(void);
extern s32 hero_camera_allowed(void);
extern s32 skin_get_us(void);
extern s32 hero_can_enable_item_30(void);
extern void hero_item_layer_trigger_us(s32 a0);
extern s32 rand_int_us();
extern s32 fast_subtract_rotations_cf(void *);
extern s32 gadget_is_ready_us(s32);
extern void gadget_prefetch_us(s32);
extern void shield_charger_fire_us(s32);
extern void moby_anim_blend_us(u8 *, s32, s32, s32);

/* One of the hero's seven item slots (0 the hand, 1..6 the back, suit, boots and others) */
typedef struct {
    u8 *moby;
    u8 *back_moby;
    u8 pad8[0x19 - 0x8];
    u8 unk_19;
    u8 unk_1A;
    u8 pad1B;
    u8 unk_1C;
    u8 unk_1D;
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
    s16 unk_368;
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
    u8 unk_25E8;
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
    u8 unk_2878;
    u8 pad2879[0x2888 - 0x2879];
    s16 unk_2888;
    s16 unk_288A;
    s16 guise_timer;
    u8 pad288E[0x28C9 - 0x288E];
    u8 unk_28C9;
    u8 unk_28CA;
} HeroItemSwitchState;
typedef struct {
    u8 pad0;
    u8 kind;
    u8 pad2[0x10 - 0x2];
    s32 gadget;
    u8 pad14[0x18 - 0x14];
    s32 hold_type;
    u8 pad1C[0x20 - 0x1C];
    s32 unk_20;
    u8 pad24[0xF0 - 0x24];
} Row;

/*
 * Brings out the item asked for in slot `slot`: Square the wrench, Circle the equipped gun, L2+R2
 * with the wrench out the gun when its lock-on mod is set; then the requests, the slot's change
 * and the per-gun camera range.
 */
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
        if (hero_us.item_select_blocked != 0 && hero_us.item_slots[0].item != 9) {
            hero_us.was_flag = 0;
            hero_us.unk_25E6 = 1;
        }
    }
    if (slot == 0) {
        if (hero_us.item_select_blocked != 0 && hero_us.item_slots[0].item == 9) {
            if (hero_us.state == 0xB0) {
                hero_us.pending_item_0 = 0;
            }
            if (hero_us.pending_item_0 == 0x16) {
                shield_charger_fire_us(((Row *)weapon_table_l01_us)[item_weapon_rows_us[0x16]].kind);
                hero_us.pending_item_0 = 0;
            }
        }
    }
    if (hero_us.no_firing != 0 && slot == 0
        && (hero_us.unk_25E6 == 0 || hero_us.item_slots[0].item == 9)) {
        hero_us.unk_25E6 = 0;
    } else if (hero_us.unk_28C9 != 0 && slot == 0
        && (hero_us.unk_25E6 == 0 || hero_us.item_slots[0].item == 9)) {
        hero_us.unk_25E6 = 0;
    } else {
        changed = 0;
        /* Square: the wrench */
        if (pad_pressed_within(0x80, 3, 0, 0) != 0 || hero_us.unk_25E6 != 0) {
            if (slot == 0 && hero_us.item_slots[0].item != 9 && hero_us.unk_28CA[0] == 0) {
                if (hero_us.unk_25E6 != 0) {
                    s32 gun = hero_us.item_slots[0].item;

                    if (gun != 0 && gun != 0x1E && gun != 0x16) {
                        hero_us.remembered_gun = gun;
                    }
                }
                ((HeroItemSwitchState *)(&hero_us))->item[slot] = 9;
                changed = 1;
            }
        }
        hero_us.unk_28CA[0] = 0;
        if (hero_us.was_flag != 0) {
            s32 gun = hero_us.item_slots[0].item;

            if (gun != 0xB && hero_us.selected_item_0 != 0xB) {
                if (gun != 0) {
                    hero_us.remembered_gun = gun;
                }
                hero_us.selected_item_0 = 0xB;
                changed = 1;
            }
        }
        if (((HeroItemSwitchState *)(&hero_us))->item[slot] == 9 && changed != 0 && hero_us.zipline_found != 0
            && hero_us.item_slots[0].item != 0 && hero_us.item_slots[0].item != 9) {
            hero_us.remembered_gun = hero_us.item_slots[0].item;
        }
        /* Circle (or R1): the equipped gun; L2+R2 with the lock-on mod */
        if (slot == 0) {
            locked = 0;
            if (hero_us.item_slots[0].item == 9 && equipped_gun_us[0] != 0
                && (((flag_bits = item_flags_us[equipped_gun_us[0]]) >> 5) & 1) == 1
                && (((struct Pad *)hero_pad_us)->held & 3) == 3) {
                if ((((struct Pad *)hero_pad_us)->pressed & 3) != 0) {
                    locked = 1;
                }
            }
            if ((((struct Pad *)hero_pad_us)->pressed & 0x20) != 0
                || ((((struct Pad *)hero_pad_us)->pressed & 8) != 0 && hero_camera_allowed() != 0) || locked != 0) {
                if (hero_us.item_select_blocked == 0 && hero_us.was_flag == 0
                    && hero_us.item_slots[0].item != equipped_gun_us[slot] && equipped_gun_us[slot] != 0) {
                    changed = 1;
                    ((HeroItemSwitchState *)(&hero_us))->item[slot] = equipped_gun_us[slot];
                }
            }
        }
        busy = 0;
        if (((HeroItemSwitchView *)player_bolts_us)->unk_40 == 4 || skin_get_us() > 0) {
            busy = 1;
        }
        if (slot == 1 && busy == 0) {
            if (hero_us.state_type == 0xF && D_00142CAE[0] != 0
                && (equipped_gun_us[1] != 0xE || ((HS_4EC600 *)(((u8 *)&hero_us) + slot * 0x50))->item == 0)) {
                hero_us.pending_item_1 = 0xE;
                if (((HS_4EC600 *)(((u8 *)&hero_us) + slot * 0x50))->item == 0) {
                    ((HeroItemSwitchState *)(&hero_us))->remembered[slot] = 0xCC;
                } else {
                    ((HeroItemSwitchState *)(&hero_us))->remembered[slot] = ((HS_4EC600 *)(((u8 *)&hero_us) + slot * 0x50))->item;
                }
            }
            if (hero_us.walk_slow_flag != 0 && gravity_boots_owned_us[0] != 0
                && (equipped_gun_us[1] != 0xD || ((HS_4EC600 *)(((u8 *)&hero_us) + slot * 0x50))->item == 0)) {
                hero_us.pending_item_1 = 0xD;
                if (((HS_4EC600 *)(((u8 *)&hero_us) + slot * 0x50))->item != 0) {
                    ((HeroItemSwitchState *)(&hero_us))->remembered[slot] = ((HS_4EC600 *)(((u8 *)&hero_us) + slot * 0x50))->item;
                } else {
                    ((HeroItemSwitchState *)(&hero_us))->remembered[slot] = 0xCC;
                }
            }
        }
        if (slot == 2) {
            struct Moby *moby = hero_us.item_slots[2].moby;

            if (moby != 0) {
                if (hero_us.state_type == 0x11 || hero_us.state == 0x78
                    || hero_us.state == 0x6C || hero_us.state == 0x84
                    || hero_us.unk_2878[0] != 0) {
                    ((struct Moby *)((HS_4EC600 *)(((u8 *)&hero_us) + slot * 0x50))->moby)->bangles = 1;
                } else {
                    moby->bangles = 0;
                }
            }
        }
        forced = 0;
        if (slot == 3) {
            if (hero_hand_blocks_firing() != 0 || hero_us.state == 0x12) {
                if (equipped_suit_us[1] != 4 && hero_us.item_slots[3].item != 4) {
                    hero_us.saved_item_3 = hero_us.item_slots[3].item;
                    forced = 1;
                    hero_us.pending_item_3 = 4;
                }
            } else if (hero_us.item_slots[3].item == 4 && hero_us.saved_item_3 != 0) {
                hero_us.restore_item_3 = 1;
            }
            if (hero_us.state == 8 && equipped_gun_us[slot] == 4) {
                if (((HeroItemSwitchView *)player_bolts_us)->unk_31 != 0) {
                    ((HeroItemSwitchState *)(&hero_us))->request[slot] = 3;
                } else {
                    ((HeroItemSwitchState *)(&hero_us))->request[slot] = 2;
                }
            }
        }
        /* Put back the remembered item */
        if (((HeroItemSwitchState *)(&hero_us))->restore[slot] != 0) {
            ((HeroItemSwitchState *)(&hero_us))->restore[slot] = 0;
            v = ((HeroItemSwitchState *)(&hero_us))->remembered[slot];
            if (v != 0 && v != ((HS_4EC600 *)(((u8 *)&hero_us) + slot * 0x50))->item) {
                s32 item = v;

                if (v == 0xCC) {
                    item = 0;
                }

                if (v != 9) {
                    equipped_gun_us[slot] = item;
                }
                ((HeroItemSwitchState *)(&hero_us))->item[slot] = item;
                ((HeroItemSwitchState *)(&hero_us))->remembered[slot] = 0;
                if (slot == 0) {
                    ((Row *)weapon_table_l01_us)[item_weapon_rows_us[((HeroItemSwitchState *)(&hero_us))->item[0]]].unk_20 = 0x20;
                }
                changed = 1;
            }
        }
        if (((HeroItemSwitchState *)(&hero_us))->request[slot] == 0x1E) {
            if (hero_can_enable_item_30() != 0) {
                if (hero_us.guise_timer == 0) {
                    hero_us.unk_2888 = 1;
                    hero_us.guise_timer = 0x12;
                    hero_us.scale_step = 1;
                }
                changed = 1;
            }
            ((HeroItemSwitchState *)(&hero_us))->request[slot] = 0;
        }
        if (((HeroItemSwitchState *)(&hero_us))->request[slot] == 0x16) {
            shield_charger_fire_us(((Row *)weapon_table_l01_us)[item_weapon_rows_us[0x16]].kind);
            ((HeroItemSwitchState *)(&hero_us))->request[slot] = 0;
        }
        if (((HeroItemSwitchState *)(&hero_us))->request[slot] != 0) {
            if (((HeroItemSwitchState *)(&hero_us))->request[slot] != ((HeroItemSwitchState *)(&hero_us))->item[slot]) {
                if (slot == 1
                    && (hero_us.gravity_boots_on == 0 || hero_us.pending_item_1 == 0xD)
                    && hero_us.saved_item_1 == 0) {
                    ((HeroItemSwitchView *)player_bolts_us)->unk_4C = hero_us.pending_item_1;
                    if (((HeroItemSwitchView *)player_bolts_us)->unk_4C == 0xCC) {
                        ((HeroItemSwitchView *)player_bolts_us)->unk_4C = 0;
                    }
                }
                req = ((HeroItemSwitchState *)(&hero_us))->request[slot];
                if (req == 0xCC) {
                    ((HeroItemSwitchState *)(&hero_us))->item[slot] = 0;
                    equipped_gun_us[slot] = 0;
                } else {
                    ((HeroItemSwitchState *)(&hero_us))->item[slot] = req;
                    if (forced == 0 || req != 4) {
                        equipped_gun_us[slot] = req;
                    }
                    if (slot == 0) {
                        ((Row *)weapon_table_l01_us)[item_weapon_rows_us[((HeroItemSwitchState *)(&hero_us))->item[0]]].unk_20 = 0x20;
                    }
                }
                changed = 1;
            } else {
                ((HeroItemSwitchState *)(&hero_us))->request[slot] = 0;
            }
        }
        if (((HS_4EC600 *)(((u8 *)&hero_us) + slot * 0x50))->b1C == 2) {
            changed = 0;
        }
        if (((HS_4EC600 *)(((u8 *)&hero_us) + slot * 0x50))->b1C == 1 && ((HS_4EC600 *)(((u8 *)&hero_us) + slot * 0x50))->b19 == 0) {
            ((HS_4EC600 *)(((u8 *)&hero_us) + slot * 0x50))->b19 = ((HS_4EC600 *)(((u8 *)&hero_us) + slot * 0x50))->b1D;
        }
        if (fast_subtract_rotations_cf(&((HS_4EC600 *)(((u8 *)&hero_us) + slot * 0x50))->b19) == 0) {
            changed = 0;
        }
        /* A gadget waits until its class has streamed in */
        if (slot == 0) {
            if (changed != 0) {
                hero_us.unk_2668 = ((HeroItemSwitchState *)(&hero_us))->item[slot];
                changed = 0;
            }
            if (hero_us.unk_2668 != 0) {
                s32 gadget = ((Row *)weapon_table_l01_us)[item_weapon_rows_us[((HeroItemSwitchState *)(&hero_us))->pending_gadget]].gadget;

                if (gadget_is_ready_us(gadget) == 0) {
                    gadget_prefetch_us(gadget);
                } else {
                    changed = 1;
                    ((HeroItemSwitchState *)(&hero_us))->item[slot] = hero_us.unk_2668;
                    hero_us.unk_2668 = 0;
                }
            }
        }
        if (changed != 0) {
            ((HS_4EC600 *)(((u8 *)&hero_us) + slot * 0x50))->held_frames = 3;
            hero_glance_reset();
            hero_us.idle_timer = rand_int_us(0x32, 0x5A);
            hero_item_layer_trigger_us(((HeroItemSwitchState *)(&hero_us))->item[slot]);
            if (hero_us.firing != 0) {
                hero_fire_stop();
            }
            if (slot == 0) {
                if (hero_us.selected_item_0 == 9) {
                    ((HeroItemSwitchView *)player_bolts_us)->wrench_out = 1;
                } else {
                    ((HeroItemSwitchView *)player_bolts_us)->wrench_out = 0;
                    switch (hero_us.selected_item_0) {
                    case 0x6F:
                        hero_us.look_cam_range = 120.0f;
                        break;
                    case 0x2F:
                        hero_us.look_cam_range = 33.0f;
                        break;
                    case 0x27:
                        hero_us.look_cam_range = 20.0f;
                        break;
                    case 0x37:
                        hero_us.look_cam_range = 20.0f;
                        break;
                    case 0x3F:
                        hero_us.look_cam_range = 80.0f;
                        break;
                    case 0x4F:
                        hero_us.look_cam_range = 80.0f;
                        break;
                    case 0x87:
                        hero_us.look_cam_range = 40.0f;
                        break;
                    case 0x97:
                        hero_us.look_cam_range = 60.0f;
                        break;
                    default:
                        hero_us.look_cam_range = 60.0f;
                        break;
                    }
                }
            }
            if (slot == 3) {
                if (hero_us.item_slots[3].item == 3) {
                    ((HeroItemSwitchView *)player_bolts_us)->unk_31 = 1;
                } else {
                    ((HeroItemSwitchView *)player_bolts_us)->unk_31 = 0;
                }
            }
            ((HS_4EC600 *)(((u8 *)&hero_us) + slot * 0x50))->b1A = 0;
            ((HeroItemSwitchState *)(&hero_us))->request[slot] = 0;
            hero_us.unk_25E6 = 0;
            hero_us.was_flag = 0;
            held = ((HeroItemSwitchState *)(&hero_us))->item[slot];
            if (slot == 0
                && ((Row *)weapon_table_l01_us)[item_weapon_rows_us[held]].hold_type
                       != hero_us.hold_type) {
                if (hero_us.hold_layers[0] != 0) {
                    hero_us.hold_layers[0]->leaving = 1;
                }
                if (hero_us.hold_layers[1] != 0) {
                    hero_us.hold_layers[1]->leaving = 1;
                }
            }
            if (((HS_4EC600 *)(((u8 *)&hero_us) + slot * 0x50))->moby != 0
                && ((u8 *)((struct Moby *)((HS_4EC600 *)(((u8 *)&hero_us) + slot * 0x50))->moby)->pclass)[0xC] >= 3) {
                moby_anim_blend_us(((HS_4EC600 *)(((u8 *)&hero_us) + slot * 0x50))->moby, 2, 0, 2);
            }
            if (((HS_4EC600 *)(((u8 *)&hero_us) + slot * 0x50))->back_moby != 0 && slot != 3
                && ((u8 *)((struct Moby *)((HS_4EC600 *)(((u8 *)&hero_us) + slot * 0x50))->back_moby)->pclass)[0xC] >= 3) {
                moby_anim_blend_us(((HS_4EC600 *)(((u8 *)&hero_us) + slot * 0x50))->back_moby, 2, 0, 2);
            }
            ((HS_4EC600 *)(((u8 *)&hero_us) + slot * 0x50))->hand_state = 3;
        }
        if (slot == 2 && equipped_suit_us[0] == 0 && hero_us.item_slots[2].moby == 0) {
            hero_us.pending_item_2 = 0x17;
        }
    }
}
/* localdecomp:end func_L01_004E8830 */
