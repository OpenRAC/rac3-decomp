#include "common.h"
#include "version.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/armor_buy.h"
#include "structs/pad.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"


/* declared by functions of L01_004BA278.c, which this file was cut from */
extern struct VendorScreen vendor_screen[];
extern s32 vendor_armor_worn_at_open;
extern u8 vendor_purchase_made;
extern s32 text_get(s32);

/* localdecomp:start func_L01_004BCAE8 */
typedef struct {
    s32 id;
    s32 cost;
    s32 idx;
    s32 pad;
} VendorArmorBuyRow;
typedef struct {
    u8 pad0[40];
    void *moby;
    u8 pad2C[84];
    s32 cur;
    s32 state;
    u8 pad88[184];
    VendorArmorBuyRow items[96];
} VendorArmorBuyScreen;
extern s32 player_bolts_004BCAE8[];
extern struct Pad *hero_pad;
__asm__(".extern D_001D52FC, 16");
extern s32 vendor_prev_pressed_buttons;
__asm__(".extern D_L01_001E0F90, 16");
extern s32 vendor_prev_pressed_buttons_004BCAE8;
__asm__(".extern D_L01_001DABD4, 4");
__asm__(".extern D_L01_001DABC8, 1");
__asm__(".extern D_L01_001DABD0, 4");
extern s32 vendor_armor_entry_chosen;
extern s32 moby_play_sound(s32, s32, void *);
extern void vendor_set_message(s32 a0);
extern void vendor_close(void);
extern void vendor_preview(void);

/* Runs the armor purchase steps for the selected row: confirm prompt, then on accepting takes
   the bolts, records the armor bought and closes the vendor. Refused when armor 4 is worn or
   bolts are short. */
void armor_buy(u8 *confirmed, u8 *quantity) {
    s32 cost = ((VendorArmorBuyScreen *)vendor_screen)->items[((VendorArmorBuyScreen *)vendor_screen)->cur].cost;

    if (((VendorArmorBuyScreen *)vendor_screen)->state == 1) {
        *confirmed = 0;
        if (player_bolts_004BCAE8[0] < cost) {
            moby_play_sound(2, 0x11, ((VendorArmorBuyScreen *)vendor_screen)->moby);
            ((VendorArmorBuyScreen *)vendor_screen)->state = 0;
        } else {
            moby_play_sound(0, 0x11, ((VendorArmorBuyScreen *)vendor_screen)->moby);
            ((VendorArmorBuyScreen *)vendor_screen)->state = 2;
        }
    } else if (((VendorArmorBuyScreen *)vendor_screen)->state == 2) {
        if ((hero_pad->menu_pressed & 0x10) && !(vendor_prev_pressed_buttons & 0x10)) {
            *confirmed = 0;
            ((VendorArmorBuyScreen *)vendor_screen)->state = 3;
        } else if ((hero_pad->menu_pressed & PAD_CONFIRM) && !(vendor_prev_pressed_buttons_004BCAE8 & PAD_CONFIRM)) {
            *confirmed = 1;
            ((VendorArmorBuyScreen *)vendor_screen)->state = 3;
        }
    } else if (((VendorArmorBuyScreen *)vendor_screen)->state == 3) {
        if (*confirmed != 0) {
            if (player_bolts_004BCAE8[0] >= cost && vendor_armor_worn_at_open != 4) {
                vendor_purchase_made = 1;
                vendor_armor_entry_chosen = ((VendorArmorBuyScreen *)vendor_screen)->items[((VendorArmorBuyScreen *)vendor_screen)->cur].idx;
                moby_play_sound(7, 0x11, ((VendorArmorBuyScreen *)vendor_screen)->moby);
                player_bolts_004BCAE8[0] -= cost;
                vendor_set_message(text_get(0x17A));
                moby_play_sound(7, 0x11, ((VendorArmorBuyScreen *)vendor_screen)->moby);
                vendor_close();
            } else if (vendor_armor_worn_at_open == 4) {
                vendor_set_message(text_get(0x17B));
                moby_play_sound(0, 0x11, ((VendorArmorBuyScreen *)vendor_screen)->moby);
            } else if (player_bolts_004BCAE8[0] < cost) {
                vendor_set_message(text_get(0x17B));
                moby_play_sound(0, 0x11, ((VendorArmorBuyScreen *)vendor_screen)->moby);
            }
        } else {
            moby_play_sound(0, 0x11, ((VendorArmorBuyScreen *)vendor_screen)->moby);
        }
        ((VendorArmorBuyScreen *)vendor_screen)->state = 0;
        vendor_preview();
    }
}
/* localdecomp:end func_L01_004BCAE8 */

