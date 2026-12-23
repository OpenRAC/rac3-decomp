#include "common.h"
#include "names/levels/data_20.h"
#include "names/levels/level_20.h"

/* localdecomp:start func_L20_003FF358 */
typedef int u128_003FF358 __attribute__((mode(TI)));
typedef struct { u8 pad[0x30]; u128_003FF358 v30; u8 pad40[0x40]; } SoldierBotL20Cuboid;
typedef struct {
    u8 pad0[0x350];
    u128_003FF358 v350;
    u8 pad360[0x380 - 0x360];
    s32 i380;
    s32 i384;
    s32 i388;
    s32 i38C;
    u8 pad390[0x398 - 0x390];
    s32 i398;
    u8 pad39C[0x3A4 - 0x39C];
    s32 i3A4;
    u8 pad3A8[0x3E0 - 0x3A8];
    s32 i3E0;
    u8 pad3E4[0x3FC - 0x3E4];
    s32 i3FC;
} SoldierBotL20ModeVars;
typedef struct { u8 pad0[0x10]; u128_003FF358 v10; u8 pad20[0x48]; SoldierBotL20ModeVars *p68; } SoldierBotL20ModeMoby;
extern SoldierBotL20Cuboid *cuboid_table;
typedef struct { s16 h0; s16 h2; u8 pad4[0x2C]; } SoldierBotL20ShapeGroup;
typedef struct { u8 hdr[0x30]; SoldierBotL20ShapeGroup e[1]; } SoldierBotL20ShapeGroupTable;
extern SoldierBotL20ShapeGroupTable *shape_group_table __attribute__((section(".data")));

/* Chooses the behavior mode stored at pvars +0x3E0 (1 to 6) from whichever of the trigger ids
   and flags in the pvars are set. Modes 4 and 5 also store a home position at pvars +0x350. */
void soldier_bot_l20_pick_mode(SoldierBotL20ModeMoby *moby) {
    SoldierBotL20ModeVars *pvars = moby->p68;
    pvars->i3E0 = 1;
    if (pvars->i384 != -1) {
        pvars->i3E0 = 2;
    } else if (pvars->i388 != -1) {
        pvars->i3E0 = 5;
        pvars->v350 = cuboid_table[pvars->i388].v30;
    } else if (pvars->i380 != -1) {
        pvars->i3E0 = 3;
    } else if (pvars->i38C != -1 && shape_group_table->e[pvars->i38C].h2 != 0) {
        pvars->i3E0 = 6;
    } else if (pvars->i398 != 0 || pvars->i3FC != 0) {
        pvars->i3E0 = 4;
        pvars->v350 = moby->v10;
    }
    if (pvars->i3A4 != -1 && *(long *)&pvars->i380 == -1 && *(long *)&pvars->i388 == -1) {
        pvars->i3E0 = 5;
    }
}
/* localdecomp:end func_L20_003FF358 */
