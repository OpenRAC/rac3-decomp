#include "common.h"
#include "vu0.h"

typedef struct S_003BED60 {
    u8 pad00[4];
    u8 f04[8];
    f32 f0C;
    f32 f10;
    u8 pad14[0x28];
    s32 f3C;
} S_003BED60;
typedef struct S_003BED60_arg {
    u8 pad00[0x68];
    S_003BED60 *f68;
} S_003BED60_arg;

/* localdecomp:start func_L32_003BE008 */
void func_L32_003BE830();
void func_L32_003BED60(void *);
void func_L32_003BE960(void *);
void func_L32_003BE498(void *);
void func_L01_00404A10(void *, void *);
void func_L01_004450F0(void *, s32, s32);

/* Update of a flame jet: initializes it, then runs its warm-up (state 1) or burning (state 2)
   handler and queues its draw callback. */
void func_L32_003BE008(void *moby) {
    u8 initial_state = *(volatile u8 *)((u8 *)moby + 0x20);
    u8 state;
    if (initial_state != 0) {
        state = *(u8 *)((u8 *)moby + 0x20);
    } else {
        do {
            func_L32_003BE830();
        } while (0);
        func_L01_004450F0(moby, 1, -1);
        state = *(u8 *)((u8 *)moby + 0x20);
    }
    switch (state) {
    case 1:
        func_L32_003BED60(moby);
        break;
    case 2:
        func_L32_003BE960(moby);
        break;
    }
    func_L01_00404A10(func_L32_003BE498, moby);
}
/* localdecomp:end func_L32_003BE008 */

/* localdecomp:start func_L32_003BE098 */
extern s32 D_L32_001DF1C8;
extern s32 D_L32_001DF1D4;
extern s32 D_L32_001DF1D0;
extern f32 D_L32_001DF310[] __attribute__((section(".sdata")));
extern f32 D_L32_001DF280[] __attribute__((section(".sdata")));
extern f32 D_L32_001DF328[] __attribute__((section(".sdata")));
extern f32 D_L32_001DF268[] __attribute__((section(".sdata")));
extern f32 D_L32_001DF2C8[] __attribute__((section(".sdata")));
extern f32 D_L32_001DF2B0[] __attribute__((section(".sdata")));
extern f32 D_L32_001DF250[] __attribute__((section(".sdata")));
extern f32 D_L32_001DF298[] __attribute__((section(".sdata")));
extern f32 D_L32_001DF2E0[] __attribute__((section(".sdata")));
extern u32 D_L32_001DF200[] __attribute__((section(".sdata")));
extern u32 D_L32_001DF2F8[] __attribute__((section(".sdata")));
extern u32 D_L32_001DF1E8[] __attribute__((section(".sdata")));
__asm__(".extern D_L32_001DF1C8, 4");
__asm__(".extern D_L32_001DF1D4, 4");
__asm__(".extern D_L32_001DF1D0, 4");
__asm__(".extern D_L32_001DF310, 4");
__asm__(".extern D_L32_001DF280, 4");
__asm__(".extern D_L32_001DF328, 4");
__asm__(".extern D_L32_001DF268, 4");
__asm__(".extern D_L32_001DF2C8, 4");
__asm__(".extern D_L32_001DF2B0, 4");
__asm__(".extern D_L32_001DF250, 4");
__asm__(".extern D_L32_001DF298, 4");
__asm__(".extern D_L32_001DF2E0, 4");
__asm__(".extern D_L32_001DF200, 4");
__asm__(".extern D_L32_001DF2F8, 4");
__asm__(".extern D_L32_001DF1E8, 4");
extern f32 D_L32_002A5260[16][3];
extern f32 D_L32_002A5320[16][2];
extern u32 D_L32_001E25B0[16] __attribute__((section(".sdata")));
__asm__(".extern D_L32_001E25B0, 64");
/* Draws the burning jet's five upright curved ribbons with scrolling textures, fading in at the
   start and out at the end of the burn. */
