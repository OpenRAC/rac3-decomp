#include "common.h"

/* NTSC-U counterpart of func_L01_00399E80. */
/* localdecomp:start func_L01_003989D8 */
#include "vu0.h"
/* Four strands share their middle points. When a timer expires,
 * build a new curve using the unscaled NTSC-U period. */
extern s16 D_L01_001E20C0[4];
extern s16 D_L01_001E20C8[4];
extern s16 D_L01_001E20D0[4];
extern vu0_v4 D_L01_002A1C70_003989D8[][10];
extern f32 D_L01_001DE128_003989D8;
__asm__(".extern D_L01_001DE128_003989D8, 4");
extern f32 D_L01_001DE12C;
__asm__(".extern D_L01_001DE12C, 4");
extern s32 func_003883C8(void *);
extern f32 func_0037E250(f32, f32);
extern f32 func_L01_00440918(f32, f32);
extern void func_L01_004420D0(void *, void *, void *, void *, void *, f32);

/* the engine's quadword copy (rac2-decomp's qcopy) */
static __inline__ void qcopy_003989D8(void *d, void *s) {
    *(vu0_q *)d = *(vu0_q *)s;
}

void func_L01_003989D8(u8 *obj) {
    extern void func_00388830(void *, void *, f32);
    vu0_v4 p, delta, out, diffs[10];
    u8 *vars = *(u8 **)(obj + 0x68);
    s32 g, i, j, l, n;

    for (g = 0; g < 4; g++) {
        if (func_003883C8(&D_L01_001E20C0[g])) {
            D_L01_001E20C8[g] = 0;
            D_L01_001E20C0[g] = D_L01_001E20D0[g];
            qcopy_003989D8(&p, vars + 0x30);
            p.x += func_0037E250(-0.5f, 0.5f);
            p.y += func_0037E250(-0.5f, 0.5f);
            p.z += func_0037E250(-0.5f, 0.5f);
            vec_sub_ba(&delta, &p, obj + 0x10);
            func_00388830(&delta, &delta, D_L01_001DE128_003989D8);
            vec_add_ab(&delta, &p, &delta);
            for (i = 0; i < 10; i++) {
                f32 t = i * 0.1f;
                if (i == 9)
                    t = 1.0f;
                func_L01_004420D0(&out, obj + 0x10, &p, vars + 0x40, &delta, t);
                qcopy_003989D8(&D_L01_002A1C70_003989D8[g][i], &out);
            }
        } else {
            for (j = 1; j < 10; j++) {
                vec_sub_ab(&diffs[j], &D_L01_002A1C70_003989D8[g][j], &D_L01_002A1C70_003989D8[g][j - 1]);
                diffs[j].x += func_L01_00440918(0.0f, 0.05f);
                diffs[j].y += func_L01_00440918(0.0f, 0.05f);
                diffs[j].z += func_L01_00440918(0.0f, 0.05f);
            }
            qcopy_003989D8(&D_L01_002A1C70_003989D8[g][0], obj + 0x10);
            for (j = 1; j < 10; j++)
                vec_add_ab(&D_L01_002A1C70_003989D8[g][j], &D_L01_002A1C70_003989D8[g][j - 1], &diffs[j]);
        }
        for (l = 2; l < 9; l++) {
            qcopy_003989D8(&p, &D_L01_002A1C70_003989D8[0][l]);
            p.x += func_L01_00440918(0.0f, D_L01_001DE12C);
            p.y += func_L01_00440918(0.0f, D_L01_001DE12C);
            p.z += func_L01_00440918(0.0f, D_L01_001DE12C);
            qcopy_003989D8(&D_L01_002A1C70_003989D8[1][l], &p);
        }
        for (n = 2; n < 9; n++) {
            qcopy_003989D8(&p, &D_L01_002A1C70_003989D8[0][n]);
            p.x += func_L01_00440918(0.0f, D_L01_001DE12C);
            p.y += func_L01_00440918(0.0f, D_L01_001DE12C);
            p.z += func_L01_00440918(0.0f, D_L01_001DE12C);
            qcopy_003989D8(&D_L01_002A1C70_003989D8[2][n], &p);
        }
        for (i = 2; i < 9; i++) {
            qcopy_003989D8(&p, &D_L01_002A1C70_003989D8[0][i]);
            p.x += func_L01_00440918(0.0f, D_L01_001DE12C);
            p.y += func_L01_00440918(0.0f, D_L01_001DE12C);
            p.z += func_L01_00440918(0.0f, D_L01_001DE12C);
            qcopy_003989D8(&D_L01_002A1C70_003989D8[3][i], &p);
        }
    }
}
/* localdecomp:end func_L01_003989D8 */
