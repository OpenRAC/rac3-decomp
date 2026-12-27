#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/ui_types.h"
#include "structs/weapon.h"
#include "structs/globals_gameplay.h"

/*
 * NTSC-U version of `hud_weapon_fill` in src/levels/shared/ui/gui_element_set_bar_width.c.
 * Constants changed from PAL to NTSC-U: 8 -> 10.
 */
extern void *gui_manager_init_us();
extern u8 gui_manager_l01_us[];

/* localdecomp:start func_L01_00475078 */
/* Ps2EeAs only uses $gp for these if it knows they are small before the use. */
__asm__(".extern D_L01_001D8048_00475078, 1");
__asm__(".extern D_L01_001D8049_00475078, 1");
extern u8 D_L01_001D8048_00475078;
extern u8 D_L01_001D8049_00475078;
extern s32 D_L01_001D6694_00475078;       /* no size hint: Ps2EeAs reads it with `lui` */
extern u8 item_weapon_rows_us[];
extern s32 item_ammo_us[];
extern s32 player_bolts_us[];
extern u8 weapon_table_l01_us[];
extern s32 func_003E82F8(void);   /* its (unused) result keeps $v0 busy: the next temporary is $v1 */
extern s32 func_003E6A60(void *);
extern void *func_003E6518(s32);
extern void func_003E6F18(void *, s32);
extern s32 hud_held_weapon(void);
extern void hud_weapon_icon_set(s32, s32);
extern void hud_weapon_ammo_text_us(s32, s32);
extern void hud_weapon_xp_update(s32);
extern void hud_weapon_show(s32);


/*
 * Each gameplay frame with a hand item other than the wrench: its icon, recent_guns[1] and [2]
 * smaller, the ammo, the XP bar and V label; keeps the weapon HUD up for 20 more frames. The game
 * block's address is written at each read (a pointer local would tie the recent gun to its
 * register).
 */
void hud_weapon_fill_us(void) {
    CardScreenRecheckGuiManager *group;
    CardScreenRecheckGuiManager *list;
    s32 item;

    if (D_L01_001D8049_00475078 != 0) {
        return;
    }
    func_003E82F8();
    list = (CardScreenRecheckGuiManager *)gui_manager_l01_us;
    if (list->unk_04) group = list;
    else group = gui_manager_init_us(list);
    func_003E6A60(group);
    if (D_L01_001D6694_00475078 != 5 && D_L01_001D8048_00475078 == 0) {
        item = hud_held_weapon();
        if (item != 0) {
            hud_weapon_icon_set(((struct WeaponRow *)weapon_table_l01_us)[item_weapon_rows_us[item]].icon, 0);
            if (((struct PlayerBolts *)player_bolts_us)->item_weapon_row_index != 0) {
                hud_weapon_icon_set(((struct WeaponRow *)weapon_table_l01_us)[item_weapon_rows_us[((struct PlayerBolts *)player_bolts_us)->item_weapon_row_index]].icon, 1);
            } else {
                hud_weapon_icon_set(0, 1);
            }
            if (((struct PlayerBolts *)player_bolts_us)->recent_weapons != 0) {
                hud_weapon_icon_set(((struct WeaponRow *)weapon_table_l01_us)[item_weapon_rows_us[((struct PlayerBolts *)player_bolts_us)->recent_weapons]].icon, 2);
            } else {
                hud_weapon_icon_set(0, 2);
            }
            hud_weapon_ammo_text_us(item_ammo_us[item], ((struct WeaponRow *)weapon_table_l01_us)[item_weapon_rows_us[item]].max_ammo);
            hud_weapon_xp_update(item);
            hud_weapon_show(10);
        }
    }
    D_L01_001D8048_00475078 = 0;
    func_003E6F18(func_003E6518(0), 20);
}
/* localdecomp:end func_L01_00475078 */
