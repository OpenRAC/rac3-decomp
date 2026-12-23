#include "common.h"

/* declared by functions of L32_003B5828.c, which this file was cut from */
typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L32_003B8390 */

extern u8 *func_003C24B0(s32, s32);
extern void func_L01_004AA7E8(u8 *, s32);
extern f32 D_L32_001DEF90;
__asm__(".extern D_L32_001DEF90, 4");
extern f32 D_L32_001DEF8C;
__asm__(".extern D_L32_001DEF8C, 4");

/* Spawns an empty enemy flock controller (class 0x1C96) at pos with the given pull strength and
   pull radius (defaults are used for values of 0 or less), and returns it. */
u8 *func_L32_003B8390(u8 *pos, f32 strength, f32 radius) {
    u8 *moby;
    u8 *pvars;
    s32 *slot;
    s32 i;

    moby = func_003C24B0(0x1C96, 0x90);
    if (moby == 0) {
        return 0;
    }
    *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
    *(s32 *)(moby + 0x98) = 0;
    *(u8 *)(moby + 0x30) = 0xFF;
    func_L01_004AA7E8(moby, 1);
    *(u128_t *)(moby + 0x10) = *(u128_t *)pos;
    pvars = *(u8 **)(moby + 0x68);
    slot = (s32 *)(pvars + 0x7C);
    i = 31;
    do {
        *slot = 0;
        slot--;
        i--;
    } while (i >= 0);
    *(f32 *)(pvars + 0x80) = (0.0f < strength) ? strength : D_L32_001DEF90;
    *(f32 *)(pvars + 0x84) = (0.0f < radius) ? radius : D_L32_001DEF8C;
    *(s32 *)(pvars + 0x88) = 1;
    return moby;
}
/* localdecomp:end func_L32_003B8390 */
