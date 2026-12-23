#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L33_003AEF48 */
extern void func_L33_003AF430(char *);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L33_003AF2B8(char *);
extern s32 func_L30_0034D8D8(void *, f32);
extern void func_L01_00404A10(void *, void *);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003A4F28(s32);
extern void func_L33_003AF628(void *);
extern void func_L33_003AF340(char *);
extern u8 D_001A30B0[];

/* Update of an electric arc hazard between two points. While it is enabled, in its on time and
   either end is near the view, it keeps its sound playing, queues its drawing and damages
   whatever crosses it; otherwise it stops the sound. */
void func_L33_003AEF48(char *moby) {
    char *pvars = *(char **)(moby + 0x68);
    s32 sound_slot;
    s32 slot;
    u8 *sound;

    if (*(u8 *)(moby + 0x20) == 0) {
        func_L33_003AF430(moby);
        func_L01_004450F0(moby, 1, -1);
    }
    if (*(s32 *)(pvars + 0x110) != 0 && func_L33_003AF2B8(moby) != 0 &&
        (func_L30_0034D8D8(pvars, 1.1f) != 0 || func_L30_0034D8D8(pvars + 0x10, 1.1f) != 0)) {
        slot = *(s32 *)(pvars + 0x11C);
        if (slot == -1) {
            goto make;
        }
        sound = D_001A30B0 + slot * 0x80;
        if (*(void **)(sound + 0xDC) != moby) {
            goto make;
        }
        if (*(u8 *)(sound + 0xD0) == 0) {
            goto make;
        }
        goto have;
make:
        *(s32 *)(pvars + 0x11C) = func_003A52A0(0, 4, moby);
have:
        func_L01_00404A10(func_L33_003AF628, moby);
        func_L33_003AF340(moby);
        return;
    }
    sound_slot = *(s32 *)(pvars + 0x11C);
    if (sound_slot != -1) {
        sound = D_001A30B0 + sound_slot * 0x80;
        if (*(void **)(sound + 0xDC) == moby && *(u8 *)(sound + 0xD0) != 0) {
            func_003A4F28(sound_slot);
        }
    }
    *(s32 *)(pvars + 0x11C) = -1;
}
/* localdecomp:end func_L33_003AEF48 */

/* localdecomp:start func_L33_003AF098 */
typedef int u128_t __attribute__((mode(TI)));
extern f32 func_L03_0034B440(s32, s32, s32, f32, f32, f32);
extern f32 func_003C4088(f32, f32, f32);
extern s32 func_0038DBD8(s32, s32, f32);
__asm__(".extern D_L33_001DEE14_003AF098, 4");
__asm__(".extern D_L33_001DEE10_003AF098, 4");
__asm__(".extern D_L33_001DEE0C_003AF098, 4");
__asm__(".extern D_L33_001DEE08_003AF098, 4");
__asm__(".extern D_L33_001DEE04_003AF098, 4");
__asm__(".extern D_L33_001DEE1C_003AF098, 4");
__asm__(".extern D_L33_001DEE50_003AF098, 4");
__asm__(".extern D_L33_001DEE4C_003AF098, 4");
__asm__(".extern D_L33_001DEE5C_003AF098, 4");
__asm__(".extern D_L33_001DEE58_003AF098, 4");
__asm__(".extern D_L33_001DEE18_003AF098, 4");
__asm__(".extern D_L33_001DEE30_003AF098, 4");
__asm__(".extern D_L33_001DEE2C_003AF098, 4");
__asm__(".extern D_L33_001DEE28_003AF098, 4");
__asm__(".extern D_L33_001DEE24_003AF098, 4");
__asm__(".extern D_L33_001DEE20_003AF098, 4");
__asm__(".extern D_L33_001DEE44_003AF098, 4");
__asm__(".extern D_L33_001DEE40_003AF098, 4");
__asm__(".extern D_L33_001DEE3C_003AF098, 4");
__asm__(".extern D_L33_001DEE38_003AF098, 4");
__asm__(".extern D_L33_001DEE34_003AF098, 4");
extern s32 D_L33_001DF6C0;
extern f32 D_L33_001DEE14_003AF098;
extern f32 D_L33_001DEE10_003AF098;
extern f32 D_L33_001DEE0C_003AF098;
extern f32 D_L33_001DEE08_003AF098;
extern f32 D_L33_001DEE04_003AF098;
extern s32 D_L33_001DEE1C_003AF098;
extern s32 D_L33_001DEE50_003AF098;
extern s32 D_L33_001DEE4C_003AF098;
extern s32 D_L33_001DEE5C_003AF098;
extern s32 D_L33_001DEE58_003AF098;
extern f32 D_L33_001DEE18_003AF098;
extern f32 D_L33_001DEE30_003AF098;
extern f32 D_L33_001DEE2C_003AF098;
extern f32 D_L33_001DEE28_003AF098;
extern f32 D_L33_001DEE24_003AF098;
extern f32 D_L33_001DEE20_003AF098;
extern f32 D_L33_001DEE44_003AF098;
extern f32 D_L33_001DEE40_003AF098;
extern f32 D_L33_001DEE3C_003AF098;
extern f32 D_L33_001DEE38_003AF098;
extern f32 D_L33_001DEE34_003AF098;

