#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L30_0034C540 */
typedef struct {
    /* 0x00 */ f32 x, z;
} EffectQuadPointXz;
typedef struct {
    vu0_v4 v[4];
    u8 unk_40[0x50 - 0x40];
    EffectQuadPointXz p[4];
} EffectQuadCorners;
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);

/* Fills the four corners of a w by h rectangle in the x-z plane, centered on a point and rotated
   by an angle. With flat set it writes the 2D x-z pairs, otherwise the four full positions. */
void fx_quad_set_corners_xz(EffectQuadCorners *quad, vu0_v4 *center, s32 flat, f32 width, f32 height, f32 angle) {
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
            quad->p[i].x = center->x + dx * fast_cos(angle) - dz * fast_sin(angle);
            quad->p[i].z = center->z + dx * fast_sin(angle) + dz * fast_cos(angle);
        }
    } else {
        for (i = 0; i < 4; i++) {
            quad->v[i] = *center;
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
            quad->v[i].x += dx * fast_cos(angle) - dz * fast_sin(angle);
            quad->v[i].z += dx * fast_sin(angle) + dz * fast_cos(angle);
        }
    }
}
/* localdecomp:end func_L30_0034C540 */
