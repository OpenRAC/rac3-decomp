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
extern void libc_sprintf(s32, u8 *, s32);

/* localdecomp:start func_L01_004BF4D0 */
extern void vendor_icon_list_draw(void);

/* Draws the armor list on the armor screen. */
void vendor_armor_list_draw(void) {
    char buf[4];
    vendor_icon_list_draw();
}
/* localdecomp:end func_L01_004BF4D0 */

/* localdecomp:start func_L01_004BF4F0 */
/* Does nothing; a step of the skin screen's drawing. */
void vendor_skin_list_draw(void) {

}
/* localdecomp:end func_L01_004BF4F0 */

/* localdecomp:start func_L01_004BF4F8 */
extern void vendor_ship_list_draw(void);

/* Draws the upgrade list on the Ship Upgrades screen. */
void vendor_upgrade_list_draw(void) {
    char buf[4];
    vendor_ship_list_draw();
}
/* localdecomp:end func_L01_004BF4F8 */

/* localdecomp:start func_L01_004BF518 */
extern void vendor_draw_weapons(void);

/* Draws the details panel of the weapons screen. */
void vendor_weapons_panel_draw(void) {
    char buf[496];
    vendor_draw_weapons();
}
/* localdecomp:end func_L01_004BF518 */

/* localdecomp:start func_L01_004BF538 */
extern void vendor_armor_screen_update(void);

/* Draws the details panel of the armor screen. */
void vendor_armor_panel_draw(void) {
    char buf[272];
    vendor_armor_screen_update();
}
/* localdecomp:end func_L01_004BF538 */

/* localdecomp:start func_L01_004BF558 */
extern void vendor_skin_screen_update(void);

/* Draws the details panel of the skin screen. */
void vendor_skin_panel_draw(void) {
    char buf[272];
    vendor_skin_screen_update();
}
/* localdecomp:end func_L01_004BF558 */

/* localdecomp:start func_L01_004BF578 */
extern void vendor_ship_screen_update(void);

/* Draws the details panel of the Ship Upgrades screen. */
void vendor_upgrade_panel_draw(void) {
    char buf[272];
    vendor_ship_screen_update();
}
/* localdecomp:end func_L01_004BF578 */

LINKER_REMNANT("asm/levels", func_L01_004BF598);

/* localdecomp:start func_L01_004BF5A0 */
/* Does nothing; a step of the armor screen's drawing. */
void vendor_armor_step_empty(void) {

}
/* localdecomp:end func_L01_004BF5A0 */

/* localdecomp:start func_L01_004BF5A8 */
/* Does nothing; a step of the skin screen's drawing. */
void vendor_skin_step_empty(void) {

}
/* localdecomp:end func_L01_004BF5A8 */

/* localdecomp:start func_L01_004BF5B0 */
/* Does nothing; a step of the Ship Upgrades screen's drawing. */
void vendor_upgrade_step_empty(void) {

}
/* localdecomp:end func_L01_004BF5B0 */

/* localdecomp:start func_L01_004BF5B8 */
extern void vendor_armor_confirm_update(void);

/* Runs the armor screen's text update, probably its button prompts. */
void vendor_armor_confirm_draw(void) {
    char buf[64];
    vendor_armor_confirm_update();
}
/* localdecomp:end func_L01_004BF5B8 */

/* localdecomp:start func_L01_004BF5D8 */
extern void vendor_skin_confirm_update(void);

/* Runs the skin screen's text update, probably its button prompts. */
void vendor_skin_confirm_draw(void) {
    char buf[64];
    vendor_skin_confirm_update();
}
/* localdecomp:end func_L01_004BF5D8 */

/* localdecomp:start func_L01_004BF5F8 */
extern void vendor_ship_confirm_update(void);

/* Runs the Ship Upgrades screen's text update, probably its button prompts. */
void vendor_upgrade_confirm_draw(void) {
    char buf[64];
    vendor_ship_confirm_update();
}
/* localdecomp:end func_L01_004BF5F8 */

/* localdecomp:start func_L01_004BF618 */
extern VendorScreenState vendor_screen[];

/* Sets the flag at +0x10 on every vendor row for the given item. */
void vendor_flag_item_rows(s32 item_id) {
    s32 i;
    for (i = 0; i < (*(VendorFlagScreen *)&vendor_screen).count; i++) {
        if ((*(VendorFlagScreen *)&vendor_screen).e[i].type == item_id) {
            (*(VendorFlagScreen *)&vendor_screen).e[i].b16 = 1;
        }
    }
}
/* localdecomp:end func_L01_004BF618 */

