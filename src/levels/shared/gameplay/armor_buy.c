#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/armor_buy.h"

typedef struct {
    s32 id;
    u8 pad4[12];
    u8 b16;
    u8 b17;
    u8 pad18[2];
} VendorPriceSlot;
typedef struct {
    u8 pad0[128];
    s32 cur;
    u8 pad84[188];
    VendorPriceSlot slots[79];
    u8 pad76C[16];
    s32 unk77C;
} VendorScreenState;
typedef struct {
    u8 pad0[124];
    s32 value;
    u8 pad80[112];
} VendorPricedRow;
typedef struct {
    u8 pad0[124];
    s32 value;
    u8 pad80[112];
} VendorPriceRow;
typedef struct {
    u8 active;
    u8 pad[0xEF];
} Ent4B6DF8;
typedef struct {
    s32 id;
    s32 val;
    s32 idx;
    s32 pad;
} Item_004B7420;
typedef struct {
    u8 pad0[320];
    Item_004B7420 items[96];
    s32 count;
} List_004B7420;
typedef struct {
    s32 v[5];
} Tbl_004B7420;
typedef struct { u8 p0[72]; s32 f72; } VendorSaveFlags;
typedef struct {
    s32 type;
    u8 b4;
    u8 p5[11];
    u8 b16;
    u8 p17[2];
    u8 b19;
} VendorFlagRow;
typedef struct {
    u8 p0[320];
    VendorFlagRow e[76];
    u8 p1[1856 - 320 - 76 * 20];
    s32 count;
    u8 p2[44];
    s32 f1904;
    u8 p3[4];
    s32 f1912;
} VendorFlagScreen;
typedef struct {
    char pad[1916];
    s32 v;
} VendorDiscountScreen;
typedef struct {
    s32 id;
    s32 f4;
    s32 kind;
    s32 color;
    u8 pad[32];
} Ent4BD808;

/* declared by functions of L01_004BA278.c, which this file was cut from */
extern VendorScreenState vendor_screen[];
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
    void *f28;
    u8 pad2C[84];
    s32 cur;
    s32 state;
    u8 pad88[184];
    VendorArmorBuyRow items[96];
} VendorArmorBuyScreen;
extern VendorScreenState vendor_screen[];
extern s32 player_bolts_004BCAE8[];
extern char *hero_pad;
__asm__(".extern D_001D52FC, 16");
extern s32 vendor_prev_pressed_buttons;
__asm__(".extern D_L01_001E0F90, 16");
extern s32 vendor_prev_pressed_buttons_004BCAE8;
__asm__(".extern D_L01_001DABD4, 4");
__asm__(".extern D_L01_001DABC8, 1");
__asm__(".extern D_L01_001DABD0, 4");
extern s32 vendor_armor_worn_at_open;
extern u8 vendor_purchase_made;
extern s32 vendor_armor_entry_chosen;
extern s32 moby_play_sound(s32, s32, void *);
extern s32 text_get(s32);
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
            moby_play_sound(2, 0x11, ((VendorArmorBuyScreen *)vendor_screen)->f28);
            ((VendorArmorBuyScreen *)vendor_screen)->state = 0;
        } else {
            moby_play_sound(0, 0x11, ((VendorArmorBuyScreen *)vendor_screen)->f28);
            ((VendorArmorBuyScreen *)vendor_screen)->state = 2;
        }
    } else if (((VendorArmorBuyScreen *)vendor_screen)->state == 2) {
        if ((*(s32 *)(hero_pad + 0x1C4) & 0x10) && !(vendor_prev_pressed_buttons & 0x10)) {
            *confirmed = 0;
            ((VendorArmorBuyScreen *)vendor_screen)->state = 3;
        } else if ((*(s32 *)(hero_pad + 0x1C4) & 0x40) && !(vendor_prev_pressed_buttons_004BCAE8 & 0x40)) {
            *confirmed = 1;
            ((VendorArmorBuyScreen *)vendor_screen)->state = 3;
        }
    } else if (((VendorArmorBuyScreen *)vendor_screen)->state == 3) {
        if (*confirmed != 0) {
            if (player_bolts_004BCAE8[0] >= cost && vendor_armor_worn_at_open != 4) {
                vendor_purchase_made = 1;
                vendor_armor_entry_chosen = ((VendorArmorBuyScreen *)vendor_screen)->items[((VendorArmorBuyScreen *)vendor_screen)->cur].idx;
                moby_play_sound(7, 0x11, ((VendorArmorBuyScreen *)vendor_screen)->f28);
                player_bolts_004BCAE8[0] -= cost;
                vendor_set_message(text_get(0x17A));
                moby_play_sound(7, 0x11, ((VendorArmorBuyScreen *)vendor_screen)->f28);
                vendor_close();
            } else if (vendor_armor_worn_at_open == 4) {
                vendor_set_message(text_get(0x17B));
                moby_play_sound(0, 0x11, ((VendorArmorBuyScreen *)vendor_screen)->f28);
            } else if (player_bolts_004BCAE8[0] < cost) {
                vendor_set_message(text_get(0x17B));
                moby_play_sound(0, 0x11, ((VendorArmorBuyScreen *)vendor_screen)->f28);
            }
        } else {
            moby_play_sound(0, 0x11, ((VendorArmorBuyScreen *)vendor_screen)->f28);
        }
        ((VendorArmorBuyScreen *)vendor_screen)->state = 0;
        vendor_preview();
    }
}
/* localdecomp:end func_L01_004BCAE8 */

