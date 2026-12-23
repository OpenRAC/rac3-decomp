#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L10_003B8A80 (src/levels/10_zeldrin_starport/L10_003B5B48.c). */
#include "common.h"
extern s32 *level_splines_us[];
extern void moby_set_state(void *, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void armed_walker_anim_blend(void *, s32, s32, s32);
#include "vu0.h"
extern s32 armed_walker_init(u8 *);

/* localdecomp:start func_L10_003B69C8 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B8A80;
extern s32 *level_splines_us[];
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void func_003BDA38(void *, s32, void *);
extern void func_00388BD0(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern void armed_walker_anim_blend(void *, s32, s32, s32);
extern void func_003BE4F0(u8 *, s32, s32, s32);

s32 armed_walker_init(u8 *m) {
    extern u8 *func_003BCFB0(s32, s32);
    extern void moby_follow_parent(void *, void *);
    extern void moby_sounds_stop(void *, s32);
    u8 *p = *(u8 **)(m + 0x68);
    s32 one = 1;

    p[0x171] = 0x11;
    *(f32 *)(p + 0x180) = 0.100000009f;
    *(f32 *)(p + 0x190) = 0.5f;
    *(f32 *)(p + 0x194) = 0.5f;
    p[0x1CC] = 6;
    p[0x1CD] = 0xC;
    *(f32 *)(p + 0x74) = 0.5f;
    p[0x170] = 0x1C;
    p[0x1A8] = 3;
    *(s32 *)(p + 0x334) = one;
    *(s32 *)(p + 0x338) = 0;
    p[0x1D7] = 0;
    p[0x1D8] = 0;
    p[0x1D9] = 0;
    p[0x1DA] = 0;
    *(s16 *)(p + 0x198) = 0;
    p[0x172] = 0x11;
    *(f32 *)(p + 0x17C) = 0.533333361f;
    *(f32 *)(p + 0x184) = 0.00611111149f;
    *(f32 *)(p + 0x188) = 0.0102777779f;
    *(f32 *)(p + 0x18C) = 0.0111111114f;
    *(f32 *)(p + 0x19C) = 0.4f;
    p[0x1CE] = 6;
    p[0x1CF] = 0xC;
    p[0x1DB] = 0xFF;
    *(f32 *)(p + 0x70) = 0.7f;
    *(f32 *)(p + 0x78) = 0.5f;
    *(f32 *)(p + 0x7C) = 1.0f;
    *(f32 *)(p + 0x80) = 0.7853982f;
    *(f32 *)(p + 0xA0) = 0.34906584f;
    *(f32 *)(p + 0x9C) = 0.00272222236f;
    walker_set_params(m, 0.00444444455f, 0.100000009f, 0.00698131742f, 0.209439531f);
    p[0x58] = 0x14;
    p[0x5A] = 0xE;
    if (*(s16 *)(p + 0x34) == 0) {
        *(s16 *)(p + 0x34) = 0xA;
        *(f32 *)(p + 0x30) = 10.0f;
    }
    p[0x39] = one;
    p[0x3E] = one;
    *(f32 *)(p + 0x40) = 2.0f;
    *(u8 **)(p + 0x2DC) = func_003BCFB0(0x1611, 0x80);
    moby_follow_parent(*(u8 **)(p + 0x2DC), m);
    m[0x30] = (*(u8 **)(p + 0x2DC))[0x30];
    *(u16 *)(m + 0x32) = *(u16 *)(*(u8 **)(p + 0x2DC) + 0x32);
    *(u16 *)(*(u8 **)(p + 0x2DC) + 0x34) |= 0x100;
    func_003BDA38(m, 0, *(u8 **)(p + 0x2DC) + 0x10);
    *(f32 *)(*(u8 **)(p + 0x2DC) + 0xF0) = *(f32 *)(m + 0xF0);
    *(f32 *)(*(u8 **)(p + 0x2DC) + 0xF4) = *(f32 *)(m + 0xF4);
    *(f32 *)(*(u8 **)(p + 0x2DC) + 0xF8) = *(f32 *)(m + 0xF8);
    func_00388BD0(*(u8 **)(p + 0x2DC) + 0xC0, *(u8 **)(p + 0x2DC) + 0xF0);
    *(f32 *)(m + 0x2C) = *(f32 *)(*(u8 **)(m + 0x24) + 0x24) * 1.5f;
    *(f32 *)(*(u8 **)(p + 0x2DC) + 0x2C) = *(f32 *)(*(u8 **)(*(u8 **)(p + 0x2DC) + 0x24) + 0x24) * 1.5f;
    if (*(s32 *)(p + 0x2EC) != 0) {
        *(V4_3B8A80 *)(p + 0x300) = *(V4_3B8A80 *)(m + 0x10);
        *(f32 *)(p + 0x2FC) = *(f32 *)(m + 0xF8);
        moby_set_state(m, 0x1D, 4);
        *(s32 *)(m + 0x98) = 0;
        *(u16 *)(m + 0x34) = (*(u16 *)(m + 0x34) | 0x41) & 0xEFFF;
        moby_sounds_stop(m, 1);
        *(u16 *)(*(u8 **)(p + 0x2DC) + 0x34) |= 0x41;
        *(u16 *)(*(u8 **)(p + 0x2DC) + 0x34) &= 0xEFFF;
        *(s32 *)(*(u8 **)(p + 0x2DC) + 0x98) = 0;
        moby_sounds_stop(*(u8 **)(p + 0x2DC), 1);
    } else if (*(s32 *)(p + 0x328) != 0) {
        if (*(s32 *)(p + 0x310) != -1) {
            armed_walker_anim_blend(m, 0xD, 0, 0);
            *(V4_3B8A80 *)(m + 0x10) = *(V4_3B8A80 *)((u8 *)level_splines_us[*(s32 *)(p + 0x310)] + 0x10);
            moby_set_state(m, 1, 0);
            *(s32 *)(p + 0x338) = one;
        } else {
            armed_walker_anim_blend(m, 0xD, 0, 0);
            moby_set_state(m, 1, 0);
            *(s32 *)(p + 0x338) = one;
        }
    } else {
        moby_set_state(m, 1, 0);
        if (m[0x43] != 0) {
            func_003BE4F0(m, 0, 0, 0);
        }
        func_003BE4F0(*(u8 **)(p + 0x2DC), 0, 0, 0);
    }
    if (*(s32 *)(p + 0x33C) != 0) {
        *(s32 *)(m + 0x98) = 0;
        *(u16 *)(m + 0x34) = (*(u16 *)(m + 0x34) | 0x41) & 0xEFFF;
        moby_sounds_stop(m, 1);
        *(u16 *)(*(u8 **)(p + 0x2DC) + 0x34) |= 0x41;
        *(u16 *)(*(u8 **)(p + 0x2DC) + 0x34) &= 0xEFFF;
        *(s32 *)(*(u8 **)(p + 0x2DC) + 0x98) = 0;
        moby_sounds_stop(*(u8 **)(p + 0x2DC), 1);
        moby_set_state(m, 0x1D, 4);
    }
    return 0;
}
/* localdecomp:end func_L10_003B69C8 */
