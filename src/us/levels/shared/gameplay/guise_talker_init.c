#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L22_003B6698 (src/levels/shared/L22_003B6698.c) */
/* localdecomp:start func_L22_003B4E48 */
/* from the NTSC-U draft (`guise_talker_init`) with PAL names and constants; the 0x40 store is a struct field so it does not depend on the `level_current_us` load (sched order) */
typedef int Q_003B6698 __attribute__((mode(TI)));
extern s32 func_0037E1D8(s32);
extern f32 rand_range_signed(f32, f32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern u8 *func_003BCFB0(s32, s32);
extern void moby_follow_parent(void *, void *);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
typedef struct { u8 pad[0x464]; u8 spent[1]; } GuiseTalkerSpentRecord;
extern GuiseTalkerSpentRecord D_L22_00236640_003B4E48;
typedef struct { u8 pad[0x40]; f32 f40; } GuiseTalkerPvarsScale;
extern u8 moby_kill_counts_us[];
extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");

s32 guise_talker_init(u8 *m) {
    u8 *p;
    s32 id, b, c;

    m[0x30] = 64;
    *(f32 *)(m + 0x2C) = *(f32 *)(*(u8 **)(m + 0x24) + 0x24) * 1.25f;
    p = *(u8 **)(m + 0x68);
    if (func_0037E1D8(2)) {
        *(u16 *)(m + 0x34) |= 0x8000;
    }
    *(Q_003B6698 *)(p + 0x4E0) = *(Q_003B6698 *)(m + 0x10);
    *(Q_003B6698 *)(p + 0x4F0) = *(Q_003B6698 *)(m + 0x10);
    *(f32 *)(p + 0x448) = rand_range_signed(0.0f, 20.0f) * 0.017453292f;
    p[0x170] = 17;
    *(s32 *)(p + 0x390) = 120;
    *(s32 *)(p + 0x394) = 200;
    *(f32 *)(p + 0x35C) = 2.7925267f;
    *(f32 *)(p + 0x358) = -2.7925267f;
    *(f32 *)(p + 0x354) = 1.5707964f;
    p[0x1A8] = 4;
    *(f32 *)(p + 0x190) = 0.5f;
    *(f32 *)(p + 0x194) = 0.5f;
    *(f32 *)(p + 0x19C) = 0.15f;
    p[0x1D7] = 1;
    if (func_0037E1D8(2)) {
        p[0x176] = 9;
        p[0x1D3] = 17;
        p[0x1D2] = 11;
    } else {
        p[0x1D3] = 19;
        p[0x176] = 10;
        p[0x1D2] = 10;
    }
    *(f32 *)(p + 0x17C) = 0.25f;
    *(f32 *)(p + 0x180) = 0.016666668f;
    *(f32 *)(p + 0x184) = 0.0069444445f;
    *(f32 *)(p + 0x188) = 0.0097222226f;
    *(f32 *)(p + 0x18C) = 0.00055555557f;
    p[0x1DA] = 4;
    p[0x1DB] = 255;
    p[0x1A9] = 1;
    p[0x1D8] = 0;
    p[0x1D9] = 0;
    *(f32 *)(p + 0x1A0) = *(f32 *)(m + 0x18) - 10.0f;
    *(f32 *)(p + 0x7C) = 1.0f;
    *(f32 *)(p + 0x70) = 0.5f;
    *(f32 *)(p + 0x74) = 0.25f;
    *(f32 *)(p + 0x78) = 0.65f;
    *(f32 *)(p + 0x80) = 1.553343f;
    *(f32 *)(p + 0xA0) = 0.17453292f;
    *(f32 *)(p + 0x9C) = 0.0013888889f;
    *(f32 *)(p + 0xA4) = 0.3f;
    walker_set_params(m, 0.0022222223f, 0.041666668f, 0.0034906587f, 0.104719765f);
    p[0x58] = 20;
    p[0x5A] = 14;
    if (*(s16 *)(p + 0x34) == 0) {
        *(f32 *)(p + 0x30) = 1.0f;
        *(u16 *)(p + 0x34) = 1;
    }
    id = *(u16 *)(m + 0xB2);
    if (D_L22_00236640_003B4E48.spent[(s16)id] || (b = moby_kill_counts_us[((s16)id >> 1) + (level_current_us << 10)], b = (id & 1) ? (b >> 4) & 7 : b & 7)) {
        p[0x3E] = 1;
    } else {
        p[0x3E] = 3;
    }
    p[0x39] = 1;
    ((GuiseTalkerPvarsScale *)p)->f40 = 0.5f;
    if (level_current_us == 22) {
        p[0x64] = 0;
        p[0x3F] = 0;
    }
    *(s32 *)(p + 0x450) = 0;
    *(s32 *)(p + 0x4AC) = -1;
    *(s32 *)(p + 0x454) = 0;
    *(s32 *)(p + 0x458) = 0;
    *(s32 *)(p + 0x45C) = 0;
    *(s32 *)(p + 0x490) = 0;
    *(s32 *)(p + 0x494) = 0;
    *(s32 *)(p + 0x498) = 0;
    *(s32 *)(p + 0x49C) = 0;
    *(s32 *)(p + 0x4A0) = 0;
    *(s32 *)(p + 0x4A4) = 0;
    *(s32 *)(p + 0x460) = 0;
    *(s32 *)(p + 0x480) = 0;
    *(s32 *)(p + 0x484) = 0;
    *(s32 *)(p + 0x48C) = 0;
    *(s32 *)(p + 0x47C) = 0;
    id = *(u16 *)(m + 0xB2);
    if (D_L22_00236640_003B4E48.spent[(s16)id] || (c = moby_kill_counts_us[((s16)id >> 1) + (level_current_us << 10)], (id & 1) ? (c >> 4) & 7 : c & 7)) {
        (*(s32 *)(p + 0x4A0))++;
    }
    if (*(s32 *)(p + 0x488)) {
        *(u8 **)(p + 0x48C) = func_003BCFB0(0x1A3C, 128);
        if (*(u8 **)(p + 0x48C)) {
            moby_follow_parent(*(u8 **)(p + 0x48C), m);
            (*(u8 **)(p + 0x48C))[0x30] = 0;
            *(u16 *)(*(u8 **)(p + 0x48C) + 0x32) = *(u16 *)(m + 0x32);
            *(s32 *)(*(u8 **)(p + 0x48C) + 0x98) = 0;
            *(u16 *)(*(u8 **)(p + 0x48C) + 0x34) |= 2;
        }
    }
    func_0037E1D8(10);
    if (*(s32 *)(p + 0x470) != -1) {
        func_003BE4F0(m, 0, func_0037E1D8((*(u8 **)(*(u8 **)(m + 0x24) + 0x48))[0x10]), 0);
        moby_set_state(m, 1, 0);
    } else {
        func_003BE4F0(m, 0, func_0037E1D8((*(u8 **)(*(u8 **)(m + 0x24) + 0x48))[0x10]), 0);
        moby_set_state(m, 4, 1);
    }
    return 0;
}
/* localdecomp:end func_L22_003B4E48 */