/* localdecomp:start func_L01_004BCD08 */
typedef struct {
    s32 cost;
    s32 skin;
    s32 slot;
    s32 pad;
} VendorSkinBuyRow;
typedef struct {
    u8 pad0[40];
    void *moby;
    u8 pad2C[84];
    s32 cur;
    s32 state;
    u8 pad88[188];
    VendorSkinBuyRow items[96];
} VendorSkinBuyScreen;
extern struct SkinTable skin_table[];
__asm__(".extern D_001D52FC, 16");
__asm__(".extern D_L01_001E0F90, 16");
extern s32 vendor_prev_pressed_buttons_004BCD08;
extern s16 armor_worn[];
__asm__(".extern D_L01_001DABC8, 1");
__asm__(".extern D_L01_001DABCC, 4");
__asm__(".extern D_L01_001DABD0, 4");
extern s32 vendor_skin_worn;
extern void disc_read_update(s32);
extern s32 titanium_bolts_left(void);
extern s32 titanium_bolts_spend(s32);
extern s32 skin_set(s32);
extern void vendor_skin_list_fill(void);
extern void armor_change(s32);
extern void skin_unlock_forward(u32 a0);

/* Runs the skin purchase steps for the selected row: confirm prompt, then on accepting spends
   titanium bolts, marks the skin unlocked, equips it and reloads the armor to show it. */
void skin_buy(u8 *confirmed, u8 *quantity) {
    s32 slot;
    s32 cost = ((VendorSkinBuyScreen *)vendor_screen)->items[((VendorSkinBuyScreen *)vendor_screen)->cur].cost;

    if (((VendorSkinBuyScreen *)vendor_screen)->state == 1) {
        *confirmed = 0;
        if (titanium_bolts_left() < cost) {
            moby_play_sound(2, 0x11, ((VendorSkinBuyScreen *)vendor_screen)->moby);
            ((VendorSkinBuyScreen *)vendor_screen)->state = 0;
        } else {
            moby_play_sound(0, 0x11, ((VendorSkinBuyScreen *)vendor_screen)->moby);
            ((VendorSkinBuyScreen *)vendor_screen)->state = 2;
        }
    } else if (((VendorSkinBuyScreen *)vendor_screen)->state == 2) {
        if ((hero_pad->menu_pressed & 0x10) && !(vendor_prev_pressed_buttons & 0x10)) {
            *confirmed = 0;
            ((VendorSkinBuyScreen *)vendor_screen)->state = 3;
        } else if ((hero_pad->menu_pressed & PAD_CONFIRM) && !(vendor_prev_pressed_buttons_004BCD08 & PAD_CONFIRM)) {
            *confirmed = 1;
            ((VendorSkinBuyScreen *)vendor_screen)->state = 3;
        }
    } else if (((VendorSkinBuyScreen *)vendor_screen)->state == 3) {
        if (*confirmed != 0) {
            if (titanium_bolts_left() >= cost) {
                skin_set(((VendorSkinBuyScreen *)vendor_screen)->items[((VendorSkinBuyScreen *)vendor_screen)->cur].skin);
                slot = ((VendorSkinBuyScreen *)vendor_screen)->items[((VendorSkinBuyScreen *)vendor_screen)->cur].slot;
                ((VendorSkinBuyScreen *)vendor_screen)->items[((VendorSkinBuyScreen *)vendor_screen)->cur].cost = 0;
                skin_table[slot].unk_08 = 0;
                skin_unlock_forward(((VendorSkinBuyScreen *)vendor_screen)->items[((VendorSkinBuyScreen *)vendor_screen)->cur].skin);
                vendor_purchase_made = 1;
                vendor_skin_worn = ((VendorSkinBuyScreen *)vendor_screen)->items[((VendorSkinBuyScreen *)vendor_screen)->cur].skin;
                moby_play_sound(7, 0x11, ((VendorSkinBuyScreen *)vendor_screen)->moby);
                titanium_bolts_spend(cost);
                vendor_armor_entry_chosen = ((VendorSkinBuyScreen *)vendor_screen)->items[((VendorSkinBuyScreen *)vendor_screen)->cur].skin;
                vendor_skin_list_fill();
                if (vendor_armor_entry_chosen == -1) {
                    skin_set(0);
                    armor_change(armor_worn[0]);
                } else {
                    skin_set(((VendorSkinBuyScreen *)vendor_screen)->items[((VendorSkinBuyScreen *)vendor_screen)->cur].skin);
                    armor_change(armor_worn[0]);
                }
                disc_read_update(1);
                vendor_set_message(text_get(0x17A));
                moby_play_sound(7, 0x11, ((VendorSkinBuyScreen *)vendor_screen)->moby);
            } else {
                vendor_set_message(text_get(0x17B));
                moby_play_sound(0, 0x11, ((VendorSkinBuyScreen *)vendor_screen)->moby);
            }
        } else {
            moby_play_sound(0, 0x11, ((VendorSkinBuyScreen *)vendor_screen)->moby);
        }
        ((VendorSkinBuyScreen *)vendor_screen)->state = 0;
        vendor_preview();
    }
}
/* localdecomp:end func_L01_004BCD08 */

