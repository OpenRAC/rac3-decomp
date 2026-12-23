#include "common.h"
#include "names/levels/boot_elf.h"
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
typedef struct { u8 p0[72]; s32 f72; } A_4BBAF0;
typedef struct {
    s32 type;
    u8 b4;
    u8 p5[11];
    u8 b16;
    u8 p17[2];
    u8 b19;
} E_4BBAF0;
typedef struct {
    u8 p0[320];
    E_4BBAF0 e[76];
    u8 p1[1856 - 320 - 76 * 20];
    s32 count;
    u8 p2[44];
    s32 f1904;
    u8 p3[4];
    s32 f1912;
} B_4BBAF0;
typedef struct {
    char pad[1916];
    s32 v;
} Unk244740;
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

/* localdecomp:start func_L01_004BAA20 */
typedef struct {
    s32 type;
    u8 b4;
    u8 p5[11];
    u8 b16;
    u8 p17[2];
    u8 b19;
} VendorListRow;
typedef struct {
    u8 pad0[0x5C];
    s32 f5C;
    u8 pad60[0x20];
    s32 cur;
    u8 pad84[0xBC];
    VendorListRow e[76];
    u8 pad730[0x10];
    s32 count;
    s32 f744;
    u8 pad748[0x28];
    s32 f770;
    u8 pad774[8];
    s32 f77C;
} VendorListMenu;
typedef struct {
    u8 p0;
    u8 b1;
    u8 p2[0x82];
    u16 h84;
    u8 p86[4];
    u16 h8A;
    u8 p8C[0x64];
} VendorListWeaponRow;
extern VendorScreenState vendor_screen[];
extern VendorPricedRow weapon_table_l01[];
extern u8 item_weapon_rows[];
extern u16 vendor_stock[] __attribute__((section(".sdata")));
extern s32 item_ammo[];
extern u8 item_owned[];
extern s32 level_current;
extern s32 challenge_mode_active(void);
extern void vendor_stock_add_upgrades(void);
extern void vendor_row_set(s32 i, s32 id, u8 b4, u8 b17);
extern void vendor_special_rows_set(s32 i, s32 type);
extern void vendor_flags_refresh(void);
extern s32 skin_available(s32 a0);

/* Rebuilds the vendor's list: ammo rows for items short of ammo, a special row, then weapons not
   yet owned and, in challenge mode, upgrades. The cursor stays on the previously selected item. */
void vendor_weapon_list(s32 remote_ammo_only) {
    s32 ammo_only;
    s32 selected_item;
    s32 i;
    s32 item;
    u32 stock_entry;
    u32 owned;

    ammo_only = 1;
    if (((VendorListMenu *)vendor_screen)->f5C == 0) {
        ammo_only = remote_ammo_only;
    }
    ((VendorListMenu *)vendor_screen)->count = 0;
    selected_item = ((VendorListMenu *)vendor_screen)->e[((VendorListMenu *)vendor_screen)->cur].type;
    if (challenge_mode_active() != 0) {
        vendor_stock_add_upgrades();
    }
    if (((VendorListMenu *)vendor_screen)->f744 == 0) {
        for (i = 0; i < 32; i++) {
            stock_entry = vendor_stock[i];
            if ((u16)stock_entry == 0xFFFF) {
                continue;
            }
            owned = (u16)stock_entry >> 15;
            item = stock_entry & 0x3FFF;
            if (!owned) {
                continue;
            }
            if (((VendorListWeaponRow *)weapon_table_l01)[item_weapon_rows[item]].h84 == 0) {
                continue;
            }
            if (item_ammo[item] >= ((VendorListWeaponRow *)weapon_table_l01)[item_weapon_rows[item]].h8A) {
                continue;
            }
            if (((VendorListMenu *)vendor_screen)->f5C != 0 && (item == 16 || item == 17 || item == 19 || item == 21 || item == 22)) {
                continue;
            }
            vendor_row_set(((VendorListMenu *)vendor_screen)->count, item, 1, 0);
            ((VendorListMenu *)vendor_screen)->count++;
        }
        vendor_special_rows_set(((VendorListMenu *)vendor_screen)->count, 0);
        ((VendorListMenu *)vendor_screen)->count++;
        for (i = 0; i < 32; i++) {
            stock_entry = vendor_stock[i];
            if ((u16)stock_entry == 0xFFFF) {
                continue;
            }
            owned = (u16)stock_entry >> 15;
            item = stock_entry & 0x3FFF;
            if (!owned && ammo_only == 0 && !(stock_entry & 0x4000)
                && (!(item == 16 || item == 17 || item == 19 || item == 21 || item == 22)
                    || (challenge_mode_active() != 0 && ((VendorListWeaponRow *)weapon_table_l01)[item_weapon_rows[item]].b1 != 4))) {
                vendor_row_set(((VendorListMenu *)vendor_screen)->count, item, 0, 0);
                ((VendorListMenu *)vendor_screen)->count++;
            } else if (ammo_only == 0 && (vendor_stock[i] & 0x8000) && challenge_mode_active() != 0
                       && ((VendorListWeaponRow *)weapon_table_l01)[item_weapon_rows[item]].b1 == 4 && item != 151) {
                vendor_row_set(((VendorListMenu *)vendor_screen)->count, item, 0, 1);
                ((VendorListMenu *)vendor_screen)->count++;
            }
        }
    } else {
        for (i = 0; i < 32; i++) {
            if (vendor_stock[i] == 0xFFFF) {
                continue;
            }
            item = vendor_stock[i] & 0x3FFF;
            if (item == 16 || item == 17 || item == 19 || item == 21 || item == 22) {
                vendor_row_set(((VendorListMenu *)vendor_screen)->count, item, item_owned[item] != 0, 0);
                ((VendorListMenu *)vendor_screen)->count++;
            }
        }
    }
    vendor_flags_refresh();
    if ((((VendorListMenu *)vendor_screen)->f744 != 0 && ((VendorListMenu *)vendor_screen)->f770 == 0)
        || (((VendorListMenu *)vendor_screen)->f744 == 0 && (((VendorListMenu *)vendor_screen)->f77C == 0 || skin_available(5) == 0) && (level_current == 3 || level_current == 6))) {
        vendor_special_rows_set(((VendorListMenu *)vendor_screen)->count, 1);
        ((VendorListMenu *)vendor_screen)->count++;
    }
    for (i = 0; i < ((VendorListMenu *)vendor_screen)->count; i++) {
        if (((VendorListMenu *)vendor_screen)->e[i].type == selected_item) {
            ((VendorListMenu *)vendor_screen)->cur = i;
        }
    }
    if (((VendorListMenu *)vendor_screen)->cur > ((VendorListMenu *)vendor_screen)->count - 1) {
        ((VendorListMenu *)vendor_screen)->cur = ((VendorListMenu *)vendor_screen)->count - 1;
    } else if (((VendorListMenu *)vendor_screen)->cur < 0) {
        ((VendorListMenu *)vendor_screen)->cur = 0;
    }
}
/* localdecomp:end func_L01_004BAA20 */
