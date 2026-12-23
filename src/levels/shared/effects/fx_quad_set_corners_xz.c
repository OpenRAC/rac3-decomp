#include "common.h"

/* localdecomp:start func_L30_0034C540 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0034C540;
typedef struct { f32 x, z; } V2_0034C540;
typedef struct {
    V4_0034C540 v[4];
    u8 p40[0x50 - 0x40];
    V2_0034C540 p[4];
} R_0034C540;
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);

/* Fills the four corners of a w by h rectangle in the x-z plane, centered on a point and rotated
   by an angle. With flat set it writes the 2D x-z pairs, otherwise the four full positions. */
void func_L30_0034C540(R_0034C540 *quad, V4_0034C540 *center, s32 flat, f32 width, f32 height, f32 angle) {
    s32 i;
    f32 dx;
    f32 dz;

    if (flat) {
        for (i = 0; i < 4; i++) {
            if (i != 1 && i != 3) {
                dx = -width * 0.5f;
            } else {
                dx = width * 0.5f;
            }
            if (i != 2 && i != 3) {
                dz = -height * 0.5f;
            } else {
                dz = height * 0.5f;
            }
            quad->p[i].x = center->x + dx * func_0038D098(angle) - dz * func_0038D0B0(angle);
            quad->p[i].z = center->z + dx * func_0038D0B0(angle) + dz * func_0038D098(angle);
        }
    } else {
        for (i = 0; i < 4; i++) {
            *(u128_t *)&quad->v[i] = *(u128_t *)center;
            if (i != 1 && i != 3) {
                dx = -width * 0.5f;
            } else {
                dx = width * 0.5f;
            }
            if (i != 2 && i != 3) {
                dz = -height * 0.5f;
            } else {
                dz = height * 0.5f;
            }
            quad->v[i].x += dx * func_0038D098(angle) - dz * func_0038D0B0(angle);
            quad->v[i].z += dx * func_0038D0B0(angle) + dz * func_0038D098(angle);
        }
    }
}
/* localdecomp:end func_L30_0034C540 */
