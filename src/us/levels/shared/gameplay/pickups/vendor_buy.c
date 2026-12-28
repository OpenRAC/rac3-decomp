#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/pad.h"
#include "structs/hero.h"

extern u8 item_weapon_rows_us[];
extern s32 text_get_us(s32);

/* localdecomp:start func_L01_004B8560 */
typedef struct {
    s32 item_weapon_row_index;
    u8 ammo;
    u8 pad5[11];
    u8 b16;
    u8 b17;
    u8 all;
    u8 pad19;
} VendorBuySlot;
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
    VendorBuySlot slots[76];
    u8 pad730[16];
    s32 count;
    u8 pad744[16];
    s32 allCost;
    u8 pad758[28];
    s32 changed;
} VendorBuyMenu;
typedef struct {
    u8 pad0[0x84];
    u16 cost;
    u16 altCost;
    u8 pad88[2];
    u16 max;
    u8 pad8C[0x64];
} VendorAmmoInfo;
extern VendorBuyMenu D_L01_00244740_004B8560;
extern VendorAmmoInfo D_L01_002C5640_004B8560[];
extern u8 item_owned_us[];
extern s32 item_ammo_us[];
extern s32 D_00142660_004B8560[];
extern struct Pad *D_001D52FC_004B8560;
extern s32 D_L01_001E0FF8;
extern s32 D_L01_001E1008_004B8560;
extern s32 vendor_right_hold_frames_us;
extern s32 vendor_prev_pressed_buttons_us;
extern s32 vendor_round_count_us;
extern s32 moby_play_sound_us(s32, s32, void *);
extern void vendor_set_message(s32 a0);
extern void vendor_weapon_list(s32);
extern void vendor_preview(void);
extern s32 vendor_price(void);
extern s32 ammo_add(s32, s32);
extern void item_give(s32);
extern void hero_item_request(s32);
extern void weapon_buy_mega(s32);
extern void func_L01_00419710_004B8560(s32);
extern void func_0038ED78(s32, s32);
extern void hud_weapon_show(s32);

/* Runs the weapons-mode purchase steps: opens the confirm prompt, lets Left and Right choose how
   many rounds to buy, then charges the bolts and gives the ammo, weapon or Mega upgrade. The last
   special row instead refills the ammo of every owned weapon. */
