#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/globals_weapons.h"

/* localdecomp:start func_L39_005B9F40 */
extern u8 D_002413B0[] __attribute__((section(".sdata")));
extern int D_001A5000[];

/* Sets flag index (of 60) if it is not set yet and, for indices below 30 other than 24, appends
   the index to the list at D_001A5000. */
void mp_flag_set_and_list(int index)
{
    int i;
    int j;
    int sum;
    int count;
    if (D_002413B0[index] != 0)
        return;
    /* The sum is never used. */
    sum = 0;
    for (j = 0; j < 60; j++)
        if (D_002413B0[j] != 0)
            sum += j;
    D_002413B0[index] = 1;
    if (index >= 0x1e || index == 24)
        return;
    count = 0;
    for (i = 0; i < 60; i++)
        if (D_001A5000[i] != 0)
            count++;
    D_001A5000[count] = index;
}
/* localdecomp:end func_L39_005B9F40 */

/* localdecomp:start func_L39_005B9FD8 */



extern struct MpHero *mp_player_objects[] __attribute__((section(".sdata")));
extern struct MpWeaponTable mp_weapon_table[];

/* Returns a small id for the weapon or source behind a moby: fixed values for some class ids,
   the value stored in a hero record that holds the moby, or the matching row of a 16-entry class
   table; 0xFF if none matches. */
s32 moby_damage_source_id_mp(struct Moby *moby) {
    s32 i;
    s32 j;
    struct MpHero *hero;

    switch (moby->oclass) {
    case 0x1095: return 1;
    case 0x108E:
    case 0x108F:
    case 0x1090: return 5;
    case 0x1087: return 2;
    case 0x1097: return 3;
    case 0x108C: return 4;
    case 0x1099: return 6;
    case 0x10A4: return 7;
    }
    for (i = 0; i < 8; i++) {
        hero = mp_player_objects[i];
        if (hero != 0) {
            if (moby == hero->item_moby) return hero->item_in_hand;
            if (moby->parent != 0 && moby->parent == hero->item_moby) return hero->item_in_hand;
        }
    }
    for (j = 0; j < 16; j++) {
        if (moby->oclass == mp_weapon_table[j].primary) return j;
        if (moby->parent != 0 && moby->parent->oclass == mp_weapon_table[j].primary) return j;
    }
    return 0xFF;
}
/* localdecomp:end func_L39_005B9FD8 */
