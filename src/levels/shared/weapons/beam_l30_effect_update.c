#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct S {
    int f0;
    int f4;
    char pad8[8];
    float f10;
    float f14;
    float f18;
    char pad1C[12];
    unsigned char f28;
    unsigned char f29;
    unsigned char f2A;
    unsigned char f2B;
    char pad2C[4];
    char f30[1];
} S;

/* localdecomp:start func_L30_00340F68 */
extern void gravity_direction(void *, void *, s32);
extern s32 rand_below(s32);
extern void jittery_beam_update(u8 *);
extern void beam_effect_draw(int *);
extern void draw_callback_add(void *, void *);
extern void moby_remove(u8 *);
extern s32 timer_tick(void *);

/* Update function of a beam effect moby: follows the point in its pvars, builds and draws the
   beam, and removes itself when it leaves the world bounds (2 to 1021) or its lifetime at
   pvars+0x2C reaches 0 (-1 lasts for ever). */
void beam_l30_effect_update(u8 *moby) {
    u128_t loc[3];
    u8 *pvars = *(u8 **)(moby + 0x68);
    u128_t *pos = (u128_t *)(moby + 0x10);

    *pos = **(u128_t **)(pvars + 0x24);
    loc[0] = *pos;
    gravity_direction(pos, &loc[1], 1);
    loc[2] = *pos;
    switch (moby[0x20]) {
    case 0:
        moby[0x20] = 1;
        *(u16 *)(moby + 0x34) |= 0x41;
        *(u16 *)(moby + 0x96) = rand_below(0xFFFF);
        break;
    case 1:
        jittery_beam_update(moby);
        draw_callback_add(beam_effect_draw, moby);
        break;
    }
    if (*(float *)(moby + 0x10) < 2.0f || *(float *)(moby + 0x10) > 1021.0f
        || *(float *)(moby + 0x14) < 2.0f || *(float *)(moby + 0x14) > 1021.0f
        || *(float *)(moby + 0x18) < 2.0f || *(float *)(moby + 0x18) > 1021.0f
        || *(s32 *)(pvars + 0x2C) == 0) {
        moby_remove(moby);
    } else {
        u16 *frame_count = (u16 *)(moby + 0x96);
        *frame_count = *frame_count + 1;
        if (*frame_count > 0xFFFE) {
            *frame_count = 0;
        }
        if (*(s32 *)(pvars + 0x2C) != -1) {
            timer_tick(pvars + 0x2C);
        }
    }
}
/* localdecomp:end func_L30_00340F68 */

/* localdecomp:start func_L30_003410F0 */
void ribbon_draw(void *, int, int, float, float, float, int, int, int);
/* Draw callback of the beam effect: draws its ribbon once, or twice with a wider, fainter second
   pass when the double flag is set. */
void beam_effect_draw(int *moby) {
    S *pvars = *(S **)((char *)moby + 0x68);
    if (pvars != 0) {
        if (pvars->f2A == 0) {
            ribbon_draw(pvars->f30, pvars->f28, pvars->f29, pvars->f10, pvars->f14, pvars->f18, 5, pvars->f0, pvars->f4);
        } else {
            if (pvars->f2B != 0) {
                ribbon_draw(pvars->f30, pvars->f28, pvars->f29, pvars->f10, pvars->f14, pvars->f18, 5, 0xBFBFBF, 0xBFBFBF);
            } else {
                ribbon_draw(pvars->f30, pvars->f28, pvars->f29, pvars->f10, pvars->f14, pvars->f18, 5, pvars->f0, pvars->f4);
            }
            ribbon_draw(pvars->f30, pvars->f28 << 1, pvars->f29 << 1, pvars->f10 * 0.0001f, pvars->f14 + pvars->f14, pvars->f18 * 1.15f, 5, pvars->f0, pvars->f4);
        }
    }
}
/* localdecomp:end func_L30_003410F0 */
