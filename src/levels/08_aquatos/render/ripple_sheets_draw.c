#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"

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
} RippleSheetQuad;
extern E_0037D450 ripple_sheets[];
extern f32 ripple_sheets_uv_amplitude;
__asm__(".extern D_001DDA80, 4");
extern void world_to_screen_uv(void *, f32 *, f32 *);
extern f32 rand_range(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_sin(f32);
extern long fx_tex0(s32);
extern void fx_quad_draw(void *, void *, s32);

/* Draw callback for the two rippling sheets: advances each vertex's phase by a random step of up
   to 4 degrees, offsets its screen-based texture coordinate by the ripple, then draws each grid
   as 7x7 quads. */
void ripple_sheets_draw(void) {
    RippleSheetQuad quad;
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
                world_to_screen_uv(&ripple_sheets[i].vertex[j][k], &ripple_sheets[i].uv[j][k].x, &ripple_sheets[i].uv[j][k].y);
                ripple_sheets[i].ripple[j][k] = fast_sin(ripple_sheets[i].phase[j][k] = angle_add(ripple_sheets[i].phase[j][k], rand_range(0.0f, 4.0f) * 0.017453292f)) * 0.5f + 0.5f;
                amplitude = ripple_sheets_uv_amplitude;
                ripple_sheets[i].uv[j][k].x += amplitude + (-amplitude - amplitude) * ripple_sheets[i].ripple[j][k];
                ripple_sheets[i].uv[j][k].y += -amplitude + (amplitude + amplitude) * ripple_sheets[i].ripple[j][k];
            }
        }
        quad.x78 = fx_tex0(-1);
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
                *(q_0037CD98 *)&quad.m[0] = *(q_0037CD98 *)&ripple_sheets[i].vertex[m + 1][n];
                *(q_0037CD98 *)&quad.m[1] = *(q_0037CD98 *)&ripple_sheets[i].vertex[m][n];
                *(q_0037CD98 *)&quad.m[2] = *(q_0037CD98 *)&ripple_sheets[i].vertex[m + 1][n + 1];
                *(q_0037CD98 *)&quad.m[3] = *(q_0037CD98 *)&ripple_sheets[i].vertex[m][n + 1];
                quad.uv[0][0] = ripple_sheets[i].uv[m + 1][n].x;
                quad.uv[0][1] = ripple_sheets[i].uv[m + 1][n].y;
                quad.uv[1][0] = ripple_sheets[i].uv[m][n].x;
                quad.uv[1][1] = ripple_sheets[i].uv[m][n].y;
                quad.uv[2][0] = ripple_sheets[i].uv[m + 1][n + 1].x;
                quad.uv[2][1] = ripple_sheets[i].uv[m + 1][n + 1].y;
                quad.uv[3][0] = ripple_sheets[i].uv[m][n + 1].x;
                quad.uv[3][1] = ripple_sheets[i].uv[m][n + 1].y;
                fx_quad_draw(&quad, 0, 0);
            }
        }
    }
}
/* localdecomp:end func_L08_0037D450 */
