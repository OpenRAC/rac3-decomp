#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/weapon.h"


/* localdecomp:start func_L23_004C16D8 */
extern struct Hero hero;
extern u8 item_weapon_rows[];

extern struct WeaponRow weapon_table_holostar[];
extern s32 holostar_fight_body1_active;
extern s32 hero_item_in_slot(s32 a);
extern s32 hero_low_health(void);

/* Returns the animation id the hero should play at rest, which depends on the body being
   controlled, the held item (when `use_item_anim` is set) and whether health is low. */
s32 hero_rest_anim(s32 use_item_anim) {
    s32 body_kind = hero.body_kind;
    s32 item;
    switch (body_kind) {
    case 1:
        return holostar_fight_body1_active == 0 ? 0x14 : 0x1D;
    case 2:
        return 0;
    case 3:
        return 1;
    }
    if (use_item_anim != 0 && hero.firing_held != 0 && hero.gun_points_up == 0) {
        item = hero_item_in_slot(0);
        return (&weapon_table_holostar[0] + item_weapon_rows[item])->fire_anim;
    }
    if (hero_low_health() == 0) {
        return hero.strafe_flag_wade != 0 ? 0x55 : 0;
    }
    return 0x4A;
}
/* localdecomp:end func_L23_004C16D8 */