typedef struct {
    s32 f0;
    f32 f4, f8, fC, f10, f14, f18, f1C, f20, f24, f28, f2C, f30;
    s32 f34;
    s32 f38;
} S_003AF430;
extern S_003AF430 D_L33_001E2190_3AF430 __attribute__((section(".sdata")));

typedef struct { u128_t v0, v10, pad20, v30, v40; s32 f50, f54, f58, f5C; u8 pad60[0x80]; f32 fE0, fE4, fE8, fEC; } State_3AF098;
/* Animates the arc's look for this frame: copies the end points into the curve record, then
   pulses its widths and colors along repeating curves, each with its own random phase. */
void func_L33_003AF098(char *moby) {
    State_3AF098 *pvars = *(State_3AF098 **)(moby + 0x68);
    u128_t start = *(u128_t *)((u8 *)pvars + 0x0);
    u128_t end = *(u128_t *)((u8 *)pvars + 0x10);
    f32 phase_a, color_phase, phase_b, phase_c;

    *(u128_t *)((u8 *)pvars + 0x30) = start;
    *(u128_t *)((u8 *)pvars + 0x40) = end;
    phase_a = pvars->fE4 + func_L03_0034B440(0, 0, 5, (f32)D_L33_001DF6C0, D_L33_001DEE14_003AF098, 1.0f);
    phase_a -= cvtsw_asm(cvtws_asm(phase_a));
    D_L33_001E2190_3AF430.f2C = func_003C4088(D_L33_001DEE10_003AF098, D_L33_001DEE0C_003AF098, phase_a);
    D_L33_001E2190_3AF430.f30 = func_003C4088(D_L33_001DEE08_003AF098, D_L33_001DEE04_003AF098, phase_a);
    color_phase = pvars->fE0 + func_L03_0034B440(0, 0, 5, (f32)D_L33_001DF6C0, (f32)D_L33_001DEE1C_003AF098, 1.0f);
    color_phase -= cvtsw_asm(cvtws_asm(color_phase));
    pvars->f50 = func_0038DBD8(D_L33_001DEE50_003AF098, D_L33_001DEE4C_003AF098, color_phase);
    pvars->f58 = func_0038DBD8(D_L33_001DEE5C_003AF098, D_L33_001DEE58_003AF098, color_phase);
    color_phase += D_L33_001DEE18_003AF098;
    color_phase -= cvtsw_asm(cvtws_asm(color_phase));
    pvars->f54 = func_0038DBD8(D_L33_001DEE50_003AF098, D_L33_001DEE4C_003AF098, color_phase);
    pvars->f5C = func_0038DBD8(D_L33_001DEE5C_003AF098, D_L33_001DEE58_003AF098, color_phase);
    phase_b = pvars->fEC + func_L03_0034B440(0, 0, 5, (f32)D_L33_001DF6C0, D_L33_001DEE30_003AF098, 1.0f);
    phase_b -= cvtsw_asm(cvtws_asm(phase_b));
    D_L33_001E2190_3AF430.f1C = func_003C4088(D_L33_001DEE2C_003AF098, D_L33_001DEE28_003AF098, phase_b);
    D_L33_001E2190_3AF430.f20 = func_003C4088(D_L33_001DEE24_003AF098, D_L33_001DEE20_003AF098, phase_b);
    phase_c = pvars->fEC + func_L03_0034B440(0, 0, 5, (f32)D_L33_001DF6C0, D_L33_001DEE44_003AF098, 1.0f);
    phase_c -= cvtsw_asm(cvtws_asm(phase_c));
    D_L33_001E2190_3AF430.f24 = func_003C4088(D_L33_001DEE40_003AF098, D_L33_001DEE3C_003AF098, phase_c);
    D_L33_001E2190_3AF430.f28 = func_003C4088(D_L33_001DEE38_003AF098, D_L33_001DEE34_003AF098, phase_c);
}
/* localdecomp:end func_L33_003AF098 */

