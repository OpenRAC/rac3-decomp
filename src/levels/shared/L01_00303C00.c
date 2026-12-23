#include "common.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L01_00303C00 */
extern u8 *func_003C24B0(s32, s32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CED8(void *);
extern s32 func_L01_0046B9E8(void *, s32, s32, s32, f32, f32);
extern void func_003C7C38(u8 *);

/* Spawns a shot (class 0x3A6) at pos with velocity dir, aimed along it, fired by parent and
   carrying damage; it lives 200 frames. Returns the moby, or 0. */
u8 *func_L01_00303C00(u8 *parent, f32 *dir, vu0_q *pos, f32 damage) {
    u8 *moby;
    u8 *pvars;
    f32 pitch;

    moby = func_003C24B0(0x3A6, 0x80);
    if (moby != 0) {
        moby[0x30] = 0xFF;
        *(s16 *)(moby + 0x32) = 0xFF;
        moby[0x31] = 1;
        moby[0x20] = 0;
        pvars = *(u8 **)(moby + 0x68);
        *(unsigned long *)(moby + 0x38) = *(unsigned long *)(parent + 0x38);
        *(vu0_q *)(moby + 0x10) = *pos;
        *(vu0_q *)pvars = *(vu0_q *)dir;
        *(s32 *)(pvars + 0x38) = 0xC8;
        *(u8 **)(pvars + 0x3C) = parent;
        *(f32 *)(pvars + 0x40) = damage;
        *(f32 *)(moby + 0xF8) = func_0038D160(dir[0], dir[1]);
        pitch = func_0038D160(func_0038CED8(dir), dir[2]);
        *(f32 *)(moby + 0xF4) = -pitch;
        *(s32 *)(pvars + 0x48) = func_L01_0046B9E8(moby, -1, 0xF0208080, 0x60, 0.1f, 0.01f);
        func_003C7C38(moby);
        *(u16 *)(moby + 0x34) |= 1;
        moby[0x31] = 0;
    }
    return moby;
}
/* localdecomp:end func_L01_00303C00 */

/* localdecomp:start func_L01_00303D30 */
extern u8 *func_003C24B0(s32, s32);
/* Spawns a moby of class 0x3EF at the point p, or at (10, 10, 10) when p is outside 2 to 1021 on
   any axis, and stores record_index at +0xBC. Returns the moby, or 0. */
u8 *func_L01_00303D30(f32 *position, s32 record_index) {
    u8 *moby;
    moby = func_003C24B0(1007, 128);
    if (moby != 0) {
        moby[48] = 255;
        *(u16 *)(moby + 52) |= 65;
        if (position[0] < 2.0f || position[0] > 1021.0f || position[1] < 2.0f || position[1] > 1021.0f || position[2] < 2.0f || position[2] > 1021.0f) {
            *(s32 *)(moby + 28) = 0;
            *(f32 *)(moby + 16) = 10.0f;
            *(f32 *)(moby + 20) = 10.0f;
            *(f32 *)(moby + 24) = 10.0f;
        } else {
            *(u128_t *)(moby + 16) = *(u128_t *)position;
        }
        moby[188] = record_index;
    }
    return moby;
}
/* localdecomp:end func_L01_00303D30 */
