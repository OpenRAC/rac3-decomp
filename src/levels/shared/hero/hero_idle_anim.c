#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/weapon.h"

/* localdecomp:start func_L04_004EFEC0 */


extern struct Hero hero;
extern s32 D_L04_001DBBD4;
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_marcadia[];
extern s32 hero_item_in_slot(s32);
extern s32 hero_low_health(void);

/* Picks the hero's standing animation: special ones for hero forms 1 and 3, one from the held
   item's row when a0 allows it, 74 at low health, otherwise 0. */
s32 hero_idle_anim(s32 allow_item) {
    switch (hero.body_kind) {
    case 1:
        return D_L04_001DBBD4 == 0 ? 20 : 29;
    case 3:
        return 1;
    }
    if (allow_item != 0 && hero.firing_held != 0 && hero.gun_points_up == 0) {
        s32 item = hero_item_in_slot(0);
        return ((struct WeaponRow *)(item_weapon_rows[item] * 240 + (u8 *)weapon_table_marcadia))->fire_anim;
    }
    return hero_low_health() ? 74 : 0;
}
/* localdecomp:end func_L04_004EFEC0 */