/* localdecomp:start func_L33_003AF2B8 */
extern s32 D_L33_001DF6C0;

/* Returns 1 when the current point in the arc's cycle (level time modulo the period at
   pvars+0x114) falls inside one of its four on windows. */
s32 func_L33_003AF2B8(char *moby) {
    char *pvars = *(char **)(moby + 0x68);
    s32 i;
    s32 is_on;
    f32 phase;

    phase = (f32)(D_L33_001DF6C0 % *(s32 *)(pvars + 0x114)) / (f32)*(s32 *)(pvars + 0x114);
    is_on = 0;
    for (i = 0; i < 4 && !is_on; i++) {
        f32 *window_start = (f32 *)(pvars + 0xF0);
        f32 *window_end = (f32 *)(pvars + 0x100);
        is_on = 0;
        if (window_start[i] <= phase && phase <= window_end[i]) {
            is_on = 1;
        }
    }
    return is_on;
}
/* localdecomp:end func_L33_003AF2B8 */

/* localdecomp:start func_L33_003AF340 */
/* log: first draft 40 diff (frame 0x40, por+sq); 0x30-byte struct + qzero + base pointer g: 7 diff; store p+0x2C before p+0x28 with temp v: MATCH (--as ps2as). The second D_L33_001DF6C0 read is $gp-relative while the first is lui: alias with .extern size, as L33_003BD978.c does. */
#include "vu0.h"

typedef struct {
    vu0_q q;
    char *obj;
    s32 flags;
    u8 b18;
    u8 b19;
    u16 h1A;
    f32 f1C;
    u8 pad20[0x10];
} __attribute__((aligned(16))) S_003AF340;

__asm__(".extern D_L33_001DEE78, 4");
__asm__(".extern D_L33_001DF6C0_3AF340, 4");
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_L01_00446978(void *, void *);
extern s32 func_003A52A0_003AF340(s32, s32, void *);
extern u8 D_L33_001E9600[];
extern s32 D_L33_001DEE78;
extern s32 D_L33_001DF6C0;
extern s32 D_L33_001DF6C0_3AF340;
extern s32 D_001A71A0[];

/* Traces a line between the arc's end points and queues damage on a moby it crosses. Plays a
   sound on the hero when a new moby is caught, or the same one again after a pause. */
void func_L33_003AF340(char *moby) {
    char *pvars = *(char **)(moby + 0x68);
    u8 *hit;
    s32 hit_moby;
    S_003AF340 damage;

    if (func_003D3CB0(pvars, pvars + 0x10, 0x11, 0, 0) == 0) {
        return;
    }
    hit = D_L33_001E9600;
    if (*(s32 *)(hit + 0x18) == 0) {
        return;
    }
    damage.flags = 0x1010001;
    qzero(&damage.q);
    damage.b18 = 3;
    damage.f1C = 20.0f;
    damage.b19 = 2;
    damage.h1A = *(u16 *)(moby + 0xAA);
    damage.obj = moby;
    func_L01_00446978(*(void **)(hit + 0x18), &damage);
    if (*(s32 *)(pvars + 0x2C) + D_L33_001DEE78 < D_L33_001DF6C0) {
        *(s32 *)(pvars + 0x28) = 0;
    }
    hit_moby = *(s32 *)(hit + 0x18);
    if (hit_moby != *(s32 *)(pvars + 0x28)) {
        *(s32 *)(pvars + 0x2C) = D_L33_001DF6C0_3AF340;
        *(s32 *)(pvars + 0x28) = hit_moby;
        func_003A52A0_003AF340(0x1E, 0, (void *)D_001A71A0[0]);
    }
}
/* localdecomp:end func_L33_003AF340 */

/* localdecomp:start func_L33_003AF430 */
typedef int u128_003AF430 __attribute__((mode(TI)));

