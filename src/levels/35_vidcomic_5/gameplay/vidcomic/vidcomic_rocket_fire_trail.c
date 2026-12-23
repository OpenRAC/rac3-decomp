#include "common.h"

/* declared by functions of L35_003A29A8.c, which this file was cut from */
extern s32 func_00382498(s32, s32);
extern u8 D_L35_001D66B0[8];
extern f32 func_003824E0(f32, f32);

/* localdecomp:start func_L35_003A4EA8 */
#include "vu0.h"

typedef struct V_003A4EA8 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_003A4EA8;

extern u8 *D_L35_0021F454[];
extern void func_00382580(void *, f32, f32);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern u8 *func_L01_00475C60(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);

/* Emits the rocket's fire trail: one orange or pale yellow puff behind it each call and, one
   time in eight, a second larger one. */
void func_L35_003A4EA8(s32 moby_addr) {
    u8 *moby = (u8 *)moby_addr;
    V_003A4EA8 pos;
    V_003A4EA8 vel;
    s32 color;
    s32 texture_index;
    f32 size;
    u8 *particle;

    color = 0xFFE361;
    func_00382580(&pos, 0.0f, 0.25f);
    vec_add_ba(&pos, &pos, moby + 0x10);
    func_00382580(&vel, 0.0f, 0.010000001f);
    if (func_00382468(3)) {
        color = 0xFFF2B3;
    }
    size = func_003824E0(0.5f, 0.7f);
    particle = func_L01_00475C60(&pos, &vel, 100, func_00382498(-2, 2), color | 0x7F000000, color & 0xFFFFFF, size * 210000.0f,
                          42000.0f, func_003824E0(0.25f, 3.0f), 0);
    texture_index = func_00382498(1, 3);
    if (particle != 0) {
        particle[2] = D_L35_0021F454[0][texture_index];
        particle[3] = func_00382468(2) ? 0x44 : 0x48;
    }
    if (func_00382468(8) == 0) {
        color = 0xFFE361;
        if (func_00382468(3)) {
            color = 0xFFF2B3;
        }
        size = size + size;
        particle = func_L01_00475C60(&pos, &vel, 0x96, func_00382498(0, 1), color | 0x20000000, color & 0xFFFFFF, size * 210000.0f,
                              (size - 0.1f) * 210000.0f, 0.0f, 0);
        if (particle != 0) {
            particle[2] = D_L35_0021F454[0][texture_index];
            particle[3] = func_00382468(2) ? 0x44 : 0x48;
        }
    }
}
/* localdecomp:end func_L35_003A4EA8 */

/* localdecomp:start func_L35_003A5100 */
#include "vu0.h"
extern void func_00382580(void *, f32, f32);
extern s32 func_00382468(s32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L01_00475C60(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern u8 *D_L35_0021F3C4[];

/* Emits one spark particle of the rocket's trail, yellow or cyan at random. */
void func_L35_003A5100(s32 moby_addr) {
    u8 *moby = (u8 *)moby_addr;
    vu0_v4 pos;
    vu0_v4 vel;
    s32 color;
    f32 size_scale;
    u8 *particle;

    func_00382580(&pos, 0.0f, 0.25f);
    vec_add_ba(&pos, &pos, moby + 0x10);
    func_00382580(&vel, 0.0f, 0.010000001f);
    color = func_00382468(3) ? 0xFFED74 : 0x59F9FF;
    size_scale = func_003824E0(0.8f, 1.2f);
    particle = func_L01_00475C60(&pos, &vel, 0x46, func_00382498(-2, 2), color | 0x50000000, color,
                          size_scale * 210000.0f, 105000.0f, -1.0f, 0);
    if (particle != 0) {
        particle[2] = D_L35_0021F3C4[0][2];
        particle[3] = func_00382468(2) ? 0x44 : 0x48;
    }
}
/* localdecomp:end func_L35_003A5100 */

/* localdecomp:start func_L35_003A5238 */
extern void func_00382580(void *, f32, f32);
extern s32 func_00382468(s32);
extern u8 *func_L01_00475C60(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern u8 *D_L35_0021F32C[];

/* Emits the rocket's glow: a small drifting particle and a large still one at the rocket's
   position. */
void func_L35_003A5238(u8 *moby) {
    f32 pos[4] __attribute__((aligned(16)));
    f32 vel[4] __attribute__((aligned(16)));
    u8 *particle;
    s32 color;

    func_00382580(pos, 0.0f, 0.25f);
    color = 0x00FFE69B;
    vec_add_ab(pos, pos, moby + 0x10);
    func_00382580(vel, 0.0f, 0.0050000004f);
    if (func_00382468(3) != 0) {
        color = 0x00FFCD36;
    }
    particle = func_L01_00475C60(pos, vel, 0x19, func_00382498(-2, 2), color | 0x7F000000, color, 210000.0f, 105000.0f, 0.0f, 0);
    if (particle != 0) {
        particle[2] = D_L35_0021F3C4[0][1];
        particle[3] = (func_00382468(2) != 0) ? 0x44 : 0x48;
    }
    particle = func_L01_00475C60(moby + 0x10, D_L35_001D66B0, 2, 1, 0x7FFFCD36, 0x7FFFCD36, 630000.0f, 630000.0f, 0.0f, 0);
    if (particle != 0) {
        particle[2] = D_L35_0021F32C[0][0];
        particle[3] = (func_00382468(2) != 0) ? 0x44 : 0x48;
    }
}
/* localdecomp:end func_L35_003A5238 */
