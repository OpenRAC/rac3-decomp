#include "common.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L32_003B41E8 */
void func_003C4098(void *, void *, void *, f32);

/* Writes the point of the projectile's arc at *progress: a straight line from start to end plus
   a parabolic rise in y and z. If *progress is closer than min_step to previous_t it is first
   pushed that far away, clamped to 0..1. */
void func_L32_003B41E8(void *moby, void *out_pos, f32 previous_t, f32 min_step, f32 *progress) {
    u8 *pvars;
    u128_t start;
    u128_t end;
    f32 t;

    pvars = *(u8 **)((u8 *)moby + 0x68);
    if (fabs_asm(*progress - previous_t) < min_step) {
        if (*progress < previous_t) {
            t = previous_t - min_step;
        } else {
            t = previous_t + min_step;
        }
        *progress = t;
        if (1.0f < t) {
            *progress = 1.0f;
        } else if (t < 0.0f) {
            *progress = 0.0f;
        }
    }
    start = *(u128_t *)pvars;
    end = *(u128_t *)(pvars + 0x10);
    func_003C4098(out_pos, &start, &end, *progress);
    *(f32 *)((u8 *)out_pos + 4) = *(f32 *)((u8 *)out_pos + 4) + *(f32 *)(pvars + 0x30) * 4.0f * *progress * (1.0f - *progress);
    *(f32 *)((u8 *)out_pos + 8) = *(f32 *)((u8 *)out_pos + 8) + *(f32 *)(pvars + 0x30) * 8.0f * *progress * (1.0f - *progress);
}
/* localdecomp:end func_L32_003B41E8 */

/* localdecomp:start func_L32_003B4310 */
extern f32 D_L32_001DED24;
extern s32 D_L32_001DECEC;
extern s32 D_L32_001DED54;
extern s32 D_L32_001DED58;
extern s32 D_L32_001DED5C;
extern f32 D_L32_001DED64;
extern s32 D_L32_001DED68;
extern s32 D_L32_001DED90;
extern s32 D_L32_001DED94;
extern s32 D_L32_001DED98;
extern f32 D_L32_001DEDB8;
extern s32 D_L32_001DEDBC;
extern u8 D_L32_001E2440[] __attribute__((section(".sdata")));
extern u8 D_L32_001E2460[] __attribute__((section(".sdata")));
extern s32 func_00382498(s32, s32);
extern void func_L01_004AA7E8(void *, s32);
extern void func_L03_0034B218(u8 *, s32, s32, f32, s32, void *);
extern void func_L32_003B43F8(u8 *, u8 *);
extern void func_L32_003B4850(u8 *, u8 *);

/* Initializes the projectile: resets progress and spin, picks one of two colors at random, hides
   and silences the moby, and sets up the two shared particle emitters the first time. */
void func_L32_003B4310(u8 *moby) {
    f32 trail_time = D_L32_001DED24;
    u8 *pvars = *(u8 **)(moby + 0x68);

    *(s32 *)(pvars + 0x34) = 0;
    *(f32 *)(pvars + 0x3C) = trail_time;
    *(s32 *)(pvars + 0x40) = func_00382498(0, 1);
    *(s32 *)(pvars + 0x44) = 0;
    *(s32 *)(pvars + 0x48) = 0;
    *(s32 *)(moby + 0x98) = 0;
    *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & ~0x1000;
    func_L01_004AA7E8(moby, 1);
    if (D_L32_001DECEC == 0) {
        D_L32_001DECEC = 1;
        func_L03_0034B218(D_L32_001E2440, D_L32_001DED58, D_L32_001DED5C, D_L32_001DED64, D_L32_001DED68, (void *)func_L32_003B43F8);
        *(s32 *)(D_L32_001E2440 + 0x10) = D_L32_001DED54;
        func_L03_0034B218(D_L32_001E2460, D_L32_001DED94, D_L32_001DED98, D_L32_001DEDB8, D_L32_001DEDBC, (void *)func_L32_003B4850);
        *(s32 *)(D_L32_001E2460 + 0x10) = D_L32_001DED90;
    }
}
/* localdecomp:end func_L32_003B4310 */