__asm__(".extern D_L33_001DFC00, 4");
__asm__(".extern D_L33_001DEE48, 4");
__asm__(".extern D_L33_001DEE54, 4");
__asm__(".extern D_L33_001DEE60, 4");
__asm__(".extern D_L33_001DEE68, 4");
__asm__(".extern D_L33_001DEE64, 4");
__asm__(".extern D_L33_001DEE70, 4");
__asm__(".extern D_L33_001DEE6C, 4");
__asm__(".extern D_L33_001DEE74, 4");
__asm__(".extern D_L33_001DEE28, 4");
__asm__(".extern D_L33_001DEE20, 4");
__asm__(".extern D_L33_001DEE3C, 4");
__asm__(".extern D_L33_001DEE34, 4");
__asm__(".extern D_L33_001DEE0C, 4");
__asm__(".extern D_L33_001DEE04, 4");
extern u8 *D_L33_001DFC00;
extern s32 D_L33_001DEE48;
extern s32 D_L33_001DEE54;
extern f32 D_L33_001DEE60;
extern f32 D_L33_001DEE68;
extern f32 D_L33_001DEE64;
extern f32 D_L33_001DEE70;
extern f32 D_L33_001DEE6C;
extern f32 D_L33_001DEE74;
extern f32 D_L33_001DEE28;
extern f32 D_L33_001DEE20;
extern f32 D_L33_001DEE3C;
extern f32 D_L33_001DEE34;
extern f32 D_L33_001DEE0C;
extern f32 D_L33_001DEE04;
extern char D_L33_001E2190;
extern void func_L01_004AA7E8(void *, s32);
extern f32 func_003824E0(f32, f32);
extern void func_L01_0040C7A0(void *, void *);

typedef struct {
    u128_003AF430 pa;
    union {
        u128_003AF430 q;
        f32 f[4];
    } pb;
    s32 a;
    s32 b;
    s32 f28;
    s32 f2C;
    u8 u30[0xB0];
    f32 r[4];
    u8 padF0[0x20];
    s32 f110;
    s32 pad114;
    s32 f118;
    s32 f11C;
} P_003AF430;

/* Sets up the arc: hides the moby itself, takes the end points from the two cuboids in the
   settings (or the moby's position and 2 units along x), picks random animation phases and, the
   first time, fills the shared curve style. */
void func_L33_003AF430(char *moby) {
    P_003AF430 *pvars;

    *(s32 *)(moby + 0x98) = 0;
    *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & ~0x1000;
    pvars = *(P_003AF430 **)(moby + 0x68);
    func_L01_004AA7E8(moby, 1);
    if (pvars->a != -1) {
        pvars->pa = *(u128_003AF430 *)(D_L33_001DFC00 + pvars->a * 0x80 + 0x30);
    } else {
        pvars->pa = *(u128_003AF430 *)(moby + 0x10);
    }
    if (pvars->b != -1) {
        pvars->pb.q = *(u128_003AF430 *)(D_L33_001DFC00 + pvars->b * 0x80 + 0x30);
    } else {
        pvars->pb.q = *(u128_003AF430 *)(moby + 0x10);
        pvars->pb.f[0] += 2.0f;
    }
    pvars->f118 = 0;
    pvars->f110 = 1;
    pvars->f28 = 0;
    pvars->f2C = 0;
    pvars->f11C = -1;
    pvars->r[1] = func_003824E0(0.0f, 1.0f);
    pvars->r[0] = func_003824E0(0.0f, 1.0f);
    pvars->r[3] = func_003824E0(0.0f, 1.0f);
    pvars->r[2] = func_003824E0(0.0f, 1.0f);
    if (D_L33_001DEE48 == 0) {
        D_L33_001DEE48 = 1;
        D_L33_001E2190_3AF430.f0 = D_L33_001DEE54;
        D_L33_001E2190_3AF430.f4 = D_L33_001DEE60;
        D_L33_001E2190_3AF430.f8 = D_L33_001DEE68;
        D_L33_001E2190_3AF430.fC = D_L33_001DEE64;
        D_L33_001E2190_3AF430.f10 = D_L33_001DEE70;
        D_L33_001E2190_3AF430.f14 = D_L33_001DEE6C;
        D_L33_001E2190_3AF430.f18 = D_L33_001DEE74;
        D_L33_001E2190_3AF430.f1C = D_L33_001DEE28;
        D_L33_001E2190_3AF430.f20 = D_L33_001DEE20;
        D_L33_001E2190_3AF430.f24 = D_L33_001DEE3C;
        D_L33_001E2190_3AF430.f28 = D_L33_001DEE34;
        D_L33_001E2190_3AF430.f2C = D_L33_001DEE0C;
        D_L33_001E2190_3AF430.f30 = D_L33_001DEE04;
        D_L33_001E2190_3AF430.f34 = 0;
        D_L33_001E2190_3AF430.f38 = 0;
    }
    func_L01_0040C7A0(pvars->u30, &D_L33_001E2190);
}
/* localdecomp:end func_L33_003AF430 */
