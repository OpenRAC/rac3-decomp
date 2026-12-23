#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_0032F520 */
typedef struct { char pad[0x84]; unsigned short v; char pad2[0xF0-0x86]; } LevelWeaponRow;
extern unsigned char story_flags[];
extern unsigned char item_owned[];
extern unsigned char item_new[];
extern unsigned char item_weapon_rows[];
extern int item_ammo[];
extern LevelWeaponRow weapon_table_l03[1];
void objectives_refresh_all(void);
void quick_select_remove(int a);
void recent_guns_remove(int a);
void func_L03_0035AD98(void);
s32 hero_item_request(int a);
s32 vendor_stock_add(int a);
/* Takes back the item lent for a challenge (id at `story_flags`+0xD6): removes it from the
   inventory, empties its ammo, puts it back in the vendor's stock and clears the loan. */
void challenge_return_lent_item(void) {
    int item = story_flags[0xD6];
    if (item != 0) {
        item_owned[item] = 0;
        item_new[item] = 0;
        objectives_refresh_all();
        quick_select_remove(item);
        recent_guns_remove(item);
        if (((LevelWeaponRow *)weapon_table_l03)[item_weapon_rows[item]].v != 0) {
            item_ammo[item] = 0;
        } else if (item == 0x87) {
            func_L03_0035AD98();
        }
        hero_item_request(9);
        vendor_stock_add(item);
    }
    story_flags[0xD6] = 0;
}
/* localdecomp:end func_L03_0032F520 */
