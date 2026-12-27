#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/pickups/vendor_buy.h"
#include "structs/weapon.h"
#include "structs/globals_gameplay.h"
#include "structs/pad.h"
#include "structs/gameplay_types.h"


/* declared by functions of L01_004BA278.c, which this file was cut from */
extern u8 item_weapon_rows[];
extern s32 text_get(s32);

/* localdecomp:start func_L01_004BC0F8 */
typedef struct {
    u8 pad0[0x28];
    void *sound;
    u8 pad2C[0x30];
    s32 mode;
    u8 pad60[8];
    s32 equipped;
    u8 pad6C[12];
    s32 previous;
    u8 pad7C[4];
    s32 selected;
    s32 state;
    u8 pad88[0xB8];
    struct VendorScreenSlots slots[76];
    u8 pad730[16];
    s32 count;
    u8 pad744[16];
    s32 allCost;
    u8 pad758[28];
    s32 changed;
} VendorBuyMenu;
extern VendorBuyMenu vendor_screen;
extern struct WeaponRow weapon_table_l01[];
extern u8 item_owned[];
extern s32 item_ammo[];
extern s32 player_bolts[];
extern struct Pad *hero_pad;
extern s32 D_L01_001E0F78;
extern s32 vendor_left_hold_frames;
extern s32 vendor_right_hold_frames;
extern s32 vendor_prev_pressed_buttons;
extern s32 vendor_round_count;
extern s32 moby_play_sound(s32, s32, void *);
extern void vendor_set_message(s32 a0);
extern void vendor_weapon_list(s32);
extern void vendor_preview(void);
extern s32 vendor_price(void);
extern s32 ammo_add(s32, s32);
extern void item_give(s32);
extern s32 hero_item_request(s32);
extern s32 weapon_buy_mega(s32);
extern void func_L01_0041BE20_004BC0F8(s32);
extern void set_animation_parameter_copy(s32, s32);
extern void hud_weapon_show(s32);

/* Runs the weapons-mode purchase steps: opens the confirm prompt, lets Left and Right choose how
   many rounds to buy, then charges the bolts and gives the ammo, weapon or Mega upgrade. The
   last special row instead refills the ammo of every owned weapon. */