/* localdecomp:start func_L01_004BF660 */
extern s32 vendor_discount_check(void);
extern s32 vendor_special_items_check(void);
extern s32 vendor_is_special[];
/* Refreshes the vendor's state flags: the discount flag on a normal vendor, or the special-item
   flags on the special one. */
void vendor_flags_refresh(void) {
    if (vendor_is_special[0] == 0) {
        ((void (*)(void))vendor_discount_check)();
    } else {
        ((void (*)(void))vendor_special_items_check)();
    }
}
/* localdecomp:end func_L01_004BF660 */

/* localdecomp:start func_L01_004BF698 */
extern VendorScreenState vendor_screen[];

extern VendorSaveFlags player_bolts;
extern u8 D_00142CB5[];
extern u8 D_00142CB1[];
extern u8 D_00142CB3[];
extern u8 D_00142CB6[];
extern u8 D_00142CB0[];
extern s32 vendor_special_complete_last;
extern void vendor_flag_item_rows(s32);

/* Flags the rows of items 16, 17, 19, 21 and 22 according to saved bits, counts the flagged rows
   not yet bought, and records whether the number of those items flagged or owned equals the
   number of ordinary rows. Returns 1 when that result changed. */
s32 vendor_special_items_check(void) {
    s32 have_count, ordinary_rows, i, complete, item_id;
    if (player_bolts.f72 & 2) vendor_flag_item_rows(21);
    if (player_bolts.f72 & 4) vendor_flag_item_rows(17);
    if (player_bolts.f72 & 8) vendor_flag_item_rows(19);
    if (player_bolts.f72 & 0x10) vendor_flag_item_rows(22);
    if (player_bolts.f72 & 0x20) vendor_flag_item_rows(16);
    ordinary_rows = 0;
    have_count = 0;
    (*(VendorFlagScreen *)&vendor_screen).f1912 = 0;
    for (i = 0; i < (*(VendorFlagScreen *)&vendor_screen).count; i++) {
        item_id = (*(VendorFlagScreen *)&vendor_screen).e[i].type;
        if (item_id == 16 || item_id == 17 || item_id == 19 || item_id == 21 || item_id == 22) {
            if ((*(VendorFlagScreen *)&vendor_screen).e[i].b4 == 0 && (*(VendorFlagScreen *)&vendor_screen).e[i].b16 != 0) (*(VendorFlagScreen *)&vendor_screen).f1912++;
        }
    }
    if ((player_bolts.f72 & 2) || D_00142CB5[0]) have_count = 1;
    if ((player_bolts.f72 & 4) || D_00142CB1[0]) have_count++;
    if ((player_bolts.f72 & 8) || D_00142CB3[0]) have_count++;
    if ((player_bolts.f72 & 0x10) || D_00142CB6[0]) have_count++;
    if ((player_bolts.f72 & 0x20) || D_00142CB0[0]) have_count++;
    for (i = 0; i < (*(VendorFlagScreen *)&vendor_screen).count; i++) {
        if ((*(VendorFlagScreen *)&vendor_screen).e[i].b19 == 0) ordinary_rows++;
    }
    complete = have_count == ordinary_rows;
    (*(VendorFlagScreen *)&vendor_screen).f1904 = complete;
    if (vendor_special_complete_last != complete) {
        vendor_special_complete_last = complete;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_004BF698 */

/* localdecomp:start func_L01_004BF900 */
extern VendorScreenState vendor_screen[];
extern s32 D_001426A8[];
extern s32 vendor_discount_last;
/* Turns on the vendor's discount flag when bit 0 of the saved word is set, and returns 1 when
   the flag has changed since the last call. */
s32 vendor_discount_check(void) {
    if (D_001426A8[0] & 1) {
        (*(VendorDiscountScreen *)&vendor_screen).v = 1;
    }
    if (vendor_discount_last != (*(VendorDiscountScreen *)&vendor_screen).v) {
        vendor_discount_last = (*(VendorDiscountScreen *)&vendor_screen).v;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_004BF900 */

/* localdecomp:start func_L01_004BF948 */
/* Does nothing; a step of the special vendor's drawing. */
void vendor_special_step_empty(void) {

}
/* localdecomp:end func_L01_004BF948 */

/* localdecomp:start func_L01_004BF950 */
extern VendorScreenState vendor_screen[];
extern void disc_read_cancel(void);

/* Calls a routine that probably closes the current preview text, then clears the menu's two
   preview flags. */
void vendor_preview_clear(void) {
    u8 *menu;
    disc_read_cancel();
    menu = (u8 *)vendor_screen;
    menu[0x89] = 0;
    menu[0x88] = 0;
}
/* localdecomp:end func_L01_004BF950 */
