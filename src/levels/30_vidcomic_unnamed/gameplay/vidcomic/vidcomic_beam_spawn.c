#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "pvars/vidcomic_unnamed.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L30_00340E18 */
extern struct Moby *moby_spawn(s32, s32);
extern f32 rand_angle(void);

typedef struct {
    s32 unk_00;
    s32 unk_04;
    u8 pad8[4];
    s16 unk_0C;
    s16 unk_0E;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    void *unk_20;
    void *unk_24;
    u8 unk_28;
    u8 unk_29;
    u8 unk_2A;
    u8 unk_2B;
    s32 unk_2C;
} VidcomicBeamVars;

/* Spawns a class 0x11AC moby (probably a beam) stretched between two points, which it keeps by
   pointer, with its owner, colors, sizes and random angles. Returns it, or 0. */
struct Moby *vidcomic_beam_spawn(void *start, void *owner, void *end,
                      f32 f12, f32 f13, f32 f14, f32 f15,
                      u8 a3, u8 a4, s16 a5, s16 a6, s32 a7, s32 s0, s32 s1, s32 s2, s32 s3) {
    struct Moby *beam = moby_spawn(0x11AC, 0x80);
    if (beam != 0) {
        struct VidcomicBeamVars *pvars = beam->pvar;
        pvars->unk_04 = s0;
        pvars->unk_2A = s1;
        pvars->unk_2C = s2;
        pvars->unk_28 = a3;
        pvars->unk_2B = s3;
        pvars->unk_29 = a4;
        pvars->unk_10 = f12;
        pvars->unk_14 = f13;
        pvars->unk_18 = f14;
        pvars->unk_1C = f15;
        pvars->unk_0C = a5;
        pvars->unk_0E = a6;
        pvars->unk_00 = a7;
        beam->parent = owner;
        beam->update_dist = 0xFF;
        beam->state = 0;
        pvars->unk_20 = end;
        pvars->unk_24 = start;
        *(vu0_q *)&beam->position = *(vu0_q *)start;
        beam->rotation.x = rand_angle();
        beam->rotation.y = rand_angle();
        beam->rotation.z = rand_angle();
        beam->state = 0;
    }
    return beam;
}
/* localdecomp:end func_L30_00340E18 */
