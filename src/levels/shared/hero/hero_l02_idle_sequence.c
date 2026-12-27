#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/weapon.h"

/* localdecomp:start func_L02_004B6308 */

extern struct Hero hero;
extern u8 item_weapon_rows[];
extern struct WeaponRow weapon_table_florana[];
extern s32 hero_item_in_slot(s32);
extern s32 hero_low_health(void);

/* Returns the sequence the hero should stand in: 1 in disguise, the held weapon's sequence when
   use_weapon is set and a weapon is ready, 74 at low health, 85 when +0x1474 is set, else 0. */
s32 hero_l02_idle_sequence(s32 use_weapon) {
    if (hero.body_kind == 3) {
        return 1;
    }
    if (use_weapon != 0 && hero.firing_held != 0 && hero.gun_points_up == 0) {
        s32 item = hero_item_in_slot(0);
        return ((struct WeaponRow *)(item_weapon_rows[item] * 240 + (u8 *)weapon_table_florana))->fire_anim;
    }
    if (hero_low_health() != 0) {
        return 74;
    }
    if (hero.strafe_flag_wade != 0) {
        return 85;
    }
    return 0;
}
/* localdecomp:end func_L02_004B6308 */