/* Five fading ribbons of 16 vertices (positions, alpha gradient, scrolling UVs), each sent with
   func_003D3A24. D_L32_001E25B0 is a section(".sdata") extern with a 64-byte .extern hint, so its
   address is one unsplit `la` (retail's lui/addiu into the same register for the giv init and the
   last call's a2); with split HIGH/LO_SUM pairs m loses $fp to the (n+1)*12 row giv by one insn. */
void func_L32_003BE098(void *moby_ptr) {
    extern f32 func_0038D0B0(f32);
    extern f32 func_0038D098(f32);
    extern long func_00389598(u32);
    extern void func_003A9440(s32, unsigned long);
    extern void func_0038C750(void);
    extern void func_003D3A24(s32, void *, void *, void *, s32);
    u8 *moby = moby_ptr;
    struct { s32 pad0; s32 timer; u8 pad8[0xC]; f32 phases[5]; } *pvars = *(void **)(moby + 0x68);
    f32 fade;
    f32 t, angle, value, phase;
    s32 i, vertex;
    u32 color;
    if (pvars->timer < D_L32_001DF1C8 - D_L32_001DF1D4) {
        if (pvars->timer < D_L32_001DF1D0) fade = (f32)pvars->timer / (f32)D_L32_001DF1D0;
        else fade = 1.0f;
    } else fade = (f32)(D_L32_001DF1C8 - pvars->timer) / (f32)D_L32_001DF1D4;
    for (i = 0; i < 5; i++) {
        for (vertex = 0; vertex < 16; vertex += 2) {
            D_L32_002A5260[vertex+1][0] = D_L32_002A5260[vertex][0] = *(f32 *)(moby + 0x10) + D_L32_001DF328[i];
            D_L32_002A5260[vertex+1][1] = D_L32_002A5260[vertex][1] = *(f32 *)(moby + 0x14) + D_L32_001DF268[i];
            t = vertex * 0.0625f;
            angle = t * 1.5707963705062866f;
            value = func_0038D0B0(angle);
            D_L32_002A5260[vertex+1][2] = D_L32_002A5260[vertex][2] = *(f32 *)(moby + 0x18) + fade * D_L32_001DF250[i] * value;
            D_L32_002A5260[vertex][0] -= D_L32_001DF310[i] * func_0038D098(angle);
            value = func_0038D098(angle);
            D_L32_002A5260[vertex+1][0] += D_L32_001DF310[i] * value;
            color = (D_L32_001DF200[i] & 0xFFFFFF) | ((s32)((1.0f - t) * 128.0f) << 24);
            D_L32_001E25B0[vertex] = D_L32_001E25B0[vertex+1] = color;
            phase = pvars->phases[i] + D_L32_001DF2C8[i];
            pvars->phases[i] = phase - cvtsw_asm(cvtws_asm(phase));
            D_L32_002A5320[vertex][0] = D_L32_001DF298[i];
            D_L32_002A5320[vertex+1][0] = D_L32_001DF298[i] + D_L32_001DF2E0[i];
            D_L32_002A5320[vertex+1][1] = D_L32_002A5320[vertex][1] = pvars->phases[i] + D_L32_001DF2B0[i] + t * D_L32_001DF280[i];
        }
        func_003A9440(6, func_00389598(D_L32_001DF2F8[i]));
        func_003A9440(8, 0);
        if (D_L32_001DF1E8[i]) func_003A9440(0x42, ((unsigned long)0x8000 << 24) | 0x44);
        else func_003A9440(0x42, ((unsigned long)0x8000 << 24) | 0x48);
        func_0038C750();
        func_003D3A24(16, D_L32_002A5260, D_L32_001E25B0, D_L32_002A5320, 1);
    }
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L32_003BE098 */

/* localdecomp:start func_L32_003BE498 */
void func_L32_003BE098(void *);
void func_L32_003BE4E8();

/* Draw callback of the flame jet: draws its ground sprites and, while it is burning, its
   ribbons. */
void func_L32_003BE498(void *moby) {
    if ((u8) (*(u8 *)((u8 *)moby + 0x20)) < 0xFDU) {
        func_L32_003BE4E8();
        if ((*(u8 *)((u8 *)moby + 0x20)) == 2) {
            func_L32_003BE098(moby);
        }
    }
}
/* localdecomp:end func_L32_003BE498 */
