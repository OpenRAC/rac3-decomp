#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "structs/hero.h"

typedef struct {
    /* 0x00 */ u8 pad[0x24];
    /* 0x24 */ s32 anim;
    /* 0x28 */ u8 pad2[0xF0 - 0x28];
} HeroIdleItemInfo;

/* localdecomp:start func_L30_004AD910 */
extern struct Hero hero;
extern u8 item_weapon_rows[];

extern u8 weapon_table_vidcomic[];
extern s32 D_001DBBD4;
extern s32 hero_item_in_slot(s32 a);
extern s32 hero_low_health(void);

/* Returns the animation sequence the hero should idle in: depends on the body kind, the weapon
   held (only when allow_weapon is set), low health, and the byte at hero+0x1474. */
s32 hero_l30_idle_sequence(s32 allow_weapon) {
    switch (hero.body_kind) {
    case 3:
        return 1;
    case 1:
        return D_001DBBD4 == 0 ? 0x14 : 0x1D;
    case 5:
        return 1;
    }
    if (allow_weapon != 0 && hero.firing_held != 0 && hero.gun_points_up == 0) {
        s32 item = hero_item_in_slot(0);
        return ((HeroIdleItemInfo *)(weapon_table_vidcomic + item_weapon_rows[item] * 0xF0))->anim;
    }
    if (hero_low_health() == 0)
        return hero.strafe_flag_wade != 0 ? 0x55 : 0;
    return 0x4A;
}
/* localdecomp:end func_L30_004AD910 */
