#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L04_003553F0 */
extern s32 D_L04_001DD308, D_L04_001DD30C;
__asm__(".extern D_L04_001DD308, 4");
__asm__(".extern D_L04_001DD30C, 4");
extern u8 D_L04_001D66B0[] __attribute__((section(".sdata")));
extern u8 *func_003C24B0(s32, s32);
extern f32 func_0038CEA8(void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038CED8(void *);
extern void func_0038D308(void *, void *);
extern f32 func_003824E0(f32, f32);
extern u8 *func_L01_0046B458(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern void func_003A52A0(s32, s32, void *);

/* Fires an energy bolt (class 0xEA7) from a position with a velocity, turned to face along it;
   returns the moby, or 0. Spawns two sparkles and plays the class's sound 0 at the launch. */
u8 *func_L04_003553F0(u8 *source, vu0_v4 *velocity, vu0_v4 *position, s32 damage_flags, s32 skip_source, s32 arg5, s32 extra, f32 damage) {
    u8 *moby = func_003C24B0(0xEA7, 0x80);
    u8 *pvars;
    f32 flash_size, phase_step;
    s32 w0, w1;
    if (moby) {
        moby[0x30] = 0xFF;
        *(u16 *)(moby + 0x32) = 0xFF;
        moby[0x31] = 1;
        moby[0x20] = 0;
        pvars = *(u8 **)(moby + 0x68);
        *(unsigned long *)(moby + 0x38) = *(unsigned long *)(source + 0x38);
        *(vu0_v4 *)(moby + 0x10) = *position;
        *(vu0_v4 *)pvars = *velocity;
        *(f32 *)(pvars + 0x14) = damage;
        *(u8 **)(pvars + 0x10) = source;
        *(f32 *)(pvars + 0x20) = 0.15f;
        *(u16 *)(moby + 0x34) |= 0x208;
        *(s32 *)(pvars + 0x2C) = damage_flags;
        *(s32 *)(pvars + 0x30) = skip_source;
        pvars[0x34] = arg5;
        phase_step = func_0038CEA8(velocity) * 0.8f;
        *(f32 *)(pvars + 0x3C) = phase_step;
        *(f32 *)(pvars + 0x38) = -phase_step;
        *(f32 *)(moby + 0xF8) = func_0038DAB8(func_0038D160(velocity->x, velocity->y), 1.5707963705062866f);
        *(f32 *)(moby + 0xF0) = -func_0038D160(func_0038CED8(velocity), velocity->z);
        func_0038D308(moby + 0xC0, moby + 0xF0);
        *(u16 *)(moby + 0x34) |= 0x100;
        moby[0x23] = 0x80;
        *(f32 *)(moby + 0x2C) = 0.0725f;
        *(s32 *)(pvars + 0x24) = 0;
        flash_size = func_003824E0(1.5f, 3.0f);
        w0 = D_L04_001DD308;
        w1 = D_L04_001DD30C;
        *(s32 *)(pvars + 0x4C) = extra;
        *(s32 *)(pvars + 0x40) = w0;
        *(s32 *)(pvars + 0x48) = 0x80803010;
        *(s32 *)(pvars + 0x44) = w1;
        func_L01_0046B458(moby + 0x10, 12, flash_size * 0.3f, flash_size, 0x80803010, 0, 10, D_L04_001D66B0, 0.0f, 0);
        func_L01_0046B458(moby + 0x10, 12, flash_size * 0.04f, flash_size * 0.4f, -1, 1, -10, D_L04_001D66B0, 0.0f, 0);
        func_003A52A0(0, 0, moby);
    }
    return moby;
}
/* localdecomp:end func_L04_003553F0 */

/* localdecomp:start func_L04_00355678 */
extern void func_L04_00355740(void *, s32, s32, void *, f32);

/* Draw callback of an energy bolt: draws its trail at the moby's position in the two colors held
   in its pvars. */
void func_L04_00355678(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 104);
    func_L04_00355740(moby + 16, *(s32 *)(pvars + 64), *(s32 *)(pvars + 68), moby, *(f32 *)(moby + 44) * 90.0f);
}
/* localdecomp:end func_L04_00355678 */