/* localdecomp:start func_L01_004BCFB0 */
typedef struct {
    s32 unk_00;
    s32 price;
    s32 unk_08;
    s32 unk_0C;
    s32 flag;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    u8 owned;
    u8 unk_21[3];
} VendorUpgradeBuyRow;
typedef struct {
    u8 unk_00[0x28];
    void *text;
    u8 unk_2C[0x4C - 0x2C];
    s32 unk_4C;
    u8 unk_50[0x80 - 0x50];
    s32 cur;
    s32 state;
    u8 unk_88[0x140 - 0x88];
    VendorUpgradeBuyRow e[42];
    u8 p1[0x740 - 0x140 - 42 * 36];
    s32 count;
    u8 unk_744[0x76C - 0x744];
    s32 unk_76C;
} VendorUpgradeBuyScreen;
extern VendorUpgradeBuyScreen vendor_screen_004BCFB0;
extern struct PlayerBolts player_bolts_004BCFB0;
__asm__(".extern D_001D52FC, 16");
extern u32 ship_config;
__asm__(".extern D_L01_001E0F90, 16");
extern s32 vendor_prev_pressed_buttons_004BCFB0;
extern void shop_owned_flag_set(s32);
extern void vendor_ship_list(void);

/* Runs the Ship Upgrades purchase steps for the selected row: confirm prompt, then on accepting
   charges bolts, applies the previewed ship configuration, records the upgrade as owned and
   rebuilds the list. */
void ship_upgrade_buy(u8 *confirmed, u8 *quantity) {
    s32 cur = vendor_screen_004BCFB0.cur;
    s32 price = vendor_screen_004BCFB0.e[cur].price;
    s32 bolts;

    if (vendor_screen_004BCFB0.state == 1) {
        *confirmed = 0;
        if (player_bolts_004BCFB0.bolts < price || vendor_screen_004BCFB0.e[cur].owned != 0) {
            moby_play_sound(2, 0x11, vendor_screen_004BCFB0.text);
            vendor_screen_004BCFB0.state = 0;
        } else {
            moby_play_sound(0, 0x11, vendor_screen_004BCFB0.text);
            vendor_screen_004BCFB0.state = 2;
        }
    } else if (vendor_screen_004BCFB0.state == 2) {
        if (hero_pad->menu_pressed & 0x10) {
            if (!(vendor_prev_pressed_buttons & 0x10)) {
                *confirmed = 0;
                vendor_screen_004BCFB0.state = 3;
                return;
            }
        }
        if (hero_pad->menu_pressed & PAD_CONFIRM) {
            if (!(vendor_prev_pressed_buttons_004BCFB0 & PAD_CONFIRM)) {
                *confirmed = 1;
                vendor_screen_004BCFB0.state = 3;
            }
        }
    } else if (vendor_screen_004BCFB0.state == 3) {
        if (*confirmed != 0) {
            bolts = player_bolts_004BCFB0.bolts;
            if (bolts >= price) {
                vendor_screen_004BCFB0.unk_76C = 1;
                player_bolts_004BCFB0.bolts = bolts - price;
                ship_config = vendor_screen_004BCFB0.unk_4C;
                shop_owned_flag_set(vendor_screen_004BCFB0.e[cur].flag);
                vendor_ship_list();
                if (vendor_screen_004BCFB0.count < vendor_screen_004BCFB0.cur) {
                    vendor_screen_004BCFB0.cur = vendor_screen_004BCFB0.count;
                }
                moby_play_sound(7, 0x11, vendor_screen_004BCFB0.text);
            } else {
                moby_play_sound(0, 0x11, vendor_screen_004BCFB0.text);
            }
        } else {
            moby_play_sound(0, 0x11, vendor_screen_004BCFB0.text);
        }
        vendor_screen_004BCFB0.state = 0;
        vendor_preview();
    }
}
/* localdecomp:end func_L01_004BCFB0 */
