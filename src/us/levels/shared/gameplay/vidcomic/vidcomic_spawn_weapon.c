#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_gameplay_records.h"
#include "structs/moby.h"

extern struct Hero hero_us;
extern struct VidcomicSpawnWeaponRecord *moby_spawn_us(s32, s32);

/* localdecomp:start func_L30_004E17D0 */
/* Spawns a helper moby whose class depends on the hero's mode value at offset 0x1B04 (0x15D5,
 * 0x1C7D, 0x1C7E or 0x1C7C), stores it in the hero's data and copies the flags from the hero's
 * current target. */
void vidcomic_spawn_weapon_us(void) {
    struct VidcomicSpawnWeaponRecord *obj = 0;

    switch (hero_us.vidcomic_weapon) {
    case 1:
        obj = moby_spawn_us(0x15D5, 0x80);
        break;
    case 2:
        obj = moby_spawn_us(0x1C7D, 0x80);
        break;
    case 4:
        obj = moby_spawn_us(0x1C7E, 0x80);
        break;
    case 3:
    case 5:
        obj = moby_spawn_us(0x1C7C, 0x80);
        break;
    default:
        break;
    }

    if (obj != 0) {
        hero_us.vidcomic_weapon_moby = obj;
        obj->unk_32 = 0x20;
        obj->unk_31 = 1;
        obj->light = hero_us.body_moby->light;
    }
}
/* localdecomp:end func_L30_004E17D0 */
