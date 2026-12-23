#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L30_00342D98 */
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_00456160(void *, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038CED8(f32 *);
extern void func_0038CE20(void *, f32 *, f32);
extern void func_003C7C38(void *);
extern f32 D_L30_001DCE48;
__asm__(".extern D_L30_001DCE48, 4");
__asm__(".extern D_L30_001DCE4C, 4");
extern f32 D_L30_001DCE4C;
/* Spawns a moby of class 0x15AD (a projectile) at the given position, flying along the given
   direction and facing it, on behalf of owner, with a lifetime of 333 frames. Returns it, or 0
   if it could not be spawned. */
u8 *func_L30_00342D98(u8 *owner, u128_t *position, f32 *direction) {
    u8 *shot = func_003C24B0(0x15AD, 0x80);
    u8 *pvars;
    f32 pitch, speed;
    if (shot != 0) {
        pvars = *(u8 **)(shot + 0x68);
        func_L01_00456160(shot, owner);
        *(s32 *)(pvars + 0x18) = -1;
        *(f32 *)(shot + 0xF8) = func_0038DAB8(func_0038D160(direction[0], direction[1]), 1.5707964f);
        pitch = func_0038D160(func_0038CED8(direction), direction[2]);
        speed = D_L30_001DCE48 * 0.020000001f;
        *(f32 *)(shot + 0xF0) = -pitch;
        func_0038CE20(pvars, direction, speed);
        *(u128_t *)(shot + 0x10) = *position;
        *(u8 **)(pvars + 0x10) = owner;
        *(u128_t *)(shot + 0xF0) = *(u128_t *)(owner + 0xF0);
        *(f32 *)(shot + 0x2C) = *(f32 *)(shot + 0x2C) * D_L30_001DCE4C;
        *(s32 *)(pvars + 0x14) = 0x14D;
        shot[0xBC] = 0;
        *(u16 *)(shot + 0x34) |= 0x41;
        func_003C7C38(shot);
    }
    return shot;
}
/* localdecomp:end func_L30_00342D98 */
