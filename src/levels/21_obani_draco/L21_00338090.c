#include "common.h"

/* localdecomp:start func_L21_00338090 */
extern s32 func_L01_0043B568(s32, s32, s32);
extern s32 func_00382468(s32);
extern s32 func_L21_00337F08(void *, s32, s32);
extern s32 D_L21_001DED9C[];

/* Sends the boss to the fight position next to its current one, one step up or down at random,
   wrapping around the six positions. */
void func_L21_00338090(void *moby) {
    s32 boss;
    s32 k;
    s32 coin;
    s32 slot;
    u8 *boss_funcs;

    boss = D_L21_001DED9C[0];
    boss += *(s32 *)((u8 *)(*(void **)((u8 *)moby + 0x68)) + 0x24) << 8;
    boss_funcs = (u8 *)func_L01_0043B568(0x1BC5, 0, 0x44);
    coin = func_00382468(2);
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
    func_L21_00337F08(moby, slot, 0);
}
/* localdecomp:end func_L21_00338090 */

/* localdecomp:start func_L21_00338150 */
extern s32 func_L01_0043B568(s32, s32, s32);
extern s32 D_L21_001DED9C[];
/* Calls the boss's state-change function with 0 unless it reports being busy. */
void func_L21_00338150(void *moby) {
    u8 *boss_funcs;
    s32 boss;
    boss = D_L21_001DED9C[0] + ((*(s32 *)(*(u8 **)((u8 *)moby + 0x68) + 0x24)) << 8);
    boss_funcs = (u8 *)func_L01_0043B568(0x1BC5, 0, 0x44);
    if (((s32 (*)(s32))(*(void **)(boss_funcs + 0x30)))(boss) != 0) {
        return;
    }
    if (((s32 (*)(s32))(*(void **)(boss_funcs + 0x34)))(boss) != 0) {
        return;
    }
    ((void (*)(s32, s32))(*(void **)(boss_funcs + 0x8)))(boss, 0);
}
/* localdecomp:end func_L21_00338150 */
