#include "common.h"

/* localdecomp:start func_L31_003A12B0 */
extern s32 D_L31_001DE750;
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
typedef struct { u8 pad[0x30]; u8 f30; u8 f31; s16 f32; } M_003A12B0;
typedef int Q_003A12B0 __attribute__((mode(TI)));

/* Spawns a vid-comic shot (class 0x18C5) at a position with a velocity, an acceleration taken
   from x and z of accel, four colors, a primary flag, a damage value, a fragment speed and a
   scale. Returns the moby, or 0. */
u8 *func_L31_003A12B0(u8 *source, void *velocity, void *position, f32 *accel, s32 color_a0, s32 color_a1, s32 color_b0, s32 color_b1, s32 is_primary,
                      f32 damage, f32 fragment_speed, f32 scale) {
    u8 *moby = func_003C24B0(0x18C5, 0x80);
    if (moby != 0) {
        u8 *vars;
        s32 lifetime;
        moby[0x30] = 0xFF;
        ((M_003A12B0 *)moby)->f32 = 0xFF;
        moby[0x31] = 1;
        moby[0x20] = 0;
        vars = *(u8 **)(moby + 0x68);
        *(unsigned long *)(moby + 0x38) = *(unsigned long *)(source + 0x38);
        *(Q_003A12B0 *)(moby + 0x10) = *(Q_003A12B0 *)position;
        *(Q_003A12B0 *)(vars + 0x10) = *(Q_003A12B0 *)velocity;
        lifetime = (D_L31_001DE750 * 5 + 2) / 6;
        *(f32 *)(vars + 0x20) = accel[0];
        *(f32 *)(vars + 0x24) = accel[2];
        *(f32 *)(vars + 0x60) = scale;
        *(f32 *)(vars + 0x2C) = damage;
        *(u8 **)(vars + 0x30) = source;
        *(f32 *)(vars + 0x38) = fragment_speed;
        *(s32 *)(vars + 0x3C) = is_primary;
        *(s32 *)(vars + 0x44) = color_a0;
        *(s32 *)(vars + 0x48) = color_a1;
        *(s32 *)(vars + 0x4C) = color_b0;
        *(s32 *)(vars + 0x50) = color_b1;
        *(s32 *)(vars + 0x34) = -1;
        *(s32 *)(vars + 0x54) = -1;
        *(s32 *)(vars + 0x40) = 0;
        *(s32 *)(vars + 0x58) = 0;
        *(s32 *)(vars + 0x5C) = 0;
        *(s32 *)(vars + 0x28) = lifetime;
        func_L01_004450F0(moby, 0, -1);
    }
    return moby;
}
/* localdecomp:end func_L31_003A12B0 */
