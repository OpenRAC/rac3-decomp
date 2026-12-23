#include "common.h"

/* declared by functions of L08_0037CD98.c, which this file was cut from */
typedef int q_0037CD98 __attribute__((mode(TI)));

/* localdecomp:start func_L08_0037D450 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_0037D450;
typedef struct {
    V_0037D450 h[3];
    V_0037D450 vertex[8][8];
    V_0037D450 uv[8][8];
    f32 ripple[8][8];
    f32 phase[8][8];
} E_0037D450;
typedef struct {
    V_0037D450 m[4];
    s32 c40, c44, c48, c4C;
    f32 uv[4][2];
    long x70, x78, x80, x88;
} S_0037D450;
extern E_0037D450 D_0028FF60[];
extern f32 D_001DDA80;
__asm__(".extern D_001DDA80, 4");
extern void func_00389478(void *, f32 *, f32 *);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);
extern long func_00389598(s32);
extern void func_003D2DA0(void *, void *, s32);

/* Draw callback for the two rippling sheets: advances each vertex's phase by a random step of up
   to 4 degrees, offsets its screen-based texture coordinate by the ripple, then draws each grid
   as 7x7 quads. */
void func_L08_0037D450(void) {
    S_0037D450 quad;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 n;
    s32 rgba;
    f32 amplitude;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 8; j++) {
            for (k = 0; k < 8; k++) {
                func_00389478(&D_0028FF60[i].vertex[j][k], &D_0028FF60[i].uv[j][k].x, &D_0028FF60[i].uv[j][k].y);
                D_0028FF60[i].ripple[j][k] = func_0038D0B0(D_0028FF60[i].phase[j][k] = func_0038DAB8(D_0028FF60[i].phase[j][k], func_003824E0(0.0f, 4.0f) * 0.017453292f)) * 0.5f + 0.5f;
                amplitude = D_001DDA80;
                D_0028FF60[i].uv[j][k].x += amplitude + (-amplitude - amplitude) * D_0028FF60[i].ripple[j][k];
                D_0028FF60[i].uv[j][k].y += -amplitude + (amplitude + amplitude) * D_0028FF60[i].ripple[j][k];
            }
        }
        quad.x78 = func_00389598(-1);
        quad.x80 = 0xFF9000000260L;
        quad.x70 = 5;
        quad.x88 = 0x8000000000L;
        rgba = 0x80808080;
        quad.c4C = rgba;
        quad.c48 = rgba;
        quad.c44 = rgba;
        quad.c40 = rgba;
        for (m = 0; m < 7; m++) {
            for (n = 0; n < 7; n++) {
                *(q_0037CD98 *)&quad.m[0] = *(q_0037CD98 *)&D_0028FF60[i].vertex[m + 1][n];
                *(q_0037CD98 *)&quad.m[1] = *(q_0037CD98 *)&D_0028FF60[i].vertex[m][n];
                *(q_0037CD98 *)&quad.m[2] = *(q_0037CD98 *)&D_0028FF60[i].vertex[m + 1][n + 1];
                *(q_0037CD98 *)&quad.m[3] = *(q_0037CD98 *)&D_0028FF60[i].vertex[m][n + 1];
                quad.uv[0][0] = D_0028FF60[i].uv[m + 1][n].x;
                quad.uv[0][1] = D_0028FF60[i].uv[m + 1][n].y;
                quad.uv[1][0] = D_0028FF60[i].uv[m][n].x;
                quad.uv[1][1] = D_0028FF60[i].uv[m][n].y;
                quad.uv[2][0] = D_0028FF60[i].uv[m + 1][n + 1].x;
                quad.uv[2][1] = D_0028FF60[i].uv[m + 1][n + 1].y;
                quad.uv[3][0] = D_0028FF60[i].uv[m][n + 1].x;
                quad.uv[3][1] = D_0028FF60[i].uv[m][n + 1].y;
                func_003D2DA0(&quad, 0, 0);
            }
        }
    }
}
/* localdecomp:end func_L08_0037D450 */
