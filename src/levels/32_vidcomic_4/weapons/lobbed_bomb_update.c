#include "common.h"

/* localdecomp:start func_L32_003B37A8 */
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

extern void func_L32_003B4310(u8 *a0);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_004561B8(u8 *);
extern s32 func_L01_004AAC98(s32, s32, s32, s32);
extern void func_L32_003B41E8(void *arg0, void *arg1, f32 arg2, f32 arg3, f32 *arg4);
extern void func_L30_0034C8A8(void *, void *);
extern void func_L01_00404A10(void *, void *);
extern void func_L04_00523E58(s32);
extern void func_L30_0034CC28(void *, void *, void *, s32, s32, f32);
extern s32 func_003D4D00(void *, s32, void *, void *, f32);
extern s32 func_0038CAD0(void *);
extern void func_003C2880(void *);
extern u8 D_L32_001D66B0[] __attribute__((section(".sdata")));
extern u8 D_L32_001E2440[] __attribute__((section(".sdata")));
extern u8 D_L32_001E2460[] __attribute__((section(".sdata")));
extern f32 D_L32_001DECDC;
__asm__(".extern D_L32_001DECDC, 4");
extern f32 D_L32_001DECE0;
__asm__(".extern D_L32_001DECE0, 4");
extern s32 D_L32_001DECE4;
__asm__(".extern D_L32_001DECE4, 4");
extern f32 D_L32_001DECF0;
__asm__(".extern D_L32_001DECF0, 4");
extern f32 D_L32_001DED2C;
__asm__(".extern D_L32_001DED2C, 4");

/* Update of a lobbed projectile. State 1 flies it along an arc from start to end while its trail
   particles spawn; state 2 explodes it on arrival (damage and sound), lets the burst particles
   finish and removes the moby. */
void func_L32_003B37A8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 previous_pos;
    u8 buf[0x30];
    f32 scroll;

    if (moby[0x20] == 0) {
        func_L32_003B4310(moby);
        func_L01_004450F0(moby, 1, -1);
    }
    switch (moby[0x20]) {
    case 1:
        if (func_L01_004561B8(moby) != 0) {
            func_L01_004AAC98(8, 0, (s32)moby, 0x19D1);
        }
        *(f32 *)(pvars + 0x34) += D_L32_001DECF0;
        if (1.0f <= *(f32 *)(pvars + 0x34)) {
            func_L01_004450F0(moby, 2, -1);
            break;
        }
        previous_pos = *(vu0_v4 *)(moby + 0x10);
        func_L32_003B41E8(moby, moby + 0x10, -1.0f, 0.01f, (f32 *)(pvars + 0x34));
        vec_sub_ab(pvars + 0x20, moby + 0x10, &previous_pos);
        scroll = *(f32 *)(pvars + 0x48) + D_L32_001DED2C;
        *(f32 *)(pvars + 0x48) = scroll - cvtsw_asm(cvtws_asm(scroll));
        if (0.0f < *(f32 *)(pvars + 0x34)) {
            func_L30_0034C8A8(D_L32_001E2440, moby);
            func_L01_00404A10(func_L04_00523E58, moby);
        }
        break;
    case 2:
        if (func_L01_004561B8(moby) != 0) {
            u8 *pos = moby + 0x10;
            *(u128_t *)pos = *(u128_t *)(pvars + 0x10);
            func_L30_0034CC28(buf, moby, D_L32_001D66B0, 1, 0, D_L32_001DECDC);
            *(s32 *)(buf + 0x14) |= 0x30000;
            func_003D4D00(pos, 1, moby, buf, D_L32_001DECE0);
            *(s32 *)(pvars + 0x38) = D_L32_001DECE4;
            func_L01_004AAC98(9, 0, (s32)moby, 0x19D1);
        }
        *(f32 *)(pvars + 0x3C) -= D_L32_001DECF0;
        if (*(f32 *)(pvars + 0x3C) < 0.0f) {
            *(f32 *)(pvars + 0x3C) = 0.0f;
        }
        if (0.0f < *(f32 *)(pvars + 0x3C)) {
            func_L30_0034C8A8(D_L32_001E2460, moby);
            func_L01_00404A10(func_L04_00523E58, moby);
        }
        if (func_0038CAD0(pvars + 0x38) != 0) {
            func_003C2880(moby);
        }
        break;
    }
}
/* localdecomp:end func_L32_003B37A8 */