void vendor_buy_us(u8 *confirmed, u8 *quantity) {
    s32 i;
    s32 accepted;
    s32 price;
    s32 id;
    s32 left;
    s32 total;
    s32 unit;
    s32 amount;

    if (D_L01_00244740_004B8560.state == 1) {
        if (D_L01_00244740_004B8560.slots[D_L01_00244740_004B8560.selected].all == 1) {
            if (D_L01_00244740_004B8560.allCost <= 0) {
                moby_play_sound_us(2, 17, D_L01_00244740_004B8560.sound);
                return;
            }
            accepted = 0;
            if (D_001D52FC_004B8560->menu_pressed & PAD_CONFIRM) {
                for (i = 0; i < 156; i++) {
                    if (item_owned_us[i]) {
                        VendorAmmoInfo *info = &D_L01_002C5640_004B8560[item_weapon_rows_us[i]];
                        if (info->cost) {
                            if (D_L01_00244740_004B8560.mode && (i == 16 || i == 17 || i == 19 || i == 21 || i == 22)) {
                                continue;
                            }
                            if (item_ammo_us[i] < info->max) {
                                item_ammo_us[i] = info->max;
                            }
                        }
                    }
                }
                D_00142660_004B8560[0] -= D_L01_00244740_004B8560.allCost;
                D_L01_001E0FF8 = 120;
                accepted = 1;
            } else if (D_001D52FC_004B8560->menu_pressed & 0x10) {
                accepted = 1;
                moby_play_sound_us(0, 17, D_L01_00244740_004B8560.sound);
            }
            vendor_set_message(text_get_us(0x17A));
            vendor_weapon_list(0);
            moby_play_sound_us(7, 17, D_L01_00244740_004B8560.sound);
            if (accepted) {
                D_L01_00244740_004B8560.state = 0;
                vendor_preview();
            }
        } else {
            VendorAmmoInfo *info;
            s32 n;

            info = &D_L01_002C5640_004B8560[item_weapon_rows_us[D_L01_00244740_004B8560.slots[D_L01_00244740_004B8560.selected].item_weapon_row_index]];
            if (info->cost) {
                vendor_round_count_us = D_00142660_004B8560[0] / info->cost;
            } else {
                vendor_round_count_us = 0;
            }
            n = (D_L01_002C5640_004B8560 + *(item_weapon_rows_us + D_L01_00244740_004B8560.slots[D_L01_00244740_004B8560.selected].item_weapon_row_index))->max - item_ammo_us[D_L01_00244740_004B8560.slots[D_L01_00244740_004B8560.selected].item_weapon_row_index];
            if (n < vendor_round_count_us) {
                vendor_round_count_us = n;
            }
            *confirmed = 0;
            *quantity = 0;
            if (D_L01_00244740_004B8560.slots[D_L01_00244740_004B8560.selected].ammo == 1
                && item_ammo_us[D_L01_00244740_004B8560.slots[D_L01_00244740_004B8560.selected].item_weapon_row_index]
                    >= D_L01_002C5640_004B8560[item_weapon_rows_us[D_L01_00244740_004B8560.slots[D_L01_00244740_004B8560.selected].item_weapon_row_index]].max) {
                moby_play_sound_us(2, 17, D_L01_00244740_004B8560.sound);
            } else if (D_L01_00244740_004B8560.slots[D_L01_00244740_004B8560.selected].ammo == 1) {
                if (D_00142660_004B8560[0] < (D_L01_002C5640_004B8560 + item_weapon_rows_us[D_L01_00244740_004B8560.slots[D_L01_00244740_004B8560.selected].item_weapon_row_index])->cost) {
                    moby_play_sound_us(2, 17, D_L01_00244740_004B8560.sound);
                } else {
                    *quantity = 1;
                }
            } else {
                price = vendor_price();
                if (D_00142660_004B8560[0] < price) {
                    moby_play_sound_us(2, 0, D_L01_00244740_004B8560.sound);
                }
            }
            D_L01_00244740_004B8560.state = 2;
        }
    } else if (D_L01_00244740_004B8560.state == 2) {
        if (*quantity == 1) {
            if ((D_001D52FC_004B8560->menu_pressed & 0x8000) || (D_L01_001E1008_004B8560 >= 16 && !(D_L01_001E1008_004B8560 & 7)) || D_L01_001E1008_004B8560 >= 48) {
                if (vendor_round_count_us >= 2) {
                    vendor_round_count_us = vendor_round_count_us - 1;
                    if (!(D_L01_001E1008_004B8560 & 3) || D_L01_001E1008_004B8560 < 16) {
                        moby_play_sound_us(1, 17, D_L01_00244740_004B8560.sound);
                    }
                }
            }
            if ((D_001D52FC_004B8560->menu_pressed & 0x2000) || (vendor_right_hold_frames_us >= 16 && !(vendor_right_hold_frames_us & 7)) || vendor_right_hold_frames_us >= 48) {
                VendorAmmoInfo *info;
                u16 cost;
                s32 limit;
                s32 n;

                info = &D_L01_002C5640_004B8560[item_weapon_rows_us[D_L01_00244740_004B8560.slots[D_L01_00244740_004B8560.selected].item_weapon_row_index]];
                if (info->cost) {
                    cost = info->cost;
                    limit = D_00142660_004B8560[0] / cost;
                    n = info->max - item_ammo_us[D_L01_00244740_004B8560.slots[D_L01_00244740_004B8560.selected].item_weapon_row_index];
                    if (n < limit) {
                        limit = n;
                    }
                    if (vendor_round_count_us < limit) {
                        vendor_round_count_us = vendor_round_count_us + 1;
                        if (!(vendor_right_hold_frames_us & 3) || vendor_right_hold_frames_us < 16) {
                            moby_play_sound_us(1, 17, D_L01_00244740_004B8560.sound);
                        }
                    }
                }
            }
        }
        if ((D_001D52FC_004B8560->menu_pressed & 0x10) && !(vendor_prev_pressed_buttons_us & 0x10)) {
            *confirmed = 0;
            D_L01_00244740_004B8560.state = 4;
        } else if ((D_001D52FC_004B8560->menu_pressed & PAD_CONFIRM) && !(vendor_prev_pressed_buttons_us & PAD_CONFIRM)) {
            *confirmed = 1;
            D_L01_00244740_004B8560.state = 4;
        }
    } else if (D_L01_00244740_004B8560.state == 4) {
        if (*confirmed == 1) {
            if (D_L01_00244740_004B8560.slots[D_L01_00244740_004B8560.selected].ammo == 1) {
                VendorAmmoInfo *info = &D_L01_002C5640_004B8560[item_weapon_rows_us[D_L01_00244740_004B8560.slots[D_L01_00244740_004B8560.selected].item_weapon_row_index]];

                total = info->cost * vendor_round_count_us;
            } else {
                total = vendor_price();
            }
            if (D_00142660_004B8560[0] < total
                && (D_L01_002C5640_004B8560 + item_weapon_rows_us[D_L01_00244740_004B8560.slots[D_L01_00244740_004B8560.selected].item_weapon_row_index])->max
                    <= item_ammo_us[D_L01_00244740_004B8560.slots[D_L01_00244740_004B8560.selected].item_weapon_row_index]) {
                moby_play_sound_us(0, 17, D_L01_00244740_004B8560.sound);
            } else if (D_L01_00244740_004B8560.slots[D_L01_00244740_004B8560.selected].ammo == 1) {
                if (item_ammo_us[D_L01_00244740_004B8560.slots[D_L01_00244740_004B8560.selected].item_weapon_row_index] < (D_L01_002C5640_004B8560 + item_weapon_rows_us[D_L01_00244740_004B8560.slots[D_L01_00244740_004B8560.selected].item_weapon_row_index])->max) {
                    if (!D_L01_00244740_004B8560.mode) {
                        amount = (D_L01_002C5640_004B8560 + item_weapon_rows_us[D_L01_00244740_004B8560.slots[D_L01_00244740_004B8560.selected].item_weapon_row_index])->cost * vendor_round_count_us;
                    } else {
                        amount = (D_L01_002C5640_004B8560 + item_weapon_rows_us[D_L01_00244740_004B8560.slots[D_L01_00244740_004B8560.selected].item_weapon_row_index])->altCost * vendor_round_count_us;
                    }
                    if (D_00142660_004B8560[0] >= amount) {
                        if (item_ammo_us[D_L01_00244740_004B8560.slots[D_L01_00244740_004B8560.selected].item_weapon_row_index] > (D_L01_002C5640_004B8560 + item_weapon_rows_us[D_L01_00244740_004B8560.slots[D_L01_00244740_004B8560.selected].item_weapon_row_index])->max) {
                            item_ammo_us[D_L01_00244740_004B8560.slots[D_L01_00244740_004B8560.selected].item_weapon_row_index]
                                = (D_L01_002C5640_004B8560 + item_weapon_rows_us[D_L01_00244740_004B8560.slots[D_L01_00244740_004B8560.selected].item_weapon_row_index])->max;
                        }
                        left = vendor_round_count_us;
                        left -= ammo_add(D_L01_00244740_004B8560.slots[D_L01_00244740_004B8560.selected].item_weapon_row_index, left);
                        if (!D_L01_00244740_004B8560.mode) {
                            unit = D_L01_002C5640_004B8560[item_weapon_rows_us[D_L01_00244740_004B8560.slots[D_L01_00244740_004B8560.selected].item_weapon_row_index]].cost;
                        } else {
                            unit = D_L01_002C5640_004B8560[item_weapon_rows_us[D_L01_00244740_004B8560.slots[D_L01_00244740_004B8560.selected].item_weapon_row_index]].altCost;
                        }
                        D_00142660_004B8560[0] -= unit * left;
                        vendor_weapon_list(0);
                        vendor_set_message(text_get_us(0x17A));
                        moby_play_sound_us(7, 17, D_L01_00244740_004B8560.sound);
                    } else {
                        vendor_set_message(text_get_us(0x17B));
                        moby_play_sound_us(0, 17, D_L01_00244740_004B8560.sound);
                    }
                } else {
                    moby_play_sound_us(0, 17, D_L01_00244740_004B8560.sound);
                }
            } else {
                price = vendor_price();
                if (D_00142660_004B8560[0] >= price) {
                    id = D_L01_00244740_004B8560.slots[D_L01_00244740_004B8560.selected].item_weapon_row_index;
                    if (!D_L01_00244740_004B8560.slots[D_L01_00244740_004B8560.selected].b17) {
                        item_give(id);
                        hero_item_request(id);
                    }
                    D_L01_00244740_004B8560.equipped = id;
                    if (D_L01_00244740_004B8560.slots[D_L01_00244740_004B8560.selected].b16) {
                        D_L01_00244740_004B8560.changed = 1;
                    }
                    if (D_L01_00244740_004B8560.slots[D_L01_00244740_004B8560.selected].b17) {
                        weapon_buy_mega(D_L01_00244740_004B8560.slots[D_L01_00244740_004B8560.selected].item_weapon_row_index);
                    }
                    func_L01_00419710_004B8560(D_L01_00244740_004B8560.equipped);
                    D_00142660_004B8560[0] -= price;
                    vendor_weapon_list(0);
                    if (D_L01_00244740_004B8560.previous != -1) {
                        func_0038ED78(D_L01_00244740_004B8560.previous, 0);
                    }
                    D_L01_00244740_004B8560.previous = -1;
                    if (D_L01_00244740_004B8560.slots[D_L01_00244740_004B8560.selected].ammo == 1) {
                        hud_weapon_show(18000000);
                    } else if (D_L01_00244740_004B8560.count - 1 < D_L01_00244740_004B8560.selected) {
                        D_L01_00244740_004B8560.selected = D_L01_00244740_004B8560.count - 1;
                    }
                    vendor_set_message(text_get_us(0x17A));
                    moby_play_sound_us(7, 17, D_L01_00244740_004B8560.sound);
                } else {
                    vendor_set_message(text_get_us(0x17B));
                    moby_play_sound_us(0, 17, D_L01_00244740_004B8560.sound);
                }
            }
        } else {
            moby_play_sound_us(0, 17, D_L01_00244740_004B8560.sound);
        }
        D_L01_00244740_004B8560.state = 0;
    }
}
/* localdecomp:end func_L01_004B8560 */
