#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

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
extern u8 item_weapon_rows[];
extern VendorPricedRow weapon_table_l01[];
extern u8 vendor_purchase_made;
extern char *hero_pad;
extern s32 vendor_prev_pressed_buttons;
extern s32 vendor_armor_entry_chosen;
extern s32 moby_play_sound(s32, s32, void *);
extern void vendor_close(void);
extern s16 armor_worn[];
extern s32 vendor_skin_worn;
extern void disc_read_update(s32);
extern s32 skin_set(s32);
extern void vendor_skin_list_fill(void);
extern void armor_change(s32);
extern s32 *list_widget_get(s32);
extern void list_widget_update(void *, s32);

/* localdecomp:start func_L01_004BD618 */
typedef struct { s32 id; u8 b4; u8 p5[13]; u8 b18; u8 b19; } VendorButtonRow;
typedef struct { s32 a; s32 b; s32 id; s32 d; } VendorButtonItemRow;
typedef struct {
    u8 p0[0x28]; s32 f28; u8 p2C[0x24]; s32 f50; u8 p54[8]; s32 f5C; u8 p60[0xC]; s32 f6C; u8 p70[8];
    s32 f78; u8 p7C[4]; s32 cur; s32 f84; u8 f88; u8 p89[3]; s32 f8C; u8 p90[0xB0];
    union { VendorButtonRow e[1]; VendorButtonItemRow i[1]; } u;
    u8 p154[0x5EC]; s32 count; u8 p744[0x10]; s32 cost; u8 f758; u8 p759[3]; s32 f75C; s32 f760;
} M_4BD618;
typedef struct { u8 b0; u8 p1[0x37]; u16 h38; u8 p3A[0x4A]; u16 h84; u8 p86[4]; u16 h8A; u8 p8C[0x64]; } VendorButtonWeaponInfo;
__asm__(".extern D_L01_001DABA0, 4");
__asm__(".extern D_L01_001DABDC, 1");
extern u32 vendor_popup_state;
extern s32 vendor_right_hold_frames;
extern s32 vendor_left_hold_frames;
extern s32 vendor_preview_delay_frames;
extern s32 level_current;
extern s32 player_bolts[];
extern s32 item_ammo[];
extern u8 item_owned[];
extern s32 vendor_close_argument;
extern u8 vendor_followup_had_argument;
extern s32 vendor_price(void);
extern void func_L01_004AABF0(s32, s32, s32);
extern void func_L01_0041CB70(s32, s32);
extern void hud_weapon_icon_set(s32, s32);
extern void hud_weapon_ammo_text(s32, s32);
extern void hud_weapon_xp_update(s32);

/* Handles buttons on the vendor list in the weapons, Ship Upgrades and armor modes: Right and
   Left move the selection (repeating while held), Cross starts a purchase if it is affordable,
   Square on some weapon rows closes the vendor with a follow-up request, and Triangle leaves.
   Also shows the ammo readout for a rounds row. */
