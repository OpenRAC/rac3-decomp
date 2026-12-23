#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_0046E318 */
extern u8 *D_L01_002212A8[];
extern f32 D_L01_001D7F34;
__asm__(".extern D_L01_001D7F34, 4");
extern s32 func_003883C8(void *);
extern void func_003C7CE0(u8 *);

void func_L01_0046E318(u8 *p) {
    u8 *puff = p + 0x20;
    if (func_003883C8(p + 0xA)) {
        *(f32 *)(puff + 8) = *(f32 *)(puff + 8) - *(f32 *)(puff + 0x18);
    }
    vec_add_ab(p + 0x10, p + 0x10, p + 0x20);
    if (*(void **)(puff + 0x1C) != 0) {
        vec_add_ba(p + 0x10, p + 0x10, *(void **)(puff + 0x1C));
    }
    p[8] = p[8] + puff[0x14];
    if (p[2] == *D_L01_002212A8[0]) {
        *(f32 *)(p + 0xC) = *(f32 *)(p + 0xC) + D_L01_001D7F34 * 0.016666668f * 210000.0f;
    }
    if (*(f32 *)(p + 0x18) < *(f32 *)(puff + 0x10)) {
        func_003C7CE0(p);
    }
}
/* localdecomp:end func_L01_0046E318 */
