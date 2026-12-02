/* NTSC-U near miss for impact particles, based on func_L01_003DC400 in
 * src/levels/shared/L01_003D9510.c.
 *
 * Check using the PAL function name for its source file context and flags.
 * python3 tools/check.py --version us nonmatching/levels/func_U_L01_003DA830.c func_L01_003DC400
 *
 * 4 instructions differ at offsets 0x1C0, 0x1C4, 0x224 and 0x228. Both spawns
 * load the random lifetime and size arguments in the reverse order.
 * The PAL comparison can also print words past the shorter NTSC-U function.
 */
/* localdecomp:start func_L01_003DC400 */
#include "vu0.h"
extern f32 D_L01_001DF518;
extern s32 D_001A71A0[];
__asm__(".extern D_L01_001DF518, 4");
void func_L01_003DC400(u8 *obj, u8 *hit, void *point) {
    extern void func_0038CE20(void *, void *, f32);
    extern f32 func_0038CEA8(void *);
    extern s32 func_00382498(s32, s32);
    extern f32 func_003824E0(f32, f32);
    extern void func_L01_004669B0(void *, s32, void *, s32, s32, f32, f32, f32, f32);
    extern void func_L01_004668A0(void *, void *, s32, s32, s32, f32);
    vu0_v4 old, velocity, pos, delta;
    s32 shade, color, choice, rgb, blue, low, high;
    f32 length;
    f32 size;
    *(u128_t *)&old = *(u128_t *)point;
    *(u128_t *)&pos = *(u128_t *)(obj + 0x10);
    func_0038CE20(&pos, obj + 0xC0, -1.2f);
    vec_add_ab(&pos, &pos, obj + 0x10);
    length = func_0038CEA8(hit);
    func_0038CE20(&velocity, obj + 0xC0, length * D_L01_001DF518);
    shade = func_00382498(32, 64);
    { s32 red = shade + 8;
    s32 green = shade << 8;
    green |= 0x7F000000;
    red <<= 16;
    red |= green;
    color = red | shade; }
    choice = func_00382498(0, 2) - 1;
    func_L01_004669B0(&pos, choice, &velocity, color, 0, 0.25f, 0.8f, 1.01f, func_003824E0(1.5f, 2.0f) * 210000.0f);
    vec_sub_ba(&delta, obj + 0x10, &old);
    func_0038CE20(&delta, &delta, 0.5f);
    vec_add_ab(&pos, &pos, &delta);
    shade = func_00382498(64, 128);
    low = (shade << 8) | 0x40000000;
    rgb = (shade << 16) | low;
    color = rgb | shade;
    size = func_003824E0(2.0f, 2.5f) * 210000.0f;
    func_L01_004668A0(&pos, &velocity, color, 0x101010, func_00382498(25, 30), size);
    if (*(s32 *)(hit + 0x18) != 0 && *(s32 *)(hit + 0x18) == D_001A71A0[0]) {
        color = rgb | (shade << 1);
        size = func_003824E0(2.5f, 3.0f) * 210000.0f;
        func_L01_004668A0(&pos, &velocity, color, 0x101010, func_00382498(25, 30), size);
    }
}
/* localdecomp:end func_L01_003DC400 */