void vendor_list_buttons(void) {
    s32 changed;
    s32 changed2;
    s32 held_frames;
    s32 id;
    s32 item_id;
    VendorButtonRow *row;

    if (((M_4BD618 *)vendor_screen)->f84 == 0 && vendor_popup_state < 2) {
        if ((*(s32 *)(hero_pad + 0x1C4) & 0x2000) ||
            ((held_frames = vendor_right_hold_frames) >= 16 && held_frames % 10 == 1)) {
            if (((M_4BD618 *)vendor_screen)->f6C < 57) {
                changed = 0;
                if (((M_4BD618 *)vendor_screen)->cur < ((M_4BD618 *)vendor_screen)->count - 1) {
                    ((M_4BD618 *)vendor_screen)->cur++;
                    changed = 1;
                }
                if (changed) {
                    if (((M_4BD618 *)vendor_screen)->f88) {
                        ((M_4BD618 *)vendor_screen)->f8C = 1;
                        vendor_preview_delay_frames = 4;
                    }
                    ((M_4BD618 *)vendor_screen)->f6C += 56;
                    func_L01_004AABF0(1, 0x11, ((M_4BD618 *)vendor_screen)->f28);
                    if (((M_4BD618 *)vendor_screen)->f78 != -1 && ((M_4BD618 *)vendor_screen)->f50 == 0) {
                        func_L01_0041CB70(((M_4BD618 *)vendor_screen)->f78, 0);
                    }
                    ((M_4BD618 *)vendor_screen)->f78 = -1;
                }
            }
        }
        if ((*(s32 *)(hero_pad + 0x1C4) & 0x8000) ||
            ((held_frames = vendor_left_hold_frames) >= 16 && held_frames % 10 == 1)) {
            if (((M_4BD618 *)vendor_screen)->f6C >= -56) {
                changed2 = 0;
                if (((M_4BD618 *)vendor_screen)->cur > 0) {
                    ((M_4BD618 *)vendor_screen)->cur--;
                    changed2 = 1;
                }
                if (changed2) {
                    if (((M_4BD618 *)vendor_screen)->f88) {
                        ((M_4BD618 *)vendor_screen)->f8C = 1;
                    }
                    ((M_4BD618 *)vendor_screen)->f6C -= 56;
                    func_L01_004AABF0(1, 0x11, ((M_4BD618 *)vendor_screen)->f28);
                    if (((M_4BD618 *)vendor_screen)->f78 != -1 && ((M_4BD618 *)vendor_screen)->f50 == 0) {
                        func_L01_0041CB70(((M_4BD618 *)vendor_screen)->f78, 0);
                    }
                    ((M_4BD618 *)vendor_screen)->f78 = -1;
                }
            }
        }
        if (*(s32 *)(hero_pad + 0x1C4) & 0x40) {
            if ((!(vendor_prev_pressed_buttons & 0x40) && ((M_4BD618 *)vendor_screen)->f50 != 3 && ((M_4BD618 *)vendor_screen)->f50 != 5) ||
                ((*(s32 *)(hero_pad + 0x1C4) & 0x40) && !(vendor_prev_pressed_buttons & 0x40) &&
                 (((M_4BD618 *)vendor_screen)->f50 == 3 || ((M_4BD618 *)vendor_screen)->f50 == 5) &&
                 ((M_4BD618 *)vendor_screen)->u.i[((M_4BD618 *)vendor_screen)->cur].b != 0)) {
                if (((M_4BD618 *)vendor_screen)->f50 != 0) {
                    goto accept;
                }
                if (!((M_4BD618 *)vendor_screen)->u.e[((M_4BD618 *)vendor_screen)->cur].b18) {
                    if (((M_4BD618 *)vendor_screen)->u.e[((M_4BD618 *)vendor_screen)->cur].b4 == 0 &&
                        player_bolts[0] >= vendor_price()) {
                        goto accept;
                    }
                    if (((M_4BD618 *)vendor_screen)->u.e[((M_4BD618 *)vendor_screen)->cur].b4 == 1) {
                        item_id = ((M_4BD618 *)vendor_screen)->u.e[((M_4BD618 *)vendor_screen)->cur].id;
                        if (item_ammo[item_id] < ((VendorButtonWeaponInfo *)weapon_table_l01)[item_weapon_rows[item_id]].h8A &&
                            player_bolts[0] >= ((VendorButtonWeaponInfo *)weapon_table_l01)[item_weapon_rows[item_id]].h84) {
                            goto accept;
                        }
                    }
                }
                if (((M_4BD618 *)vendor_screen)->u.e[((M_4BD618 *)vendor_screen)->cur].b18 == 1 &&
                    ((M_4BD618 *)vendor_screen)->cost != 0 &&
                    player_bolts[0] >= ((M_4BD618 *)vendor_screen)->cost) {
                accept:
                    ((M_4BD618 *)vendor_screen)->f84 = 1;
                    if (((M_4BD618 *)vendor_screen)->f50 == 3 || ((M_4BD618 *)vendor_screen)->f50 == 5) {
                        func_L01_004AABF0(0, 0x11, ((M_4BD618 *)vendor_screen)->f28);
                    }
                } else {
                    func_L01_004AABF0(2, 0x11, ((M_4BD618 *)vendor_screen)->f28);
                }
            }
        }
        if (level_current == 3 && ((M_4BD618 *)vendor_screen)->f5C == 0 &&
            !((M_4BD618 *)vendor_screen)->u.e[((M_4BD618 *)vendor_screen)->cur].b18 &&
            !((M_4BD618 *)vendor_screen)->u.e[((M_4BD618 *)vendor_screen)->cur].b19) {
            row = &((M_4BD618 *)vendor_screen)->u.e[((M_4BD618 *)vendor_screen)->cur];
            if (row->id != 0x67 && row->id != 0x16 && ((M_4BD618 *)vendor_screen)->f50 == 0 &&
                (*(s32 *)(hero_pad + 0x1C4) & 0x80)) {
                ((M_4BD618 *)vendor_screen)->f758 = 1;
                ((M_4BD618 *)vendor_screen)->f760 = row->id;
                ((M_4BD618 *)vendor_screen)->f75C = row->id;
                if (vendor_close_argument) {
                    vendor_followup_had_argument = 1;
                }
                vendor_close_argument = 0;
                vendor_close();
            }
        }
        if (*(s32 *)(hero_pad + 0x1C4) & 0x10) {
            vendor_close();
        }
    }
    if (((M_4BD618 *)vendor_screen)->u.e[((M_4BD618 *)vendor_screen)->cur].b4 == 1) {
        id = ((M_4BD618 *)vendor_screen)->u.e[((M_4BD618 *)vendor_screen)->cur].id;
        if (((VendorButtonWeaponInfo *)weapon_table_l01)[item_weapon_rows[id]].b0 && item_owned[id]) {
            hud_weapon_icon_set(((VendorButtonWeaponInfo *)weapon_table_l01)[item_weapon_rows[id]].h38, 0);
            hud_weapon_ammo_text(item_ammo[id], ((VendorButtonWeaponInfo *)weapon_table_l01)[item_weapon_rows[id]].h8A);
            hud_weapon_xp_update(id);
        }
    }
}
/* localdecomp:end func_L01_004BD618 */