/* localdecomp:start func_L01_004BCD08 */
typedef struct {
    s32 cost;
    s32 id;
    s32 slot;
    s32 pad;
} VendorSkinBuyRow;
typedef struct {
    u8 pad0[40];
    void *f28;
    u8 pad2C[84];
    s32 cur;
    s32 state;
    u8 pad88[188];
    VendorSkinBuyRow items[96];
} VendorSkinBuyScreen;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} SkinTableEntry;
extern VendorScreenState vendor_screen[];
extern SkinTableEntry skin_table[];
extern char *hero_pad;
__asm__(".extern D_001D52FC, 16");
extern s32 vendor_prev_pressed_buttons;
__asm__(".extern D_L01_001E0F90, 16");
extern s32 vendor_prev_pressed_buttons_004BCD08;
extern s16 armor_worn[];
__asm__(".extern D_L01_001DABC8, 1");
__asm__(".extern D_L01_001DABCC, 4");
__asm__(".extern D_L01_001DABD0, 4");
extern u8 vendor_purchase_made;
extern s32 vendor_skin_worn;
extern s32 vendor_armor_entry_chosen;
extern s32 moby_play_sound(s32, s32, void *);
extern s32 text_get(s32);
extern void disc_read_update(s32);
extern s32 titanium_bolts_left(void);
extern s32 titanium_bolts_spend(s32);
extern s32 skin_set(s32);
extern void vendor_skin_list_fill(void);
extern void armor_change(s32);
extern void skin_unlock_forward(u32 a0);
extern void vendor_set_message(s32 a0);
extern void vendor_preview(void);

/* Runs the skin purchase steps for the selected row: confirm prompt, then on accepting spends
   titanium bolts, marks the skin unlocked, equips it and reloads the armor to show it. */
