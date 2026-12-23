#include "common.h"

/* declared by functions of L32_003A0228.c, which this file was cut from */
extern f32 func_L03_0034B440(s32, s32, s32, f32, f32, f32);
extern void func_L30_0034C8A8(void *, void *);
extern void func_L32_003A25B0(void *, f32, f32);
extern void func_L32_003A2508(void *, f32, s32);
extern void func_L32_003A14C8(void *, s32);
extern s32 func_0038CAD0(void *);
extern f32 D_L32_001DE6C8;

/* localdecomp:start func_L32_003A06B8 */
#include "vu0.h"

extern f32 func_003C4088(f32, f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003A4F28(s32);
extern void func_L01_00404A10(void *, void *);
extern void func_L32_003A2830(void *);
extern void func_L32_003A3420(void *, f32);
extern void func_L32_003A3CA8(void *);
extern void func_L32_003A3E70(void *);
extern u8 D_001A30B0[];
extern u8 D_L32_001E2240_003A06B8[] __attribute__((section(".sdata")));
__asm__(".extern D_L32_001E2240_003A06B8, 16");
extern s32 D_L32_001DE6E4;
extern s32 D_L32_001DE6E0;
extern f32 D_L32_001DE6D0;
extern f32 D_L32_001DE6D4;
extern f32 D_L32_001DE6C4;
extern f32 D_L32_001DE674;
extern f32 D_L32_001DE688[] __attribute__((section(".sdata")));
extern f32 D_L32_001DE698[] __attribute__((section(".sdata")));
extern s32 D_L32_001DF9C0;
extern f32 D_L32_001DE810;
extern f32 D_L32_001DE7E4;
extern f32 D_L32_001E222C;
extern f32 D_L32_001E2224[] __attribute__((section(".sdata")));
extern vu0_q D_L32_001E99A0;

__asm__(".extern D_L32_001DE6E4, 4");
__asm__(".extern D_L32_001DE6E0, 4");
__asm__(".extern D_L32_001DE6D0, 4");
__asm__(".extern D_L32_001DE6D4, 4");
__asm__(".extern D_L32_001DE6C4, 4");
__asm__(".extern D_L32_001DE6C8, 4");
__asm__(".extern D_L32_001DE674, 4");
__asm__(".extern D_L32_001DF9C0, 4");
__asm__(".extern D_L32_001DE810, 4");
__asm__(".extern D_L32_001DE7E4, 4");
__asm__(".extern D_L32_001E222C, 4");
__asm__(".extern D_L32_001E2224, 16");
__asm__(".extern D_L32_001DE688, 8");
__asm__(".extern D_L32_001DE698, 8");

typedef struct {
    u8 pad0[0x1C0];
    vu0_q target;
    f32 ribbon_angles[3];
    u8 pad1DC[0x1EC - 0x1DC];
    s32 strike_frame;
    f32 beam_length;
    s32 sound_slot;
    u8 pad1F8[0x220 - 0x1F8];
    s32 timer;
} Vars_003A06B8;

/* Ring state 2, the beam attack: lengthens the beam towards its target, records where it strikes
   and spreads the ground wave from there, loops the beam's sound while it lasts and queues the
   drawing. Goes to ring state 4 when the timer ends after a strike. */
void func_L32_003A06B8(void *moby) {
    Vars_003A06B8 *pvars;
    f32 one;
    f32 progress;
    f32 spin;
    s32 i;
    u8 *slot;
    vu0_v4 beam_end;

    pvars = *(Vars_003A06B8 **)((u8 *)moby + 0x68);
    one = 1.0f;
    progress = func_L03_0034B440(1, 0, 0, (f32)pvars->timer, (f32)D_L32_001DE6E4, one);
    spin = func_003C4088(D_L32_001DE6D0, D_L32_001DE6D4, progress);
    func_L32_003A25B0(moby, spin, func_003C4088(D_L32_001DE6C4, D_L32_001DE6C8, progress));
    func_L32_003A2508(moby, one, 2);
    for (i = 0; i < 3; i++) {
        pvars->ribbon_angles[i] += D_L32_001DE698[i];
        if (D_L32_001DE688[i] < pvars->ribbon_angles[i]) {
            pvars->ribbon_angles[i] -= D_L32_001DE688[i];
        }
    }
    func_L30_0034C8A8(D_L32_001E2240_003A06B8, moby);
    func_L30_0034C8A8(D_L32_001E2240_003A06B8, moby);
    pvars->beam_length += D_L32_001DE674;
    if (35.0f < pvars->beam_length) {
        pvars->beam_length = 35.0f;
    }
    vec_sub_ba(&beam_end, &pvars->target, (u8 *)moby + 0x10);
    func_0038CF68(&beam_end, &beam_end, pvars->beam_length);
    vec_add_ab(&beam_end, &beam_end, (u8 *)moby + 0x10);
    if (func_003D3CB0((u8 *)moby + 0x10, &beam_end, 2, moby, 0) != 0) {
        if (pvars->strike_frame == 0) {
            pvars->strike_frame = D_L32_001DF9C0;
            pvars->target = D_L32_001E99A0;
        }
        if (func_0038CAD0(D_L32_001E2224) == 0 && D_L32_001E222C < D_L32_001DE810) {
            D_L32_001E2224[2] = D_L32_001E222C + D_L32_001DE7E4;
        }
        func_L32_003A2830(moby);
        if (func_0038CAD0(&pvars->timer) != 0) {
            func_L32_003A14C8(moby, 4);
        }
    }
    if (D_L32_001DE6E4 - D_L32_001DE6E0 < pvars->timer) {
        s32 idx = pvars->sound_slot;
        if (idx == -1 || (slot = D_001A30B0 + (idx << 7), *(void **)(slot + 0xDC) != moby) || *(u8 *)(slot + 0xD0) == 0) {
            pvars->sound_slot = func_003A52A0(3, 4, moby);
        }
        func_L32_003A3420(moby, func_L03_0034B440(1, 0, 0, (f32)(pvars->timer - (D_L32_001DE6E4 - D_L32_001DE6E0)),
                                                  (f32)D_L32_001DE6E0, 1.0f));
        if (pvars->strike_frame != 0) {
            func_L32_003A3CA8(moby);
        }
    } else {
        s32 idx = pvars->sound_slot;
        if (idx != -1) {
            slot = D_001A30B0 + (idx << 7);
            if (*(void **)(slot + 0xDC) == moby && *(u8 *)(slot + 0xD0) != 0) {
                func_003A4F28(idx);
            }
        }
        pvars->sound_slot = -1;
    }
    func_L01_00404A10(func_L32_003A3E70, moby);
}
/* localdecomp:end func_L32_003A06B8 */