/* localdecomp:start func_L01_004BDBA0 */
typedef struct { s32 id; u8 b4; u8 p5[13]; u8 b18; u8 b19; } VendorSkinButtonRow;
typedef struct { s32 a; s32 b; s32 id; s32 d; } VendorSkinButtonItemRow;
typedef struct {
    u8 p0[0x28]; s32 f28; u8 p2C[0x24]; s32 f50; u8 p54[8]; s32 f5C; u8 p60[0x18];
    s32 f78; u8 p7C[4]; s32 cur; s32 f84; u8 f88; u8 p89[3]; s32 f8C; u8 p90[0xB0];
    union { VendorSkinButtonRow e[1]; VendorSkinButtonItemRow i[1]; } u;
    u8 p154[0x604]; u8 f758; u8 p759[3]; s32 f75C; s32 f760;
} M_4BDBA0;
typedef struct { u8 b0; u8 p1[0x37]; u16 h38; u8 p3A[0x50]; u16 h8A; u8 p8C[0x64]; } VendorSkinButtonWeaponInfo;
__asm__(".extern D_001D52FC, 16");
__asm__(".extern D_001D545C, 16");
__asm__(".extern D_L01_001DABC8, 1");
__asm__(".extern D_L01_001DABCC, 4");
__asm__(".extern D_L01_001DABD0, 4");
__asm__(".extern D_L01_001DABD8, 4");
extern s32 func_L01_00498610(s32);
extern s32 func_L01_00498698(s32);
extern void func_L01_004990A8(s32, s32);
extern void func_L01_0041CB70(s32, s32);
extern s32 skin_available(s32);
extern void func_L01_0045FDF0(s32);
extern void func_L01_004AABF0(s32, s32, s32);
extern void hud_weapon_icon_set(s32, s32);
extern void hud_weapon_ammo_text(s32, s32);
extern void hud_weapon_xp_update(s32);
extern s32 level_current;
extern s32 vendor_close_argument;
extern u8 item_owned[];
extern s32 item_ammo[];

/* Handles buttons on the skin list: moves the selection through the list widget, Cross equips an
   unlocked skin or starts buying a locked one, Square is handled as on the other lists, and
   Triangle leaves. */
