#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L03_003B99B8 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x7C];
    s16 h7C;
    u8 pad7E[0xF0 - 0x7E];
    f32 fF0;
} Child_003B7D18;

typedef struct {
    Child_003B7D18 *p[4];
    union { s32 w10[4]; struct { f32 f10; f32 f14; f32 f18; f32 f1C; } f; } u;
} St_003B7D18;

extern s32 D_L03_001DEAC0;
extern f32 D_L03_001DEAB4;
extern f32 D_L03_001DEAB8;
extern f32 D_L03_001DEAB0;
extern s32 D_L03_001DEAC4;
extern s32 D_L03_001DEAC8;
__asm__(".extern D_L03_001DEAC0, 4");
__asm__(".extern D_L03_001DEAB4, 4");
__asm__(".extern D_L03_001DEAB8, 4");
__asm__(".extern D_L03_001DEAB0, 4");

extern Child_003B7D18 *func_L03_003B9938(void *);
extern void func_L03_003B9D08(u8 *);
extern s32 func_L01_00456250(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_0038D308(u8 *, u8 *);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038CF00(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_003C2880(void *);

/* Update of the ring's cover (class 0x1C4F): creates four segments and follows the ring; once
   triggered it opens them one at a time, three by swinging and the last by sliding out, then
   removes them. */
void func_L03_003B99B8(void *moby_ptr) {
    u8 *moby = moby_ptr;
    St_003B7D18 *vars;
    Child_003B7D18 **segment;
    vu0_v4 tmp;
    s32 n;
    s32 m;

    vars = *(St_003B7D18 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        moby[0x30] = 0xFF;
        for (n = 0; n < 4; n++) {
            vars->u.w10[n] = 0;
            vars->p[n] = func_L03_003B9938(moby);
            if (vars->p[n] != 0) vars->p[n]->h7C = 1 << n;
        }
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (*(u8 **)(moby + 0xB8) != 0 && *(s16 *)(*(u8 **)(moby + 0xB8) + 0xAA) == 0x1AE0) {
            *(f32 *)(moby + 0xF0) = *(f32 *)(*(u8 **)((u8 *)vars + 0x20) + 0xF0);
            func_0038D308(moby + 0xC0, moby + 0xF0);
            func_L03_003B9D08(moby);
        }
        if (func_L01_00456250(moby) != 0) {
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 2:
        if ((f32)D_L03_001DEAC0 <= vars->u.f.f10) {
            vars->p[0]->h7C = 0;
            func_L01_004450F0(moby, 3, -1);
        } else if (vars->p[0] != 0) {
            func_L03_003B9D08(moby);
            vars->u.f.f10 = vars->u.f.f10 + D_L03_001DEAB4;
            vars->p[0]->fF0 = func_0038DAB8(*(f32 *)(moby + 0xF0), vars->u.f.f10 * 0.017453292f);
            func_0038D308((u8 *)vars->p[0] + 0xC0, (u8 *)vars->p[0] + 0xF0);
        }
        break;
    case 3:
        if ((f32)D_L03_001DEAC4 <= vars->u.f.f14) {
            vars->p[1]->h7C = 0;
            func_L01_004450F0(moby, 4, -1);
        } else if (vars->p[1] != 0) {
            func_L03_003B9D08(moby);
            vars->u.f.f14 = vars->u.f.f14 + D_L03_001DEAB4;
            vars->p[1]->fF0 = func_0038DAB8(*(f32 *)(moby + 0xF0), vars->u.f.f14 * 0.017453292f);
            func_0038D308((u8 *)vars->p[1] + 0xC0, (u8 *)vars->p[1] + 0xF0);
        }
        break;
    case 4:
        func_L03_003B9D08(moby);
        if ((f32)D_L03_001DEAC8 <= vars->u.f.f18) {
            vars->p[2]->h7C = 0;
            func_L01_004450F0(moby, 5, -1);
        } else if (vars->p[2] != 0) {
            func_L03_003B9D08(moby);
            vars->u.f.f18 = vars->u.f.f18 + D_L03_001DEAB4;
            vars->p[2]->fF0 = func_0038DAB8(*(f32 *)(moby + 0xF0), vars->u.f.f18 * 0.017453292f);
            func_0038D308((u8 *)vars->p[2] + 0xC0, (u8 *)vars->p[2] + 0xF0);
        }
        break;
    case 5:
        if (D_L03_001DEAB8 <= func_0038CF00((u8 *)vars->p[3] + 0x10, moby + 0x10)) {
            func_L01_004450F0(moby, 6, -1);
        } else if (vars->p[3] != 0) {
            vars->u.f.f1C = vars->u.f.f1C + D_L03_001DEAB0 * 0.020000001f;
            func_0038CF68(&tmp, (u8 *)vars->p[3] + 0xD0, vars->u.f.f1C);
            vec_add_ba((u8 *)vars->p[3] + 0x10, moby + 0x10, &tmp);
        }
        break;
    case 6:
        segment = vars->p;
        for (m = 3; m >= 0; m--) {
            if (*segment != 0) func_003C2880(*segment);
            segment++;
        }
        break;
    }
}
/* localdecomp:end func_L03_003B99B8 */

/* localdecomp:start func_L03_003B9D08 */

extern void func_0038D308(u8 *, u8 *);

/* Moves the four cover segments to the moby's position and x rotation. */
void func_L03_003B9D08(u8 *moby) {
    u8 **segments = *(u8 ***)(moby + 104);
    s32 i;
    for (i = 3; i >= 0; i--) {
        if (*segments != 0) {
            *(f32 *)(*segments + 240) = *(f32 *)(moby + 240);
            *(u128_t *)(*segments + 16) = *(u128_t *)(moby + 16);
            func_0038D308(*segments + 192, *segments + 240);
        }
        segments++;
    }
}
/* localdecomp:end func_L03_003B9D08 */
