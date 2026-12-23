#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"

/* declared by functions of L21_00336EF0.c, which this file was cut from */
extern s32 class_vtable_get(s32, s32, s32);
extern s32 rand_below(s32);

/* localdecomp:start func_L21_00338638 */
typedef struct { void *m[6]; } BossFightSpots;
extern s32 class_vtable_get(s32, s32, s32);
extern s32 rand_below(s32);
extern void boss_fight_tally_fighters(void *);

/* While fewer than the wanted number of helpers are attacking, picks a random idle helper in the
   fight positions and orders it into state 1. */
void boss_fight_helpers_recall(void *moby, s32 wanted) {
    u8 *pvars;
    u8 *helper_funcs;
    BossFightSpots *positions;
    s32 tries;
    s32 idle_count;
    s32 i;
    void *helper;
    s32 idle_slots[6];

    pvars = *(u8 **)((u8 *)moby + 0x68);
    helper_funcs = (u8 *)class_vtable_get(0x1C18, 0, 0x44);
    if (helper_funcs == 0) {
        return;
    }
    for (tries = 0; pvars[0x7B] + pvars[0x7E] < wanted && pvars[0x7A] != 0 && tries < 12;) {
        positions = (BossFightSpots *)(pvars + 0x60);
        idle_count = 0;
        for (i = 0; i < 6; i++) {
            helper = positions->m[i];
            if (helper == 0) {
                continue;
            }
            if (*(s16 *)((u8 *)helper + 0xAA) == 0x1BC5) {
                continue;
            }
            if (((s32 (*)(void *))(*(void **)(helper_funcs + 0x34)))(helper) != 0) {
                continue;
            }
            idle_slots[idle_count++] = i;
        }
        if (idle_count <= 0) {
            return;
        }
        tries++;
        ((void (*)(void *, s32))(*(void **)(helper_funcs + 0x8)))(positions->m[idle_slots[rand_below(idle_count)]], 1);
        boss_fight_tally_fighters(moby);
    }
}
/* localdecomp:end func_L21_00338638 */
