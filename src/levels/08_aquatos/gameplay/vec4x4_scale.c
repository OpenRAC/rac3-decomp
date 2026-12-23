#include "common.h"

typedef struct {
    char pad_000[0x140];
    float x_140;
    float y_144;
    float z_148;
} AimVector_0038F660;

/* localdecomp:start func_L08_0038F5F8 */
extern void func_0038CE20(f32 *, f32 *, f32);
/* Scales the four vectors of a 4x4 block by s, in place. */
void func_L08_0038F5F8(f32 *rows, f32 scale) {
    func_0038CE20(rows, rows, scale);
    func_0038CE20(rows + 4, rows + 4, scale);
    func_0038CE20(rows + 8, rows + 8, scale);
    func_0038CE20(rows + 12, rows + 12, scale);
}
/* localdecomp:end func_L08_0038F5F8 */

/* localdecomp:start func_L08_0038F660 */
#include "vu0.h"

extern AimVector_0038F660 D_L08_001E1B80;
extern void func_L01_0040D198(char *pkt);
extern long func_00389598(char *p);
extern float func_0038D160(float a, float b);
extern float func_0038CF38(void *p, float *v);
extern void func_0038D328(float *matrix, float *quat);
extern void func_0038CF68(float *dst, float *src, float scale);
extern void func_003D2DA0(char *pkt, float *matrix, int mode);
extern void func_L08_0038F5F8(f32 *m, f32 s);

/* Draws a textured quad at a point, turned to face a viewpoint (probably the camera). The color
   is rgb a1 with alpha a2, a3 picks the effect texture, t0 sets the blend mode, fA scales the
   quad, fB is the roll and fC moves it that far towards the viewpoint. */
void func_L08_0038F660(char *pos, int rgb, int alpha, char *texture, int blend_mode,
                       float size, float roll, float pull)
{
    char quad[144];
    float matrix[16];
    float angles[4];
    float offset[4];
    long tex0;
    func_L01_0040D198(quad);
    tex0 = func_00389598(texture);
    *(long *)(quad + 136) = ((long)blend_mode << 2) | 0x8000000040L;
    *(long *)(quad + 128) = 0xFF9000000260L;
    *(int *)(quad + 76) = rgb + (alpha << 24);
    *(int *)(quad + 72) = rgb + (alpha << 24);
    *(int *)(quad + 68) = rgb + (alpha << 24);
    *(int *)(quad + 64) = rgb + (alpha << 24);
    *(long *)(quad + 112) = 0L;
    *(long *)(quad + 120) = tex0;
    angles[3] = 0.0f;
    angles[2] = func_0038D160(D_L08_001E1B80.x_140 - *(float *)(pos + 0),
                           D_L08_001E1B80.y_144 - *(float *)(pos + 4));
    angles[1] = -func_0038D160(func_0038CF38(pos, &D_L08_001E1B80.x_140),
                             D_L08_001E1B80.z_148 - *(float *)(pos + 8));
    angles[0] = roll;
    func_0038D328(matrix, angles);
    vec_sub_ba(offset, &D_L08_001E1B80.x_140, pos);
    func_0038CF68(offset, offset, pull);
    matrix[12] = *(float *)(pos + 0) + offset[0];
    matrix[13] = *(float *)(pos + 4) + offset[1];
    matrix[14] = *(float *)(pos + 8) + offset[2];
    matrix[15] = 1.0f;
    func_L08_0038F5F8((f32 *)quad, size);
    func_003D2DA0(quad, matrix, 0);
}
/* localdecomp:end func_L08_0038F660 */
