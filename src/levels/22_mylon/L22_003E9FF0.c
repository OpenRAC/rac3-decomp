#include "common.h"

/* localdecomp:start func_L22_003E9FF0 */
typedef int u128_t __attribute__((mode(TI)));

extern u8 *func_003C24B0(s32, s32);
extern void func_003C7C38(u8 *);

/* Spawns a moby of class oclass copying the parent's relative scale, position, rotation and the
   eight bytes at +0x38, and returns it (0 if no slot is free). */
u8 *func_L22_003E9FF0(u8 *parent, s32 moby_class)
{
    u8 *moby = func_003C24B0(moby_class, 128);

    if (moby != 0) {
        *(u16 *)(moby + 50) = 255;
        moby[49] = 1;
        *(f32 *)(moby + 44) *= *(f32 *)(parent + 44) / *(f32 *)(*(u8 **)(parent + 36) + 36);
        *(u128_t *)(moby + 16) = *(u128_t *)(parent + 16);
        *(u128_t *)(moby + 240) = *(u128_t *)(parent + 240);
        *(long *)(moby + 56) = *(long *)(parent + 56);
        *(u16 *)(moby + 52) = 0;
        func_003C7C38(moby);
        return moby;
    }
    return 0;
}
/* localdecomp:end func_L22_003E9FF0 */

/* localdecomp:start func_L22_003EA088 */
#include "vu0.h"
extern void func_003A52A0(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern u8 *func_L22_003E9FF0(u8 *, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L02_00429840(void *, void *, f32, s32, s32, void *, f32, f32, f32, s32, void *, s32);
extern void func_L02_003E2E38(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern s32 func_L01_003303B8(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void func_003C2880(void *);
extern u8 D_L22_001D66B0[8];
__asm__(".extern D_L22_001D66B0, 16");

/* Breaks an object apart: plays its sound, throws debris, glints, particles and an explosion,
   drops its bolts, optionally spawns a replacement moby and removes it. */
void func_L22_003EA088(u8 *moby, s32 debris_kind, s16 row, s32 replacement_class, s32 glint_color, f32 offset_scale, f32 height_offset, f32 explosion_scale) {
    vu0_v4 center;
    vu0_v4 offset;
    vu0_v4 *burst_pos;
    func_003A52A0(0, 0, moby);
    func_L01_00451FE0(moby, debris_kind, D_L22_001D66B0, 3.0f, 6.0f, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0, 0, 35, 1.0f, 1.0f, 0, 3);
    if (replacement_class != 0) {
        func_L22_003E9FF0(moby, replacement_class);
    }
    *(u128_t *)&center = *(u128_t *)(moby + 16);
    *(u128_t *)&offset = *(u128_t *)(moby + 192 + row * 16);
    burst_pos = &center;
    func_0038CF68(&offset, &offset, *(f32 *)(moby + 44) / *(f32 *)(*(u8 **)(moby + 36) + 36) * offset_scale);
    center.z += *(f32 *)(moby + 44) / *(f32 *)(*(u8 **)(moby + 36) + 36) * height_offset;
    vec_add_ab(burst_pos, burst_pos, &offset);
    func_L02_00429840(moby, burst_pos, 0.5f, 20, 0, D_L22_001D66B0, 20.0f, 0.3f, 0.6f, glint_color, 0, 75);
    func_L02_003E2E38(moby, burst_pos, 1.0f, D_L22_001D66B0, 15, 0, 1, 0.050000004f, 2.5f, 5.0f, 1.0f);
    func_L01_003303B8(burst_pos, *(f32 *)(moby + 44) / *(f32 *)(*(u8 **)(moby + 36) + 36) * explosion_scale, 1, 15, 0, 0, 3, 5, 0, 0.0f, 0.0f, 0.0f,
        1, 1, 1, 0, 0, 1, 0x1000000, 0, 0x20408F, 0x5080, 0x3060, 0x202060, 0, 0, 0x7F2080FF, 0x280000FF, 0x5070, 0);
    func_L01_00451E78(moby, 1, 0.0f);
    func_003C2880(moby);
}
/* localdecomp:end func_L22_003EA088 */

/* localdecomp:start func_L22_003EA388 */
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_L22_003EA088(u8 *, s32, s16, s32, s32, f32, f32, f32);

/* If damage is queued on the moby, breaks it apart with a fixed set of effects, leaving a class
   0x1EC0 moby. */
void func_L22_003EA388(void *moby) {
    if (func_L01_00447490(moby, -1, 0) != 0) {
        func_L22_003EA088(moby, 0x7FF, 0, 0x1EC0, 0x80000020, 1.0f, 0.0f, 1.8f);
    }
}
/* localdecomp:end func_L22_003EA388 */

/* localdecomp:start func_L22_003EA3F0 */
#include "vu0.h"
extern void func_L01_004450F0(void *, s32, s32);
extern void func_0038D308(void *, void *);
extern void func_0038D000(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_003C4C18(void *, f32);
extern f32 func_003824E0(f32, f32);
extern u8 *func_L01_0046FB40(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern u8 D_L22_001DF390[8];
__asm__(".extern D_L22_001DF390, 8");

/* Update of a flame jet: in state 0 emits one flame particle per frame for 292 frames, then
   moves to state 1. */
void func_L22_003EA3F0(u8 *moby) {
    vu0_v4 spawn_pos;
    vu0_v4 velocity;
    vu0_v4 nozzle_offset;
    u8 *matrix;
    f32 f20, f21, f22, f23;
    if (moby[0x20] == 0) {
        s32 frames = *(u16 *)(moby + 0x96) + 1;
        *(u16 *)(moby + 0x96) = frames;
        if ((u16)frames >= 0x125) {
            func_L01_004450F0(moby, 1, -1);
            return;
        }
        matrix = moby + 0xC0;
        func_0038D308(matrix, moby + 0xF0);
        f20 = -0.051f;
        func_0038D000(&nozzle_offset, D_L22_001DF390, matrix);
        vec_add_ba(&spawn_pos, moby + 0x10, &nozzle_offset);
        func_0038CF68(&velocity, matrix, f20);
        velocity.z += f20;
        func_003C4C18(&spawn_pos, 0.01f);
        func_003C4C18(&velocity, 0.02f);
        func_0038D000(&velocity, &velocity, matrix);
        f22 = 210000.0f;
        f21 = func_003824E0(0.25f, 0.35f) * f22;
        f23 = func_003824E0(0.7f, 0.9f) * f22;
        func_L01_0046FB40(&spawn_pos, &velocity, 17, 0x808080, 30, 96, 32, f21, f23, func_003824E0(-0.007f, -0.01f), 0);
    }
}
/* localdecomp:end func_L22_003EA3F0 */
