#include "common.h"
#include "names/levels/data_20.h"
#include "names/levels/level_20.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/moby.h"

/* localdecomp:start func_L20_003FF358 */
typedef struct {
    u8 pad0[0x350];
    vu0_q pos;
    u8 pad360[0x380 - 0x360];
    s32 unk_380;
    s32 unk_384;
    s32 cuboid_index;
    s32 unk_38C;
    u8 pad390[0x398 - 0x390];
    s32 unk_398;
    u8 pad39C[0x3A4 - 0x39C];
    s32 unk_3A4;
    u8 pad3A8[0x3E0 - 0x3A8];
    s32 unk_3E0;
    u8 pad3E4[0x3FC - 0x3E4];
    s32 unk_3FC;
} SoldierBotL20ModeVars;
extern struct CuboidTable *cuboid_table;
typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ u8 pad4[0x2C];
} SoldierBotL20ShapeGroup;
typedef struct {
    /* 0x00 */ u8 hdr[0x30];
    /* 0x30 */ SoldierBotL20ShapeGroup e[1];
} SoldierBotL20ShapeGroupTable;
extern SoldierBotL20ShapeGroupTable *shape_group_table __attribute__((section(".data")));

/* Chooses the behavior mode stored at pvars +0x3E0 (1 to 6) from whichever of the trigger ids
   and flags in the pvars are set. Modes 4 and 5 also store a home position at pvars +0x350. */
void soldier_bot_l20_pick_mode(struct Moby *moby) {
    SoldierBotL20ModeVars *pvars = *(SoldierBotL20ModeVars **)&moby->pvar;
    pvars->unk_3E0 = 1;
    if (pvars->unk_384 != -1) {
        pvars->unk_3E0 = 2;
    } else if (pvars->cuboid_index != -1) {
        pvars->unk_3E0 = 5;
        pvars->pos = cuboid_table[pvars->cuboid_index].pos;
    } else if (pvars->unk_380 != -1) {
        pvars->unk_3E0 = 3;
    } else if (pvars->unk_38C != -1 && shape_group_table->e[pvars->unk_38C].unk_02 != 0) {
        pvars->unk_3E0 = 6;
    } else if (pvars->unk_398 != 0 || pvars->unk_3FC != 0) {
        pvars->unk_3E0 = 4;
        pvars->pos = *(vu0_q *)&moby->position;
    }
    if (pvars->unk_3A4 != -1 && *(long *)&pvars->unk_380 == -1 && *(long *)&pvars->cuboid_index == -1) {
        pvars->unk_3E0 = 5;
    }
}
/* localdecomp:end func_L20_003FF358 */
