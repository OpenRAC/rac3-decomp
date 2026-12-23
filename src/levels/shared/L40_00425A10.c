#include "common.h"

/* localdecomp:start func_L40_00425A10 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00425A10;
typedef struct { u8 r, g, b; } C3_00425A10;
typedef struct {
    u8 p0[0x230]; s32 target;
    u8 p234[0x23C - 0x234]; s32 ring_alpha;
    u8 p240[0x2A0 - 0x240]; s32 idle;
} V_00425A10;
typedef struct {
    u8 p0[0x10]; V4_00425A10 pos;
    u8 p20[0x68 - 0x20]; V_00425A10 *vars;
    u8 p6C[0xBE - 0x6C]; u8 bBE;
    u8 pBF[0xC0 - 0xBF]; u8 fC0[0x10];
} M_00425A10;

extern f32 D_L40_0024775C;
extern f32 D_L40_00247760;
extern f32 D_L40_00247768;
extern f32 D_L40_0024776C;
extern f32 D_L40_00247770;
extern s32 D_L40_00247774;
extern s32 D_L40_00247778;
extern s32 D_L40_00247754;
extern s32 D_L40_00247758;
extern s32 D_L40_00247764;
extern C3_00425A10 D_L40_00247780[];
extern void func_0038CC88(void *, void *, s32);
extern void func_0038CE20(void *, void *, f32);
extern void func_003D9740(void *, s32, f32, s32, s32, s32);

/* Draw hook of a gatling turret: draws two spinning rings round it (fx_ring_fan) that fade in
   while it is idle or has no target (pVar +0x2A0, +0x230) and fade out otherwise. The rings are
   red-tinted for team 0 (+0xBE bit 3). @param moby the turret moby */
void func_L40_00425A10(M_00425A10 *moby) {
    V4_00425A10 basis[4];
    C3_00425A10 first_color;
    C3_00425A10 second_color;
    V_00425A10 *pvar;
    f32 spin;

    spin = D_L40_0024775C + D_L40_00247760;
    pvar = moby->vars;
    D_L40_0024775C = spin;
    if (spin >= 7.0f) {
        D_L40_0024775C = spin - 7.0f;
    }
    func_0038CC88(basis, moby->fC0, 0x30);
    basis[3] = moby->pos;
    func_0038CE20(&basis[0], &basis[0], D_L40_00247770);
    func_0038CE20(&basis[1], &basis[1], D_L40_0024776C);
    func_0038CE20(&basis[2], &basis[2], D_L40_00247768);
    if (pvar->target == 0 || pvar->idle != 0) {
        if (pvar->ring_alpha < D_L40_00247774) {
            pvar->ring_alpha = pvar->ring_alpha + D_L40_00247778;
        }
    } else {
        if (pvar->ring_alpha > 0) {
            pvar->ring_alpha = pvar->ring_alpha - D_L40_00247778;
        }
    }
    if (pvar->ring_alpha > D_L40_00247774) {
        pvar->ring_alpha = D_L40_00247774;
    }
    if (pvar->ring_alpha < 0) {
        pvar->ring_alpha = 0;
    }
    first_color = D_L40_00247780[0];
    second_color = D_L40_00247780[0];
    if (moby->bBE & 8) {
        first_color.r = 0xFF;
        first_color.b = 0x80;
        second_color.r = 0xFF;
        second_color.b = 0x80;
    }
    func_003D9740(basis, D_L40_00247754, D_L40_0024775C, (pvar->ring_alpha << 24) | (first_color.b << 16) | (first_color.g << 8) | first_color.r, D_L40_00247764, 1);
    func_003D9740(basis, D_L40_00247758, D_L40_0024775C, (pvar->ring_alpha << 24) | (second_color.b << 16) | (second_color.g << 8) | second_color.r, D_L40_00247764, 1);
}
/* localdecomp:end func_L40_00425A10 */
