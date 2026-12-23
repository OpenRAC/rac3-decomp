#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L31_003ABC08 */
/* Ps2EeAs only uses $gp for these if it knows their size before the use. */
__asm__(".extern D_L31_001DEAB8, 4");
__asm__(".extern D_L31_001DEACC, 4");
__asm__(".extern D_L31_001DEAD0, 4");
__asm__(".extern D_L31_001DEAE0, 4");
__asm__(".extern D_L31_001DEAE4, 4");
__asm__(".extern D_L31_001DEAE8, 4");
extern s32 D_L31_001DEAB8;
extern s32 D_L31_001DEACC;
extern s32 D_L31_001DEAD0;
extern f32 D_L31_001DEAE0;
extern s32 D_L31_001DEAE4;
extern s32 D_L31_001DEAE8;
extern u8 D_L31_001E1CF0[] __attribute__((section(".sdata")));
extern void func_L31_003ABF70(u8 *);
extern void func_L31_003ABD70(u8 *, u8 *);
extern s32 func_L01_004561B8(u8 *);
extern void func_L01_00446780(u8 *, u8 *, s32, s32, s32, s32, f32, f32, f32);
extern s32 func_003A52A0(s32, s32, u8 *);
/* L36_003A7F38.c declares it (f32, u8 *, s32, s32, s32, void *): the same registers; this order gives retail's argument loads */
extern void func_L03_0034B218(u8 *, s32, s32, f32, s32, void *);
extern f32 func_L03_0034B148(s32 a0, s32 a1, f32 f);
extern s32 func_0038CAD0(u8 *);
extern void func_003C2880(void *);
extern void func_L30_0034C8A8(u8 *, u8 *);

/* Update of a falling lump of debris: flies until it lands, then does area damage, starts the
   dust emitter and fades out before removing itself. */
void func_L31_003ABC08(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 state = moby[0x20];

    switch (state) {
    case 0:
        func_L31_003ABF70(moby);
        break;
    case 1:
        if (func_L01_004561B8(moby) != 0) {
            if (*(s32 *)(vars + 0x10) > 0) {
                func_L01_00446780(moby, moby + 0x10, 1, 0, 1, 0, *(f32 *)(vars + 0x24), (f32)*(s32 *)(vars + 0x10), 1.0f);
            }
            if (*(s16 *)(moby + 0xAA) == 0x1B1D) {
                func_003A52A0(0, 0, moby);
            }
            if (D_L31_001DEAE8 == 0) {
                func_L03_0034B218(D_L31_001E1CF0, D_L31_001DEACC, D_L31_001DEAD0, D_L31_001DEAE0, D_L31_001DEAE4, (void *)func_L31_003ABD70);
                D_L31_001DEAE8 = state;
            }
            *(s32 *)(vars + 0x14) = D_L31_001DEAB8;
        }
        moby[0x23] = (s32)(func_L03_0034B148(D_L31_001DEAB8 - *(s32 *)(vars + 0x14), D_L31_001DEAB8, 0.0f) * 128.0f);
        if (func_0038CAD0(vars + 0x14) != 0) {
            func_003C2880(moby);
        } else {
            func_L30_0034C8A8(D_L31_001E1CF0, moby);
        }
        break;
    }
}
/* localdecomp:end func_L31_003ABC08 */

/* localdecomp:start func_L31_003ABD70 */
__asm__(".extern D_L31_001DEABC, 4");
__asm__(".extern D_L31_001DEAC0, 4");
__asm__(".extern D_L31_001DEAC4, 4");
__asm__(".extern D_L31_001DEAC8, 4");
__asm__(".extern D_L31_001DEAD4, 4");
__asm__(".extern D_L31_001DEAD8, 4");
__asm__(".extern D_L31_001DEADC, 4");
extern f32 D_L31_001DEABC;
extern s32 D_L31_001DEAC0;
extern s32 D_L31_001DEAC4;
extern f32 D_L31_001DEAC8;
extern f32 D_L31_001DEAD4;
extern f32 D_L31_001DEAD8;
extern f32 D_L31_001DEADC;
typedef struct { u8 pad0[3]; u8 b3; s32 c4; u8 b8; u8 pad9; s16 tA; f32 xC; f32 v10[4]; } P_003ABD70;
typedef struct { u8 *m; s32 x4; s16 x8; u16 xA; u16 xC; u16 xE; f32 x10; } E_003ABD70;
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DB48(f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern f32 func_003C4088(f32, f32, f32);

/* Particle callback of the debris dust emitter: on a particle's first frame it scatters it
   around the emitting moby; every frame it moves it vertically and updates its color, alpha and
   size over its life. */
void func_L31_003ABD70(u8 *particle, u8 *emitter) {
    P_003ABD70 *part = (P_003ABD70 *)particle;
    E_003ABD70 *emit = (E_003ABD70 *)emitter;
    u8 *anchor;
    s32 count;
    f32 angle;
    f32 distance;
    f32 start_alpha;
    f32 end_alpha;

    if (emit == 0) {
        return;
    }
    do {
        anchor = emit->m;
    } while (0);
    count = emit->x4;
    if (anchor == 0 || count == 0) {
        return;
    }
    if (emit->xA & 1) {
        angle = func_0038DB48(func_003824E0(0.0f, 6.2831855f));
        distance = func_003824E0(0.0f, 1.0f) * D_L31_001DEABC * *(f32 *)(anchor + 0xC) * 0.0009765625f;
        *(u128_t *)part->v10 = *(u128_t *)(anchor + 0x10);
        part->v10[0] += distance * func_0038D098(angle);
        part->v10[2] += distance * func_0038D0B0(angle);
        part->v10[1] += distance * func_003824E0(-0.5f, 0.5f);
    }
    emit->x10 += D_L31_001DEAC8;
    part->v10[2] += emit->x10;
    part->c4 = func_0038DBD8(D_L31_001DEAC0, D_L31_001DEAC4, func_L03_0034B148(part->tA, emit->x8, 0.0f));
    start_alpha = (f32)(emit->xE & 0xFF);
    end_alpha = start_alpha + D_L31_001DEAD4 * (f32)emit->x8 * (f32)(emit->xE >> 8) * 0.00390625f;
    part->b8 = func_003C4088(start_alpha, end_alpha, func_L03_0034B148(part->tA, emit->x8, 0.0f));
    part->xC = func_003C4088(D_L31_001DEAD8, D_L31_001DEADC, func_L03_0034B148(part->tA, emit->x8, 0.0f));
}
/* localdecomp:end func_L31_003ABD70 */