void vendor_skin_buttons(void) {
    s32 changed;
    s32 old_row;
    s32 new_row;
    s32 item_id;

    if (((M_4BDBA0 *)vendor_screen)->f84 == 0) {
        changed = 0;
        old_row = func_L01_00498698(func_L01_00498610(0));
        func_L01_004990A8(func_L01_00498610(0), *(s32 *)(hero_pad + 0x1C4));
        new_row = func_L01_00498698(func_L01_00498610(0));
        if (old_row != new_row) {
            ((M_4BDBA0 *)vendor_screen)->cur = new_row;
            changed = 1;
        }
        if (changed) {
            if (((M_4BDBA0 *)vendor_screen)->f88) {
                ((M_4BDBA0 *)vendor_screen)->f8C = (((M_4BDBA0 *)vendor_screen)->f50 != 2) ? 1 : 3;
            }
            if (((M_4BDBA0 *)vendor_screen)->f78 != -1 && ((M_4BDBA0 *)vendor_screen)->f50 == 0) {
                func_L01_0041CB70(((M_4BDBA0 *)vendor_screen)->f78, 0);
            }
            ((M_4BDBA0 *)vendor_screen)->f78 = -1;
        }
        if (*(s32 *)(hero_pad + 0x1C4) & 0x40) {
            if (!(vendor_prev_pressed_buttons & 0x40)) {
                if (skin_available(((M_4BDBA0 *)vendor_screen)->u.i[((M_4BDBA0 *)vendor_screen)->cur].id)) {
                    vendor_purchase_made = 1;
                    vendor_armor_entry_chosen = ((M_4BDBA0 *)vendor_screen)->u.i[((M_4BDBA0 *)vendor_screen)->cur].id;
                    vendor_skin_list_fill();
                    if (vendor_armor_entry_chosen == -1) {
                        skin_set(vendor_skin_worn);
                        armor_change(armor_worn[0]);
                    } else {
                        vendor_skin_worn = ((M_4BDBA0 *)vendor_screen)->u.i[((M_4BDBA0 *)vendor_screen)->cur].id;
                        skin_set(vendor_skin_worn);
                        armor_change(armor_worn[0]);
                    }
                    func_L01_0045FDF0(1);
                } else {
                    ((M_4BDBA0 *)vendor_screen)->f84 = 1;
                }
                if (((M_4BDBA0 *)vendor_screen)->f50 == 3 || ((M_4BDBA0 *)vendor_screen)->f50 == 5) {
                    func_L01_004AABF0(0, 0x11, ((M_4BDBA0 *)vendor_screen)->f28);
                }
            }
        }
        if (level_current == 3 && ((M_4BDBA0 *)vendor_screen)->f5C == 0 &&
            !((M_4BDBA0 *)vendor_screen)->u.e[((M_4BDBA0 *)vendor_screen)->cur].b18 &&
            !((M_4BDBA0 *)vendor_screen)->u.e[((M_4BDBA0 *)vendor_screen)->cur].b19) {
            VendorSkinButtonRow *row = &((M_4BDBA0 *)vendor_screen)->u.e[((M_4BDBA0 *)vendor_screen)->cur];
            if (row->id != 0x67 && row->id != 0x16 && ((M_4BDBA0 *)vendor_screen)->f50 == 0 &&
                (*(s32 *)(hero_pad + 0x1C4) & 0x80)) {
                vendor_close_argument = 0;
                ((M_4BDBA0 *)vendor_screen)->f758 = 1;
                ((M_4BDBA0 *)vendor_screen)->f760 = row->id;
                ((M_4BDBA0 *)vendor_screen)->f75C = row->id;
                vendor_close();
            }
        }
        if (*(s32 *)(hero_pad + 0x1C4) & 0x10) {
            vendor_close();
        }
    }
    if (((M_4BDBA0 *)vendor_screen)->u.e[((M_4BDBA0 *)vendor_screen)->cur].b4 == 1) {
        item_id = ((M_4BDBA0 *)vendor_screen)->u.e[((M_4BDBA0 *)vendor_screen)->cur].id;
        if (((VendorSkinButtonWeaponInfo *)weapon_table_l01)[item_weapon_rows[item_id]].b0 && item_owned[item_id]) {
            hud_weapon_icon_set(((VendorSkinButtonWeaponInfo *)weapon_table_l01)[item_weapon_rows[item_id]].h38, 0);
            hud_weapon_ammo_text(item_ammo[item_id], ((VendorSkinButtonWeaponInfo *)weapon_table_l01)[item_weapon_rows[item_id]].h8A);
            hud_weapon_xp_update(item_id);
        }
    }
}
/* localdecomp:end func_L01_004BDBA0 */
