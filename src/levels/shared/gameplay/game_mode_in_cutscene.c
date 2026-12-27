#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"

typedef struct {
    u8 pad0[124];
    s32 value;
    u8 pad80[112];
} VendorPricedRow;

/* localdecomp:start func_L01_004BA800 */
extern s32 game_mode_requested;
extern s32 game_mode_current;
__asm__(".extern D_L01_001D6690, 16");
__asm__(".extern D_L01_001D6694, 16");

/* Returns 1 if the value at `game_mode_requested` or the game mode `game_mode_current` is 2 (cutscene),
   otherwise 0. */
s32 game_mode_in_cutscene(void) {
    s32 in_cutscene;

    in_cutscene = 0;
    if (game_mode_requested == 2 || game_mode_current == 2) {
        in_cutscene = 1;
    }
    return in_cutscene;
}
/* localdecomp:end func_L01_004BA800 */

/* localdecomp:start func_L01_004BA830 */


extern struct VendorScreen vendor_screen[];
extern u8 item_weapon_rows[];
extern VendorPricedRow weapon_table_l01[];
extern s32 weapon_row_at_level(VendorPricedRow *, s32, s32);

/*
 * Returns the price of the highlighted vendor row: the level-5 row for an upgrade entry, otherwise
 * the item's current row (0 if the entry's byte +0x10 is set), with 10% off when the menu word is
 * set.
 */
s32 vendor_price(void) {
    VendorPricedRow info;
    s32 price = 0;
    s32 cursor = vendor_screen[0].cur;

    if (vendor_screen[0].slots[cursor].unk_11 != 0) {
        price = 0;
        if (weapon_row_at_level(&info, vendor_screen[0].slots[cursor].item_weapon_row_index, 5) != 0) {
            price = info.value;
        }
    } else if (vendor_screen[0].slots[cursor].unk_10 == 0) {
        price = (item_weapon_rows[vendor_screen[0].slots[cursor].item_weapon_row_index])[weapon_table_l01].value;
    }
    if (vendor_screen[0].unk_77C != 0) {
        price = price * 9 / 10;
    }
    return price;
}
/* localdecomp:end func_L01_004BA830 */

/* localdecomp:start func_L01_004BA8F8 */
typedef struct {
    s32 id;
    u8 is_ammo;
    u8 unk_05[3];
    s32 unk_08;
    s32 f12;
    u8 b16;
    u8 is_upgrade;
    u8 b18;
    u8 b19;
} E_004BA8F8;
typedef struct {
    u8 pad0[320];
    E_004BA8F8 e[76];
} T_004BA8F8;

/* Fills vendor row `row` with `item`; `is_ammo` marks an ammo row and `is_upgrade` an upgrade
   row. */
void vendor_row_set(s32 row, s32 item, u8 is_ammo, u8 is_upgrade) {
    ((T_004BA8F8 *)vendor_screen)->e[row].id = item;
    ((T_004BA8F8 *)vendor_screen)->e[row].is_ammo = is_ammo;
    ((T_004BA8F8 *)vendor_screen)->e[row].b18 = 0;
    ((T_004BA8F8 *)vendor_screen)->e[row].f12 = 0xCDB;
    ((T_004BA8F8 *)vendor_screen)->e[row].b16 = 0;
    ((T_004BA8F8 *)vendor_screen)->e[row].unk_08 = 0;
    ((T_004BA8F8 *)vendor_screen)->e[row].is_upgrade = is_upgrade;
}
/* localdecomp:end func_L01_004BA8F8 */

/* localdecomp:start func_L01_004BA940 */
typedef struct {
    s32 type;
    u8 unk_04;
    u8 unk_05[7];
    s32 w12;
    u8 b16;
    u8 b17;
    u8 b18;
    u8 b19;
} VendorListEntry;
typedef struct {
    u8 unk_00[320];
    VendorListEntry e[76];
} B_004BA940;

/* Fills vendor row `row` with a special entry: kind 0 sets bytes +4 and +0x12, kind 1 sets byte
   +0x13. */
void vendor_special_rows_set(s32 row, s32 kind) {
    (*(B_004BA940 *)&vendor_screen).e[row].type = kind;
    (*(B_004BA940 *)&vendor_screen).e[row].unk_04 = kind == 0;
    (*(B_004BA940 *)&vendor_screen).e[row].b18 = kind == 0;
    (*(B_004BA940 *)&vendor_screen).e[row].b19 = kind == 1;
    (*(B_004BA940 *)&vendor_screen).e[row].b16 = 0;
    (*(B_004BA940 *)&vendor_screen).e[row].w12 = 0xCDB;
    (*(B_004BA940 *)&vendor_screen).e[row].b17 = 0;
}
/* localdecomp:end func_L01_004BA940 */

/* localdecomp:start func_L01_004BA990 */

extern void vendor_stock_add(s32);

/* Adds to the vendor stock every item, except item 9, whose current weapon row has a nonzero
   first byte. */
void vendor_stock_add_upgrades(void) {
    s32 item;
    for (item = 0; item < 156; item++) {
        u8 *row_index = &item_weapon_rows[item];
        if (item != 9 && ((Ent4B6DF8 *)&weapon_table_l01)[*row_index].active) {
            vendor_stock_add(item);
        }
    }
}
/* localdecomp:end func_L01_004BA990 */
