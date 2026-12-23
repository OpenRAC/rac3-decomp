#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00557600 (src/levels/shared/L39_00557600.c): 250 -> 300; 100 -> 120; 500 -> 600; 25 -> 30; 0.00392 -> 0.00272222; 0.00502655 -> 0.00349066; 0.251327 -> 0.20944; 0.0008 -> 0.000555556; 0.015 -> 0.0125 */
/* localdecomp:start func_L39_00556B80 */
#include "vu0.h"

extern u8 mp_moby_class_slot_by_id_us[];
extern s32 *mp_moby_class_headers_us[];
extern s32 mp_moby_class_update_functions_us[];
extern u8 *func_003BCFB0(s32, s32);
extern void func_003BD0D8(u8 *, s32);
extern f32 rand_range_mp_us(f32, f32);
extern f32 func_L39_005B25C8_00556B80(void);
extern s32 rand_int_mp_us(s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void morphed_critter_list_add(s32);
extern u8 *func_0037E0B8(void *);
extern void func_L39_005B2A90(void *, s32, s32);
extern void func_003BD360(void *);
extern void func_003C26C8(u8 *);

/* Spawns a walker moby (class 0x10AE, initialised as 0x10AD) at a0's position with a random scale
 * and wander settings, and a1 stored in its vars. Then updates a0's damage record or removes a0,
 * and returns the new moby. */
u8 *morphed_critter_spawn_mp(u8 *a0, s32 a1) {
    u8 *m;
    u8 *state;
    u8 *q;
    u8 old;
    m = func_003BCFB0(0x10AE, 0x200);
    if (m != 0) {
        state = *(u8 **)(m + 0x68);
        old = m[0x22];
        func_003BD0D8(m, 0x10AD);
        m[0x22] = mp_moby_class_slot_by_id_us[0x10AD];
        *(s32 **)(m + 0x24) = mp_moby_class_headers_us[m[0x22]];
        *(s32 *)(m + 0x64) = mp_moby_class_update_functions_us[old];
        *(u8 **)(m + 0x68) = state;
        m[0x30] = 0x7F;
        *(s16 *)(m + 0x32) = 0x7F;
        m[0x31] = 1;
        *(f32 *)(m + 0x48) = rand_range_mp_us(0.85f, 1.15f);
        *(f32 *)(m + 0x2C) = *(f32 *)(*(u8 **)(m + 0x24) + 0x24) * 0.9f;
        *(vu0_q *)(m + 0x10) = *(vu0_q *)(a0 + 0x10);
        qzero(m + 0xF0);
        *(f32 *)(m + 0xF8) = func_L39_005B25C8_00556B80();
        m[0x20] = 0;
        *(s16 *)(state + 0x166) = 0;
        *(s16 *)(state + 0x164) = rand_int_mp_us(120, 300);
        *(s32 *)(state + 0x180) = 600;
        *(s32 *)(state + 0x184) = 30;
        *(s32 *)(state + 0x18C) = a1;
        *(s32 *)(state + 0x16C) = 0;
        *(s32 *)(state + 0x188) = 0;
        m[0x20] = 4;
        *(u8 **)(state + 0x1C) = state + 0x30;
        *(f32 *)(state + 0x64) = 0.5f;
        *(f32 *)(state + 0x34) = 0.25f;
        *(f32 *)(state + 0x30) = 0.45f;
        *(f32 *)(state + 0x60) = 2.0943951f;
        *(f32 *)(state + 0x5C) = 0.00272222236f;
        *(f32 *)(state + 0x38) = 0.75f;
        *(f32 *)(state + 0x3C) = 1.0f;
        *(f32 *)(state + 0x40) = 1.5707964f;
        walker_set_params(m, 0.000555555569f, 0.0125000011f, 0.00349065871f, 0.209439531f);
        morphed_critter_list_add((s32)m);
        *(s32 *)(m + 0x98) = *(s32 *)(*(u8 **)(m + 0x24) + 0x10);
        *(f32 *)(state + 0x178) = 4.0f;
        *(s32 *)(state + 0x170) = -1;
        q = func_0037E0B8(a0);
        q[0x17] = 0x8F;
        if (*(u16 *)(m + 0x34) & 0x1000) {
            func_L39_005B2A90(a0, 0, 3);
        }
        if (q != 0 && q[0xE] == 1) {
            q[0xE] = 2;
        } else {
            func_003BD360(a0);
        }
        func_003C26C8(m);
    }
    return m;
}
/* localdecomp:end func_L39_00556B80 */
