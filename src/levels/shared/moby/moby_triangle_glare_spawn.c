#include "common.h"

/* localdecomp:start func_L11_00348CA0 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00348CA0;
typedef struct { V4_00348CA0 r[3]; } M3_00348CA0;
__asm__(".extern D_L11_001DD1D0, 4");
__asm__(".extern D_L11_001DD1D8, 4");
__asm__(".extern D_L11_001DD1E0, 4");
extern s32 D_L11_001DD1D0;
extern s32 D_L11_001DD1D8;
extern f32 D_L11_001DD1E0;
extern s32 D_L11_001DD1D4;
extern s32 D_L11_001DD1DC;
extern f32 D_L11_001DD1E4;
extern M3_00348CA0 D_L11_001DD1F0;
extern u8 D_L11_001D66B0[8];
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern s32 *func_L01_00470668(void *, void *, s32, f32);

/* Spawns one glare particle at a random point inside a triangle of three points given in the
   moby's frame, with a random life and size. */
void func_L11_00348CA0(u8 *moby) {
    f32 weight[3];
    V4_00348CA0 pos;
    V4_00348CA0 corner;
    M3_00348CA0 triangle;
    f32 scale;
    f32 sum;
    s32 life;
    s32 i;
    s32 j;
    s32 *particle;

    scale = -(func_003824E0(D_L11_001DD1E0, D_L11_001DD1E4) * 0.00040000002f);
    life = (func_00382498(D_L11_001DD1D8, D_L11_001DD1DC) * 5 + 2) / 6;
    for (i = 0; i < 3; i++) {
        weight[i] = func_003824E0(0.0f, 1.0f);
    }
    sum = 1.0f / (weight[0] + weight[1] + weight[2]);
    for (j = 0; j < 3; j++) {
        weight[j] *= sum;
    }
    triangle = D_L11_001DD1F0;
    func_0038CE20(&pos, &triangle.r[0], weight[0]);
    func_0038CE20(&corner, &triangle.r[1], weight[1]);
    vec_add_ba(&pos, &pos, &corner);
    func_0038CE20(&corner, &triangle.r[2], weight[2]);
    vec_add_ba(&pos, &pos, &corner);
    func_0038D000(&pos, &pos, moby + 0xC0);
    vec_add_ba(&pos, &pos, moby + 0x10);
    particle = func_L01_00470668(&pos, D_L11_001D66B0, life, scale);
    if (particle != 0) {
        particle[1] = D_L11_001DD1D0;
        particle[3] = D_L11_001DD1D4;
    }
}
/* localdecomp:end func_L11_00348CA0 */
