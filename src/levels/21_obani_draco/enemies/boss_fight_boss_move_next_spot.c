#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/obani_draco_records.h"

/* localdecomp:start func_L21_00338090 */
extern s32 class_vtable_get(s32, s32, s32);
extern s32 rand_below(s32);
extern s32 boss_fight_boss_send_to_spot(void *, s32, s32);
extern s32 level_moby_array_base[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ s32 unk_24;
} BossFightBossMoveNextSpotVars;

typedef struct {
    /* 0x00 */ u8 pad_00[0x2C];
    /* 0x2C */ void *unk_2C;
} BossFightBossMoveNextSpotBossFuncs;


/* Sends the boss to the fight position next to its current one, one step up or down at random,
   wrapping around the six positions. */
void boss_fight_boss_move_next_spot(struct Moby *moby) {
    s32 boss;
    s32 k;
    s32 coin;
    s32 slot;
    BossFightBossMoveNextSpotBossFuncs *boss_funcs;

    boss = level_moby_array_base[0];
    boss += ((BossFightBossMoveNextSpotVars *)moby->pvar)->unk_24 << 8;
    boss_funcs = (u8 *)class_vtable_get(0x1BC5, 0, 0x44);
    coin = rand_below(2);
    slot = 1;
    if (coin == 0) {
        slot = -1;
    }
    slot += ((s32 (*)(s32))(boss_funcs->unk_2C))(boss);
    if (slot >= 6) {
        slot = 0;
    } else {
        if (slot <= -1) {
            slot = 5;
        }
    }
    boss_fight_boss_send_to_spot(moby, slot, 0);
}
/* localdecomp:end func_L21_00338090 */

/* localdecomp:start func_L21_00338150 */

typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ s32 unk_24;
} BossFightBossWithdrawVars;

/* Calls the boss's state-change function with 0 unless it reports being busy. */
void boss_fight_boss_withdraw(struct Moby *moby) {
    struct BossFightBossWithdrawBossFuncs *boss_funcs;
    s32 boss;
    boss = level_moby_array_base[0] + ((((BossFightBossWithdrawVars *)moby->pvar)->unk_24) << 8);
    boss_funcs = class_vtable_get(0x1BC5, 0, 0x44);
    if (((s32 (*)(s32))(boss_funcs->unk_30))(boss) != 0) {
        return;
    }
    if (((s32 (*)(s32))(boss_funcs->unk_34))(boss) != 0) {
        return;
    }
    ((void (*)(s32, s32))(boss_funcs->unk_08))(boss, 0);
}
/* localdecomp:end func_L21_00338150 */
