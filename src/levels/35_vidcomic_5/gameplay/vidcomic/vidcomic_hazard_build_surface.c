#include "common.h"

/* declared by functions of L35_003A5780.c, which this file was cut from */
extern f32 func_0038D098(f32);
void func_L35_003A5978(void *);

/* localdecomp:start func_L35_003A5978 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003A5978;
typedef struct {
    u8 pad00[0x10];
    V_003A5978 pos;
    u8 pad20[0xE0];
} M_003A5978;
typedef struct {
    u8 pad00[0x10];
    V_003A5978 pts[1];
} P_003A5978;
typedef struct {
    u8 pad00[0x48];
    f32 f48;
    u8 pad4C[4];
    f32 f50;
    u8 pad54[4];
    f32 f58;
    u8 pad5C[4];
    V_003A5978 *f60;
    u8 pad64[4];
    P_003A5978 *f68;
    u8 pad6C[4];
    s32 f70;
    s32 f74;
} S_003A5978;
extern u8 D_001A4BE0[];
__asm__(".extern D_L35_001DF89C, 16");
extern M_003A5978 *D_L35_001DF89C;
extern V_003A5978 D_L35_001E2500;
__asm__(".extern D_L35_001DEAB0, 4");
extern s32 D_L35_001DEAB0;
__asm__(".extern D_L35_001DEAB4, 4");
extern s32 D_L35_001DEAB4;
__asm__(".extern D_L35_001DEAB8, 4");
extern s32 D_L35_001DEAB8;
__asm__(".extern D_L35_001DEABC, 4");
extern f32 D_L35_001DEABC;
__asm__(".extern D_L35_001DEAC0, 4");
extern f32 D_L35_001DEAC0;
__asm__(".extern D_L35_001DEAC4, 4");
extern f32 D_L35_001DEAC4;
__asm__(".extern D_L35_001DEAC8, 4");
extern f32 D_L35_001DEAC8;
__asm__(".extern D_L35_001DEACC, 4");
extern f32 D_L35_001DEACC;
__asm__(".extern D_L35_001DEAD0, 4");
extern f32 D_L35_001DEAD0;
extern void func_L30_0034CDC0(f32 *, f32 *, f32 *, f32 *, f32);
extern void func_L35_003A5878(void *, f32, f32);
extern f32 func_0038DB48(f32);
extern f32 func_0038D098(f32);
extern f32 func_003C4088(f32, f32, f32);

static __inline__ void vcopy_003A5978(V_003A5978 *d, V_003A5978 *s) { *(vu0_q *)d = *(vu0_q *)s; }
/* Rebuilds the hazard's shape for this frame across the camera's view: its box matrix and
   inverse, the two mobys that follow the camera, and the strip of point pairs for the surface
   and front face. */
void func_L35_003A5978(void *moby) {
    S_003A5978 *pvars = *(S_003A5978 **)((u8 *)moby + 0x68);
    u8 *hero;
    f32 bounds[4];
    f32 center_x;
    s32 i;
    s32 k;
    M_003A5978 *moby_a;
    M_003A5978 *moby_b;

    /* View edges at the hero's depth: left, right, bottom, top. */
    func_L30_0034CDC0(&bounds[0], &bounds[1], &bounds[2], &bounds[3], 1.0f);
    hero = D_001A4BE0;
    center_x = (bounds[0] + bounds[1]) * 0.5f;
    qzero(&pvars->f60[0]);
    pvars->f60[0].x = fabs_asm(bounds[1] - center_x);
    qzero(&pvars->f60[1]);
    pvars->f60[1].y = fabs_asm(D_L35_001DEAC4) * 0.5f;
    qzero(&pvars->f60[2]);
    pvars->f60[2].z = D_L35_001DEACC * 0.5f;
    pvars->f60[3].x = center_x;
    pvars->f60[3].y = *(f32 *)(hero + 0x84) + D_L35_001DEABC + D_L35_001DEAC4 * 0.5f;
    pvars->f60[3].z = pvars->f48;
    pvars->f60[3].w = 1.0f;
    qzero(&pvars->f60[4]);
    pvars->f60[4].x = 1.0f / pvars->f60[0].x;
    qzero(&pvars->f60[5]);
    pvars->f60[5].y = 1.0f / pvars->f60[1].y;
    qzero(&pvars->f60[6]);
    pvars->f60[6].z = 1.0f / pvars->f60[2].z;
    qzero(&pvars->f60[7]);

    moby_a = &D_L35_001DF89C[pvars->f74];
    *(vu0_q *)&moby_a->pos = *(vu0_q *)&D_L35_001E2500;
    moby_a->pos.z -= 1.0f;
    moby_b = &D_L35_001DF89C[pvars->f70];
    *(vu0_q *)&moby_b->pos = *(vu0_q *)&D_L35_001E2500;
    moby_b->pos.z -= 1.0f;
    func_L35_003A5878(moby_b, pvars->f58, pvars->f50);

    for (k = 0; k < D_L35_001DEAB8; k += 2) {
        u8 *h = D_001A4BE0;
        pvars->f68->pts[k].x = bounds[0] - 5.0f;
        pvars->f68->pts[k].y = *(f32 *)(h + 0x84) + 8.0f + D_L35_001DEAC8 * ((f32)k / (f32)D_L35_001DEAB4);
        pvars->f68->pts[k].z = pvars->f48;
        vcopy_003A5978(&pvars->f68->pts[k + 1], &pvars->f68->pts[k]);
        pvars->f68->pts[k + 1].x = bounds[1] + 5.0f;
    }
    for (i = 0; i < D_L35_001DEAB0; i += 2) {
        u8 *h = D_001A4BE0;
        k = D_L35_001DEAB8 + i;
        pvars->f68->pts[k].x = bounds[0];
        pvars->f68->pts[k].y = *(f32 *)(h + 0x84) + D_L35_001DEABC + D_L35_001DEAC8
            + (D_L35_001DEAC0 - D_L35_001DEAC8) * (f32)i / (f32)D_L35_001DEAB0;
        pvars->f68->pts[k].z = pvars->f48 + (D_L35_001DEAC0 - D_L35_001DEAC8)
            * (1.0f - func_0038D098(func_0038DB48((f32)i * 1.5707964f / (f32)D_L35_001DEAB0)));
        vcopy_003A5978(&pvars->f68->pts[k + 1], &pvars->f68->pts[k]);
        pvars->f68->pts[k + 1].x = bounds[1];
    }
    for (i = 0; i < D_L35_001DEAB4; i += 2) {
        u8 *h = D_001A4BE0;
        k = D_L35_001DEAB8 + D_L35_001DEAB0 + i;
        pvars->f68->pts[k].x = bounds[0];
        pvars->f68->pts[k].y = *(f32 *)(h + 0x84) + D_L35_001DEABC + D_L35_001DEAC0;
        pvars->f68->pts[k].z = func_003C4088(pvars->f48 + D_L35_001DEAC0 - D_L35_001DEAC8,
                               bounds[2] - D_L35_001DEAD0, (f32)i / (f32)(D_L35_001DEAB4 - 2));
        vcopy_003A5978(&pvars->f68->pts[k + 1], &pvars->f68->pts[k]);
        pvars->f68->pts[k + 1].x = bounds[1];
    }
}
/* localdecomp:end func_L35_003A5978 */
