#include "common.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L04_00363B60 (src/levels/shared/L04_00362CE0.c) */
#include "vu0.h"
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 func_00388800(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern f32 func_00388800(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern f32 func_00388800(void *, void *);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 func_00388800(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered();
extern void moby_set_state(void *, s32, s32);
extern void func_003BE4F0(void *, s32, s32, s32);

/* localdecomp:start func_L04_00362AE0 */
extern s32 moby_state_entered();
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 func_0037E250(f32, f32);
extern f32 func_00388800(void *, void *);
extern s32 map_path_start_by_index(void *, s32, s32, s32);
extern s32 *map_path_table_marcadia_us[];

/* Moby update: when its animation ends it picks a random animation speed and blend. On a flag it
 * picks the nearer end of its path and starts walking from there (or sets state 4 without a path);
 * returns 1 then, else 0. */
s32 tyhrranoid_three_eyed_patrol_pause(u8 *a0) {
    u8 *pv = *(u8 **)(a0 + 0x68);
    s32 *path;
    f32 d;
    if (moby_state_entered(a0) != 0) {
        *(f32 *)(a0 + 0x48) = func_0037E250(0.85000002f, 1.15f);
        if (a0[0x43] != 1) {
            func_003BE4F0(a0, 1, 0, (s32)func_0037E250(4.0f, 12.0f));
        }
    }
    if (a0[0x60] & 2) {
        if (*(s32 *)(pv + 0x300) != -1) {
            path = map_path_table_marcadia_us[*(s32 *)(pv + 0x300)];
            moby_set_state(a0, 2, -1);
            d = func_00388800(a0 + 0x10, path + 4);
            if (func_00388800(a0 + 0x10, path + path[0] * 4) < d) {
                map_path_start_by_index(a0, *(s32 *)(pv + 0x300), 0, path[0] - 1);
            } else {
                map_path_start_by_index(a0, *(s32 *)(pv + 0x300), path[0] - 1, 0);
            }
        } else {
            moby_set_state(a0, 4, -1);
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_00362AE0 */
