#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L03_00396E00 (src/levels/03_starship_phoenix/L03_003967C8.c) */
/* localdecomp:start func_L03_00395788 */
typedef int s128 __attribute__((mode(TI)));

extern u8 story_flag_08_us[];
extern u8 *moby_array_us;
extern u8 *map_path_table_phoenix_us[];
__asm__(".extern D_L03_001DFA1C, 16");

extern void func_003BD360(void *);
extern f32 func_003BE7F0(void *, s32, s32, f32);
extern void patroller_set_anim(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);

/* Per-step update of a path-following moby: removes it and its partner when the level flag at
 * `story_flag_08_us` does not match its mode, else picks up its path from a table, sets its tuning floats
 * and state 2, or falls back to state 1. */
void patroller_init(u8 *self) {
    u8 *s = *(u8 **)(self + 0x68);
    u8 *e;
    s32 id;

    if (story_flag_08_us[0] == 0) {
        if (s[0x17C] == 1) {
            func_003BD360(self);
            func_003BD360(moby_array_us + (*(s32 *)(s + 0x140) << 8));
            return;
        }
    } else {
        if (s[0x17C] == 2) {
            func_003BD360(self);
            func_003BD360(moby_array_us + (*(s32 *)(s + 0x140) << 8));
            return;
        }
    }
    id = *(s32 *)(s + 0x14C);
    if (id != -1) {
        e = map_path_table_phoenix_us[id];
        if (*(s32 *)e >= 2) {
            *(s32 *)(s + 0x170) = 0;
            *(s16 *)(s + 0x15E) = 1;
            *(s16 *)(s + 0x15C) = 1;
            *(s128 *)(self + 0x10) = *(s128 *)(e + 0x10);
            *(f32 *)(self + 0x18) = func_003BE7F0(self + 0x10, 0, 0, 0.5f);
            *(s128 *)(s + 0x120) = *(s128 *)(e + 0x10 + (*(s16 *)(s + 0x15C) << 4));
            *(f32 *)(s + 0x30) = 0.6f;
            *(f32 *)(s + 0x38) = 1.0f;
            *(f32 *)(s + 0x34) = 0.4f;
            *(f32 *)(s + 0x3C) = 1.0f;
            *(f32 *)(s + 0x50) = 0.0034906587f;
            *(f32 *)(s + 0x40) = 1.4835298f;
            *(f32 *)(s + 0x60) = 0.34906584f;
            *(f32 *)(s + 0x5C) = 0.0027222224f;
            *(f32 *)(s + 0x64) = 0.01f;
            *(f32 *)(s + 0x58) = 0.041666668f;
            *(f32 *)(s + 0x4C) = 0.20943953f;
            *(f32 *)(s + 0x54) = 0.0034906587f;
            patroller_set_anim(self, 2, 0, 0);
            moby_set_state(self, 2, -1);
        } else {
            moby_set_state(self, 1, -1);
        }
    } else {
        moby_set_state(self, 1, -1);
    }
}
/* localdecomp:end func_L03_00395788 */
