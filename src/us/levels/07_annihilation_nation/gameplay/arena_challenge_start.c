#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L07_00330748 (src/levels/07_annihilation_nation/L07_0032F598.c) */
/* localdecomp:start func_L07_00330018 */
extern u8 hero_us[];
extern s32 hero_max_health_us[];
extern void arena_reset(void *);
extern u8 arena_round_has_boss(s32, s32);
extern s32 func_0037E1D8(s32);
extern void moby_set_triggered(void *, s32);
extern void moby_set_state(void *, s32, s32);

/* Initialises the moby's state fields from argument a1 and a global byte, clears its counters, sets
 * a random timer of 0x960 or more, and calls moby_set_state with state 2. */
void arena_challenge_start_us(u8 *a0, s32 a1) {
    u8 *d;
    u8 *p;

    d = *(u8 **)(a0 + 0x68);
    d[0x9F] = 0;
    d[0x9E] = a1;
    arena_reset(a0);
    d[0xA8] = 4;
    d[0xAA] = arena_round_has_boss(d[0x9E], d[0x9F]);
    p = hero_us;
    *(s32 *)(p + 0x2850) = hero_max_health_us[0];
    d[0xDE] = p[0x2850];
    d[0xDF] = p[0x2850];
    *(s32 *)(d + 0xC0) = 0;
    *(s32 *)(d + 0xC4) = 0;
    *(s32 *)(d + 0xC8) = 0;
    *(s32 *)(d + 0xCC) = 0;
    *(s16 *)(d + 0xD4) = 0;
    *(s16 *)(d + 0xD2) = 0;
    *(s16 *)(d + 0xD0) = 0;
    *(s16 *)(d + 0xD6) = 0;
    *(s16 *)(d + 0xD8) = func_0037E1D8(0x4B0) + 0x960;
    if (*(s32 *)(d + 0xE0) & 1) {
        *(s32 *)(d + 0xE0) = 3;
    } else {
        *(s32 *)(d + 0xE0) = 0;
    }
    moby_set_triggered(a0, 0);
    moby_set_state(a0, 2, -1);
}
/* localdecomp:end func_L07_00330018 */
