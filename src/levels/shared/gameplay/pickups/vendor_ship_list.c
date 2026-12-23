#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/pickups/vendor_ship_list.h"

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
} ArmorListRow;
typedef struct {
    u8 pad0[320];
    ArmorListRow items[96];
    s32 count;
} ArmorList;
typedef struct {
    s32 v[5];
} ArmorPriceTable;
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
} GuiTableElement;

/* declared by functions of L01_004BA278.c, which this file was cut from */
extern VendorScreenState vendor_screen[];

/* localdecomp:start func_L01_004BB330 */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
} ShipUpgradeInfo;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    u8 b20;
    u8 p21[3];
} ShipUpgradeRow;
typedef struct {
    u8 p0[320];
    ShipUpgradeRow e[42];
    u8 p1[1856 - 320 - 42 * 36];
    s32 count;
} ShipUpgradeList;
extern const ShipUpgradeInfo ship_upgrade_table[];
extern u32 ship_config;
__asm__(".extern D_001D54D0, 16");
extern ShipUpgradeList vendor_screen_004BB330;
extern s32 skill_points_earned(void);
extern s32 shop_owned_flag_test(s32 a0);
extern s32 text_get(s32);

/* Builds the vendor's Ship Upgrades list from the 38-entry upgrade table, keeping the entries
   whose skill point requirement is met. An owned upgrade costs 0, and each row records whether
   it matches the current ship configuration. */
void vendor_ship_list(void) {
    s32 skill_points;
    s32 i;

    skill_points = skill_points_earned();
    vendor_screen_004BB330.count = 0;
    for (i = 0; i < 38; i++) {
        if (skill_points < ship_upgrade_table[i].f14) {
            continue;
        }
        vendor_screen_004BB330.e[vendor_screen_004BB330.count].f4 = ship_upgrade_table[i].f18;
        if (shop_owned_flag_test(ship_upgrade_table[i].f0) != 0) {
            vendor_screen_004BB330.e[vendor_screen_004BB330.count].f4 = 0;
        }
        vendor_screen_004BB330.e[vendor_screen_004BB330.count].f0 = ship_upgrade_table[i].f10;
        vendor_screen_004BB330.e[vendor_screen_004BB330.count].f14 = text_get(ship_upgrade_table[i].f4);
        vendor_screen_004BB330.e[vendor_screen_004BB330.count].f1C = ship_upgrade_table[i].f1C;
        vendor_screen_004BB330.e[vendor_screen_004BB330.count].f8 = ship_upgrade_table[i].f8;
        vendor_screen_004BB330.e[vendor_screen_004BB330.count].fC = ship_upgrade_table[i].fC;
        vendor_screen_004BB330.e[vendor_screen_004BB330.count].f10 = ship_upgrade_table[i].f0;
        vendor_screen_004BB330.e[vendor_screen_004BB330.count].b20 = (ship_upgrade_table[i].f8 & ship_config) == ship_upgrade_table[i].fC;
        vendor_screen_004BB330.count++;
    }
}
/* localdecomp:end func_L01_004BB330 */

LINKER_REMNANT("asm/levels", func_L01_004BB4D8);