void skin_buy(u8 *confirmed, u8 *quantity) {
    s32 slot;
    s32 cost = ((VendorSkinBuyScreen *)vendor_screen)->items[((VendorSkinBuyScreen *)vendor_screen)->cur].cost;

    if (((VendorSkinBuyScreen *)vendor_screen)->state == 1) {
        *confirmed = 0;
        if (titanium_bolts_left() < cost) {
            moby_play_sound(2, 0x11, ((VendorSkinBuyScreen *)vendor_screen)->f28);
            ((VendorSkinBuyScreen *)vendor_screen)->state = 0;
        } else {
            moby_play_sound(0, 0x11, ((VendorSkinBuyScreen *)vendor_screen)->f28);
            ((VendorSkinBuyScreen *)vendor_screen)->state = 2;
        }
    } else if (((VendorSkinBuyScreen *)vendor_screen)->state == 2) {
        if ((*(s32 *)(hero_pad + 0x1C4) & 0x10) && !(vendor_prev_pressed_buttons & 0x10)) {
            *confirmed = 0;
            ((VendorSkinBuyScreen *)vendor_screen)->state = 3;
        } else if ((*(s32 *)(hero_pad + 0x1C4) & 0x40) && !(vendor_prev_pressed_buttons_004BCD08 & 0x40)) {
            *confirmed = 1;
            ((VendorSkinBuyScreen *)vendor_screen)->state = 3;
        }
    } else if (((VendorSkinBuyScreen *)vendor_screen)->state == 3) {
        if (*confirmed != 0) {
            if (titanium_bolts_left() >= cost) {
                skin_set(((VendorSkinBuyScreen *)vendor_screen)->items[((VendorSkinBuyScreen *)vendor_screen)->cur].id);
                slot = ((VendorSkinBuyScreen *)vendor_screen)->items[((VendorSkinBuyScreen *)vendor_screen)->cur].slot;
                ((VendorSkinBuyScreen *)vendor_screen)->items[((VendorSkinBuyScreen *)vendor_screen)->cur].cost = 0;
                skin_table[slot].f8 = 0;
                skin_unlock_forward(((VendorSkinBuyScreen *)vendor_screen)->items[((VendorSkinBuyScreen *)vendor_screen)->cur].id);
                vendor_purchase_made = 1;
                vendor_skin_worn = ((VendorSkinBuyScreen *)vendor_screen)->items[((VendorSkinBuyScreen *)vendor_screen)->cur].id;
                moby_play_sound(7, 0x11, ((VendorSkinBuyScreen *)vendor_screen)->f28);
                titanium_bolts_spend(cost);
                vendor_armor_entry_chosen = ((VendorSkinBuyScreen *)vendor_screen)->items[((VendorSkinBuyScreen *)vendor_screen)->cur].id;
                vendor_skin_list_fill();
                if (vendor_armor_entry_chosen == -1) {
                    skin_set(0);
                    armor_change(armor_worn[0]);
                } else {
                    skin_set(((VendorSkinBuyScreen *)vendor_screen)->items[((VendorSkinBuyScreen *)vendor_screen)->cur].id);
                    armor_change(armor_worn[0]);
                }
                disc_read_update(1);
                vendor_set_message(text_get(0x17A));
                moby_play_sound(7, 0x11, ((VendorSkinBuyScreen *)vendor_screen)->f28);
            } else {
                vendor_set_message(text_get(0x17B));
                moby_play_sound(0, 0x11, ((VendorSkinBuyScreen *)vendor_screen)->f28);
            }
        } else {
            moby_play_sound(0, 0x11, ((VendorSkinBuyScreen *)vendor_screen)->f28);
        }
        ((VendorSkinBuyScreen *)vendor_screen)->state = 0;
        vendor_preview();
    }
}
/* localdecomp:end func_L01_004BCD08 */

/* localdecomp:start func_L01_004BCFB0 */
typedef struct {
    s32 f0;
    s32 price;
    s32 f8;
    s32 fC;
    s32 id;
    s32 f14;
    s32 f18;
    s32 f1C;
    u8 owned;
    u8 p21[3];
} VendorUpgradeBuyRow;
typedef struct {
    u8 p0[0x28];
    void *text;
    u8 p2C[0x4C - 0x2C];
    s32 f4C;
    u8 p50[0x80 - 0x50];
    s32 cur;
    s32 state;
    u8 p88[0x140 - 0x88];
    VendorUpgradeBuyRow e[42];
    u8 p1[0x740 - 0x140 - 42 * 36];
    s32 count;
    u8 p744[0x76C - 0x744];
    s32 f76C;
} VendorUpgradeBuyScreen;
typedef struct {
    s32 bolts;
    u8 p4[68];
    s32 f72;
} BoltsSaveView;
extern VendorUpgradeBuyScreen vendor_screen_004BCFB0;
extern BoltsSaveView player_bolts_004BCFB0;
extern char *hero_pad;
__asm__(".extern D_001D52FC, 16");
extern u32 ship_config;
extern s32 vendor_prev_pressed_buttons;
__asm__(".extern D_L01_001E0F90, 16");
extern s32 vendor_prev_pressed_buttons_004BCFB0;
extern s32 moby_play_sound(s32, s32, void *);
extern void shop_owned_flag_set(s32);
extern void vendor_ship_list(void);
extern void vendor_preview(void);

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
        if (*(s32 *)(hero_pad + 0x1C4) & 0x10) {
            if (!(vendor_prev_pressed_buttons & 0x10)) {
                *confirmed = 0;
                vendor_screen_004BCFB0.state = 3;
                return;
            }
        }
        if (*(s32 *)(hero_pad + 0x1C4) & 0x40) {
            if (!(vendor_prev_pressed_buttons_004BCFB0 & 0x40)) {
                *confirmed = 1;
                vendor_screen_004BCFB0.state = 3;
            }
        }
    } else if (vendor_screen_004BCFB0.state == 3) {
        if (*confirmed != 0) {
            bolts = player_bolts_004BCFB0.bolts;
            if (bolts >= price) {
                vendor_screen_004BCFB0.f76C = 1;
                player_bolts_004BCFB0.bolts = bolts - price;
                ship_config = vendor_screen_004BCFB0.f4C;
                shop_owned_flag_set(vendor_screen_004BCFB0.e[cur].id);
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
