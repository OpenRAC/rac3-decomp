#include "common.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L09_003BEDA8 (src/levels/09_tyhrranosis/L09_003BE910.c) */
#include "vu0.h"
extern s32 func_003883C8(void *);
extern s32 func_003883C8(void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_set_phase(u8 *, u8);

/* localdecomp:start func_L09_003BD528 */
extern void moby_set_state(void *, s32, s32);
extern void moby_set_phase(u8 *, u8);
extern s32 func_003883C8(void *);
extern void boss_replan_to_hero(u8 *, s32, s32, s32, s32);
extern void boss_follow_route(u8 *, s32, s32, s32, s32);
extern void boss_check_hero_near(u8 *, s32, s32, s32);

s32 boss_chase_update(u8 *a0, s32 a1, s32 a2, s32 a3, s32 a4) {
    u8 *p = *(u8 **)(a0 + 0x68);
    if (p[0xD42] & 1) {
        p[0xD42] &= ~1;
        moby_set_state(a0, 0xC, -1);
        moby_set_phase(a0, 1);
    } else if (a4 != -1 && (*(s16 *)(p + 0xD34))++ >= (s32)((f32)a4 * 60.0f)) {
        boss_replan_to_hero(a0, a1, a2, a3, 0);
        moby_set_state(a0, 0xF, -1);
        moby_set_phase(a0, 1);
    } else if (func_003883C8(p + 0xD38) != 0) {
        boss_replan_to_hero(a0, a1, a2, a3, 0);
    } else if (p[0xD42] & 2) {
        boss_follow_route(a0, a1, a2, a3, 0);
    } else {
        boss_check_hero_near(a0, a1, a2, a3);
    }
    return 1;
}
/* localdecomp:end func_L09_003BD528 */
