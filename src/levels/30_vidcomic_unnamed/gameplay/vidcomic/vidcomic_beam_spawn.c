#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"

/* localdecomp:start func_L30_00340E18 */
/* log: first draft (sq_ra class: checked with --flags=-fno-opt-stack, the 20 save-slot diffs aside)
 *  29 diff (9 body) -> stack args s1/s3 s32 (lw+sb) -> floats after a2 in the signature: 24 (4 body)
 *  -> a1's store before m[0x30]: 20 diff, all of them save/restore slots (body exact). */
typedef int Q_00340E18 __attribute__((mode(TI)));
extern u8 *moby_spawn(s32, s32);
extern f32 rand_angle(void);

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[4];
    s16 hC;
    s16 hE;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    void *f20;
    void *f24;
    u8 b28;
    u8 b29;
    u8 b2A;
    u8 b2B;
    s32 f2C;
} VidcomicBeamVars;

/* Spawns a class 0x11AC moby (probably a beam) stretched between two points, which it keeps by
   pointer, with its owner, colors, sizes and random angles. Returns it, or 0. */
u8 *vidcomic_beam_spawn(void *start, void *owner, void *end,
                      f32 f12, f32 f13, f32 f14, f32 f15,
                      u8 a3, u8 a4, s16 a5, s16 a6, s32 a7, s32 s0, s32 s1, s32 s2, s32 s3) {
    u8 *beam = moby_spawn(0x11AC, 0x80);
    if (beam != 0) {
        VidcomicBeamVars *pvars = *(VidcomicBeamVars **)(beam + 0x68);
        pvars->f4 = s0;
        pvars->b2A = s1;
        pvars->f2C = s2;
        pvars->b28 = a3;
        pvars->b2B = s3;
        pvars->b29 = a4;
        pvars->f10 = f12;
        pvars->f14 = f13;
        pvars->f18 = f14;
        pvars->f1C = f15;
        pvars->hC = a5;
        pvars->hE = a6;
        pvars->f0 = a7;
        *(void **)(beam + 0xB8) = owner;
        beam[0x30] = 0xFF;
        beam[0x20] = 0;
        pvars->f20 = end;
        pvars->f24 = start;
        *(Q_00340E18 *)(beam + 0x10) = *(Q_00340E18 *)start;
        *(f32 *)(beam + 0xF0) = rand_angle();
        *(f32 *)(beam + 0xF4) = rand_angle();
        *(f32 *)(beam + 0xF8) = rand_angle();
        beam[0x20] = 0;
    }
    return beam;
}
/* localdecomp:end func_L30_00340E18 */