void vendor_buy(u8 *confirmed, u8 *quantity) {
    s32 i;
    s32 accepted;
    s32 price;
    s32 id;
    s32 left;
    s32 total;
    s32 unit;
    s32 amount;

    if (vendor_screen.state == 1) {
        if (vendor_screen.slots[vendor_screen.selected].all == 1) {
            if (vendor_screen.allCost <= 0) {
                moby_play_sound(2, 17, vendor_screen.sound);
                return;
            }
            accepted = 0;
            if (hero_pad->menu_pressed & 0x40) {
                for (i = 0; i < 156; i++) {
                    if (item_owned[i]) {
                        struct WeaponRow *info = &weapon_table_l01[item_weapon_rows[i]];
                        if (info->round_price) {
                            if (vendor_screen.mode && (i == 16 || i == 17 || i == 19 || i == 21 || i == 22)) {
                                continue;
                            }
                            if (item_ammo[i] < info->max_ammo) {
                                item_ammo[i] = info->max_ammo;
                            }
                        }
                    }
                }
                player_bolts[0] -= vendor_screen.allCost;
                D_L01_001E0F78 = 100;
                accepted = 1;
            } else if (hero_pad->menu_pressed & 0x10) {
                accepted = 1;
                moby_play_sound(0, 17, vendor_screen.sound);
            }
            vendor_set_message(text_get(0x17A));
            vendor_weapon_list(0);
            moby_play_sound(7, 17, vendor_screen.sound);
            if (accepted) {
                vendor_screen.state = 0;
                vendor_preview();
            }
        } else {
            struct WeaponRow *info;
            s32 room;

            info = &weapon_table_l01[item_weapon_rows[vendor_screen.slots[vendor_screen.selected].item_weapon_row_index]];
            if (info->round_price) {
                vendor_round_count = player_bolts[0] / info->round_price;
            } else {
                vendor_round_count = 0;
            }
            room = (weapon_table_l01 + *(item_weapon_rows + vendor_screen.slots[vendor_screen.selected].item_weapon_row_index))->max_ammo - item_ammo[vendor_screen.slots[vendor_screen.selected].item_weapon_row_index];
            if (room < vendor_round_count) {
                vendor_round_count = room;
            }
            *confirmed = 0;
            *quantity = 0;
            if (vendor_screen.slots[vendor_screen.selected].ammo == 1
                && item_ammo[vendor_screen.slots[vendor_screen.selected].item_weapon_row_index]
                    >= weapon_table_l01[item_weapon_rows[vendor_screen.slots[vendor_screen.selected].item_weapon_row_index]].max_ammo) {
                moby_play_sound(2, 17, vendor_screen.sound);
            } else if (vendor_screen.slots[vendor_screen.selected].ammo == 1) {
                if (player_bolts[0] < (weapon_table_l01 + item_weapon_rows[vendor_screen.slots[vendor_screen.selected].item_weapon_row_index])->round_price) {
                    moby_play_sound(2, 17, vendor_screen.sound);
                } else {
                    *quantity = 1;
                }
            } else {
                price = vendor_price();
                if (player_bolts[0] < price) {
                    moby_play_sound(2, 0, vendor_screen.sound);
                }
            }
            vendor_screen.state = 2;
        }
    } else if (vendor_screen.state == 2) {
        if (*quantity == 1) {
            if ((hero_pad->menu_pressed & 0x8000) || (vendor_left_hold_frames >= 16 && !(vendor_left_hold_frames & 7)) || vendor_left_hold_frames >= 48) {
                if (vendor_round_count >= 2) {
                    vendor_round_count = vendor_round_count - 1;
                    if (!(vendor_left_hold_frames & 3) || vendor_left_hold_frames < 16) {
                        moby_play_sound(1, 17, vendor_screen.sound);
                    }
                }
            }
            if ((hero_pad->menu_pressed & 0x2000) || (vendor_right_hold_frames >= 16 && !(vendor_right_hold_frames & 7)) || vendor_right_hold_frames >= 48) {
                struct WeaponRow *info;
                u16 cost;
                s32 limit;
                s32 room;

                info = &weapon_table_l01[item_weapon_rows[vendor_screen.slots[vendor_screen.selected].item_weapon_row_index]];
                if (info->round_price) {
                    cost = info->round_price;
                    limit = player_bolts[0] / cost;
                    room = info->max_ammo - item_ammo[vendor_screen.slots[vendor_screen.selected].item_weapon_row_index];
                    if (room < limit) {
                        limit = room;
                    }
                    if (vendor_round_count < limit) {
                        vendor_round_count = vendor_round_count + 1;
                        if (!(vendor_right_hold_frames & 3) || vendor_right_hold_frames < 16) {
                            moby_play_sound(1, 17, vendor_screen.sound);
                        }
                    }
                }
            }
        }
        if ((hero_pad->menu_pressed & 0x10) && !(vendor_prev_pressed_buttons & 0x10)) {
            *confirmed = 0;
            vendor_screen.state = 4;
        } else if ((hero_pad->menu_pressed & 0x40) && !(vendor_prev_pressed_buttons & 0x40)) {
            *confirmed = 1;
            vendor_screen.state = 4;
        }
    } else if (vendor_screen.state == 4) {
        if (*confirmed == 1) {
            if (vendor_screen.slots[vendor_screen.selected].ammo == 1) {
                struct WeaponRow *info = &weapon_table_l01[item_weapon_rows[vendor_screen.slots[vendor_screen.selected].item_weapon_row_index]];

                total = info->round_price * vendor_round_count;
            } else {
                total = vendor_price();
            }
            if (player_bolts[0] < total
                && (weapon_table_l01 + item_weapon_rows[vendor_screen.slots[vendor_screen.selected].item_weapon_row_index])->max_ammo
                    <= item_ammo[vendor_screen.slots[vendor_screen.selected].item_weapon_row_index]) {
                moby_play_sound(0, 17, vendor_screen.sound);
            } else if (vendor_screen.slots[vendor_screen.selected].ammo == 1) {
                if (item_ammo[vendor_screen.slots[vendor_screen.selected].item_weapon_row_index] < (weapon_table_l01 + item_weapon_rows[vendor_screen.slots[vendor_screen.selected].item_weapon_row_index])->max_ammo) {
                    if (!vendor_screen.mode) {
                        amount = (weapon_table_l01 + item_weapon_rows[vendor_screen.slots[vendor_screen.selected].item_weapon_row_index])->round_price * vendor_round_count;
                    } else {
                        amount = (weapon_table_l01 + item_weapon_rows[vendor_screen.slots[vendor_screen.selected].item_weapon_row_index])->round_price_kind4 * vendor_round_count;
                    }
                    if (player_bolts[0] >= amount) {
                        if (item_ammo[vendor_screen.slots[vendor_screen.selected].item_weapon_row_index] > (weapon_table_l01 + item_weapon_rows[vendor_screen.slots[vendor_screen.selected].item_weapon_row_index])->max_ammo) {
                            item_ammo[vendor_screen.slots[vendor_screen.selected].item_weapon_row_index]
                                = (weapon_table_l01 + item_weapon_rows[vendor_screen.slots[vendor_screen.selected].item_weapon_row_index])->max_ammo;
                        }
                        left = vendor_round_count;
                        left -= ammo_add(vendor_screen.slots[vendor_screen.selected].item_weapon_row_index, left);
                        if (!vendor_screen.mode) {
                            unit = weapon_table_l01[item_weapon_rows[vendor_screen.slots[vendor_screen.selected].item_weapon_row_index]].round_price;
                        } else {
                            unit = weapon_table_l01[item_weapon_rows[vendor_screen.slots[vendor_screen.selected].item_weapon_row_index]].round_price_kind4;
                        }
                        player_bolts[0] -= unit * left;
                        vendor_weapon_list(0);
                        vendor_set_message(text_get(0x17A));
                        moby_play_sound(7, 17, vendor_screen.sound);
                    } else {
                        vendor_set_message(text_get(0x17B));
                        moby_play_sound(0, 17, vendor_screen.sound);
                    }
                } else {
                    moby_play_sound(0, 17, vendor_screen.sound);
                }
            } else {
                price = vendor_price();
                if (player_bolts[0] >= price) {
                    id = vendor_screen.slots[vendor_screen.selected].item_weapon_row_index;
                    if (!vendor_screen.slots[vendor_screen.selected].unk_11) {
                        item_give(id);
                        hero_item_request(id);
                    }
                    vendor_screen.equipped = id;
                    if (vendor_screen.slots[vendor_screen.selected].unk_10) {
                        vendor_screen.changed = 1;
                    }
                    if (vendor_screen.slots[vendor_screen.selected].unk_11) {
                        weapon_buy_mega(vendor_screen.slots[vendor_screen.selected].item_weapon_row_index);
                    }
                    func_L01_0041BE20_004BC0F8(vendor_screen.equipped);
                    player_bolts[0] -= price;
                    vendor_weapon_list(0);
                    if (vendor_screen.previous != -1) {
                        set_animation_parameter_copy(vendor_screen.previous, 0);
                    }
                    vendor_screen.previous = -1;
                    if (vendor_screen.slots[vendor_screen.selected].ammo == 1) {
                        hud_weapon_show(15000000);
                    } else if (vendor_screen.count - 1 < vendor_screen.selected) {
                        vendor_screen.selected = vendor_screen.count - 1;
                    }
                    vendor_set_message(text_get(0x17A));
                    moby_play_sound(7, 17, vendor_screen.sound);
                } else {
                    vendor_set_message(text_get(0x17B));
                    moby_play_sound(0, 17, vendor_screen.sound);
                }
            }
        } else {
            moby_play_sound(0, 17, vendor_screen.sound);
        }
        vendor_screen.state = 0;
    }
}
/* localdecomp:end func_L01_004BC0F8 */
