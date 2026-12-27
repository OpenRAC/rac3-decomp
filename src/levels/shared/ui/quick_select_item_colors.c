#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/weapon.h"

LINKER_REMNANT("asm/levels", func_L01_004CD878);

/* localdecomp:start func_L01_004CD880 */

extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_l01[];
extern s32 quick_select_level_colors[2];
extern s32 weapon_max_level(s32);

/* Gives an item's quick select colors: a color chosen by its weapon level, plus two highlight
   colors that are nonzero only when its row's first byte is set and `weapon_max_level` is
   positive for it. */
void quick_select_item_colors(s32 item, s32 *highlight_0, s32 *highlight_1, s32 *level_color) {
    *highlight_0 = 0;
    *highlight_1 = 0;
    *level_color = quick_select_level_colors[(weapon_table_l01 + item_weapon_rows[item])->level];
    if (weapon_table_l01[item_weapon_rows[item]].is_weapon != 0) {
        if (weapon_max_level(item) > 0) {
            *highlight_0 = 0x706EC8FF;
            *highlight_1 = 0x706EC8FF;
        }
    }
}
/* localdecomp:end func_L01_004CD880 */
