#include "common.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L01_0046C260 */
extern s32 func_0037E1D8(s32);
extern void particle_spawn_ripple(u8 *, s32, s32, f32, f32);
extern void particle_spawn_falling_us(u8 *, u8 *, s32, s32);
extern s32 func_003883C8(void *);
extern void func_003C7CE0(u8 *);

void func_L01_0046C260(u8 *p) {
    u8 *puff = p + 0x20;
    *(f32 *)(puff + 0x10) = *(f32 *)(puff + 0x10) + 0.0075f;
    *(f32 *)(puff + 8) = *(f32 *)(puff + 8) - *(f32 *)(puff + 0xC);
    *(f32 *)(p + 0xC) = *(f32 *)(puff + 0x14) * *(f32 *)(puff + 0x10) * 210000.0f;
    p[8] = p[8] + puff[0x1A];
    vec_add_ab(p + 0x10, p + 0x10, p + 0x20);
    if (*(f32 *)(p + 0x18) <= *(f32 *)(puff + 0x1C)) {
        if (func_0037E1D8(6) == 1) {
            particle_spawn_ripple(p + 0x10, 0, -1, 0.4f, 31500.002f);
        }
    }
    if (func_0037E1D8(6) == 1 && *(s16 *)(puff + 0x18) >= 0x32) {
        particle_spawn_falling_us(p + 0x10, puff, 1, 0x14);
    }
    *(u16 *)(puff + 0x18) = *(u16 *)(puff + 0x18) + 1;
    if (func_003883C8(p + 0xA)) {
        func_003C7CE0(p);
    }
}
/* localdecomp:end func_L01_0046C260 */
