#include "common.h"

/* declared by functions of L08_0037CD98.c, which this file was cut from */
extern void func_L01_004450F0(void *, s32, s32);

/* localdecomp:start func_L08_0037CFC0 */
#include "vu0.h"
typedef struct {
    vu0_v4 h[3];
    vu0_v4 vertex[8][8];
    vu0_v4 uv[8][8];
    f32 ripple[8][8];
    f32 phase[8][8];
} E_0037CFC0;
extern E_0037CFC0 D_0028FF60[];
extern f32 func_0038CEA8(void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_00389478(void *, f32 *, f32 *);
extern f32 func_00382538(void);
extern void func_L01_00404808(void *, void *);
extern void func_L08_0037D450(void);

/* Update of two rippling textured sheets at fixed places in the level. The first frame builds an
   8x8 vertex grid for each from three corner points, with screen-based texture coordinates and a
   random ripple phase per vertex; later frames queue the draw callback. */
void func_L08_0037CFC0(u8 *moby) {
    vu0_v4 corners_a[3];
    vu0_v4 corners_b[3];
    vu0_v4 edge_u;
    vu0_v4 edge_v;
    vu0_v4 step_u;
    vu0_v4 step_v;
    f32 length_u;
    f32 length_v;
    f32 fj;
    s32 j;
    s32 k;

    switch (moby[0x20]) {
    case 0:
        func_L01_004450F0(moby, 1, -1);
        *(vu0_q *)&corners_a[0] = 0;
        *(vu0_q *)&corners_a[1] = 0;
        *(vu0_q *)&corners_a[2] = 0;
        corners_a[0].x = 159.95f;
        corners_a[0].y = 194.29f;
        corners_a[0].z = 770.0f;
        corners_a[0].w = 1.0f;
        corners_a[1].x = 173.05f;
        corners_a[1].y = 198.83f;
        corners_a[1].z = 770.0f;
        corners_a[1].w = 1.0f;
        corners_a[2].x = 161.59f;
        corners_a[2].y = 192.0f;
        corners_a[2].z = 761.52f;
        corners_a[2].w = 1.0f;
        moby[0x30] = 0x80;
        *(vu0_q *)&D_0028FF60[0].h[0] = *(vu0_q *)&corners_a[0];
        *(vu0_q *)&D_0028FF60[0].h[1] = *(vu0_q *)&corners_a[1];
        *(vu0_q *)&D_0028FF60[0].h[2] = *(vu0_q *)&corners_a[2];
        *(vu0_q *)&corners_b[0] = 0;
        *(vu0_q *)&corners_b[1] = 0;
        *(vu0_q *)&corners_b[2] = 0;
        corners_b[0].x = 175.02f;
        corners_b[0].y = 198.48f;
        corners_b[0].z = 769.77f;
        corners_b[0].w = 1.0f;
        corners_b[1].x = 188.3f;
        corners_b[1].y = 194.39f;
        corners_b[1].z = 769.89f;
        corners_b[1].w = 1.0f;
        corners_b[2].x = 175.27f;
        corners_b[2].y = 196.06f;
        corners_b[2].z = 761.3f;
        corners_b[2].w = 1.0f;
        *(vu0_q *)&D_0028FF60[1].h[0] = *(vu0_q *)&corners_b[0];
        *(vu0_q *)&D_0028FF60[1].h[1] = *(vu0_q *)&corners_b[1];
        *(vu0_q *)&D_0028FF60[1].h[2] = *(vu0_q *)&corners_b[2];
        {
            /* the original's C++ `for (int i = 0; ...)`: i is created after the setup above */
            s32 i;

            for (i = 0; i < 2; i++) {
                vec_sub_ab(&edge_u, &D_0028FF60[i].h[1], &D_0028FF60[i].h[0]);
                vec_sub_ab(&edge_v, &D_0028FF60[i].h[2], &D_0028FF60[i].h[0]);
                length_u = func_0038CEA8(&edge_u);
                length_v = func_0038CEA8(&edge_v);
                func_0038CF68(&edge_u, &edge_u, length_u / 7.0f);
                func_0038CF68(&edge_v, &edge_v, length_v / 7.0f);
                for (j = 0; j < 8; j++) {
                    fj = j;
                    for (k = 0; k < 8; k++) {
                        func_0038CE20(&step_u, &edge_u, k);
                        vec_add_ba(&D_0028FF60[i].vertex[j][k], &D_0028FF60[i].h[0], &step_u);
                        func_0038CE20(&step_v, &edge_v, fj);
                        vec_add_ab(&D_0028FF60[i].vertex[j][k], &D_0028FF60[i].vertex[j][k], &step_v);
                        func_00389478(&D_0028FF60[i].vertex[j][k], &D_0028FF60[i].uv[j][k].x, &D_0028FF60[i].uv[j][k].y);
                        D_0028FF60[i].phase[j][k] = func_00382538();
                    }
                }
            }
        }
        break;
    case 1:
        func_L01_00404808(func_L08_0037D450, moby);
        break;
    }
}
/* localdecomp:end func_L08_0037CFC0 */
