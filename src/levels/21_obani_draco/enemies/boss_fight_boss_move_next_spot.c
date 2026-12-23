#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L21_00338090 */
extern s32 class_vtable_get(s32, s32, s32);
extern s32 rand_below(s32);
extern s32 boss_fight_boss_send_to_spot(void *, s32, s32);
extern s32 level_moby_array_base[];

/* Sends the boss to the fight position next to its current one, one step up or down at random,
   wrapping around the six positions. */
void boss_fight_boss_move_next_spot(void *moby) {
    s32 boss;
    s32 k;
    s32 coin;
    s32 slot;
    u8 *boss_funcs;

    boss = level_moby_array_base[0];
    boss += *(s32 *)((u8 *)(*(void **)((u8 *)moby + 0x68)) + 0x24) << 8;
    boss_funcs = (u8 *)class_vtable_get(0x1BC5, 0, 0x44);
    coin = rand_below(2);
    slot = 1;
    if (coin == 0) {
        slot = -1;
    }
    slot += ((s32 (*)(s32))(*(void **)(boss_funcs + 0x2C)))(boss);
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
extern s32 class_vtable_get(s32, s32, s32);
extern s32 level_moby_array_base[];
/* Calls the boss's state-change function with 0 unless it reports being busy. */
void boss_fight_boss_withdraw(void *moby) {
    u8 *boss_funcs;
    s32 boss;
    boss = level_moby_array_base[0] + ((*(s32 *)(*(u8 **)((u8 *)moby + 0x68) + 0x24)) << 8);
    boss_funcs = (u8 *)class_vtable_get(0x1BC5, 0, 0x44);
    if (((s32 (*)(s32))(*(void **)(boss_funcs + 0x30)))(boss) != 0) {
        return;
    }
    if (((s32 (*)(s32))(*(void **)(boss_funcs + 0x34)))(boss) != 0) {
        return;
    }
    ((void (*)(s32, s32))(*(void **)(boss_funcs + 0x8)))(boss, 0);
}
/* localdecomp:end func_L21_00338150 */
