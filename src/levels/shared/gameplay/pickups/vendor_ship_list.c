#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/pickups/vendor_ship_list.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"


/* declared by functions of L01_004BA278.c, which this file was cut from */

/* localdecomp:start func_L01_004BB330 */
typedef struct {
    s32 flag;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    s32 unk_20;
} ShipUpgradeInfo;
typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 flag;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    u8 unk_20;
    u8 unk_21[3];
} ShipUpgradeRow;
typedef struct {
    u8 unk_00[320];
    ShipUpgradeRow e[42];
    u8 p1[1856 - 320 - 42 * 36];
    s32 count;
} ShipUpgradeList;
extern const ShipUpgradeInfo ship_upgrade_table[];
extern u32 ship_config;
__asm__(".extern D_001D54D0, 16");
extern ShipUpgradeList vendor_screen;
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
    vendor_screen.count = 0;
    for (i = 0; i < 38; i++) {
        if (skill_points < ship_upgrade_table[i].unk_14) {
            continue;
        }
        vendor_screen.e[vendor_screen.count].unk_04 = ship_upgrade_table[i].unk_18;
        if (shop_owned_flag_test(ship_upgrade_table[i].flag) != 0) {
            vendor_screen.e[vendor_screen.count].unk_04 = 0;
        }
        vendor_screen.e[vendor_screen.count].unk_00 = ship_upgrade_table[i].unk_10;
        vendor_screen.e[vendor_screen.count].unk_14 = text_get(ship_upgrade_table[i].unk_04);
        vendor_screen.e[vendor_screen.count].unk_1C = ship_upgrade_table[i].unk_1C;
        vendor_screen.e[vendor_screen.count].unk_08 = ship_upgrade_table[i].unk_08;
        vendor_screen.e[vendor_screen.count].unk_0C = ship_upgrade_table[i].unk_0C;
        vendor_screen.e[vendor_screen.count].flag = ship_upgrade_table[i].flag;
        vendor_screen.e[vendor_screen.count].unk_20 = (ship_upgrade_table[i].unk_08 & ship_config) == ship_upgrade_table[i].unk_0C;
        vendor_screen.count++;
    }
}
/* localdecomp:end func_L01_004BB330 */

LINKER_REMNANT("asm/levels", func_L01_004BB4D8);
