#include "common.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L09_003BEF00 (src/levels/09_tyhrranosis/L09_003B8580.c) */
extern void moby_set_state(void *, s32, s32);
extern void moby_set_phase(void *, s32);
extern s32 func_003883C8(void *);
extern f32 func_00388800(void *, void *);
extern s32 boss_replan_to_hero(void *, s32, s32, s32, s32);
extern s32 boss_follow_route(void *, s32, s32, s32, s32);

/* localdecomp:start func_L09_003BD680 */
extern u8 hero_position_us[];

/* Per-frame check for an enemy: goes to state 0xD and returns 0 when a hit flag is set, otherwise
 * runs `boss_replan_to_hero` when its timer expires, and returns 1 when the hero is farther than 25 or
 * after 600 frames. */
s32 boss_retreat_update(u8 *a0, s32 a1, s32 a2, s32 a3) {
    u8 *p = *(u8 **)(a0 + 0x68);
    s16 *h = (s16 *)(p + 0xD34);

    if (*(unsigned long *)(p + 0xD40) & 0x50000) {
        p[0xD42] &= 0xFE;
        moby_set_state(a0, 0xD, -1);
        moby_set_phase(a0, 1);
        return 0;
    }
    if (func_003883C8(p + 0xD38)) {
        boss_replan_to_hero(a0, a1, a2, a3, 1);
        return 0;
    }
    if (func_00388800(a0 + 0x10, hero_position_us) > 25.0f) {
        *h = 0;
        return 1;
    }
    if ((*h)++ >= 600) {
        *h = 0;
        return 1;
    }
    if (p[0xD42] & 2) {
        boss_follow_route(a0, a1, a2, a3, 1);
    }
    return 0;
}
/* localdecomp:end func_L09_003BD680 */
