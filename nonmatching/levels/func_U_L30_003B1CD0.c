/* Unlinked NTSC-U native draft: the counterpart of func_L30_003B3A30 (src/levels/shared/L30_003B3358.c), whose
 * particles live r frames instead of PAL's (r * 5 + 2) / 6. 5 differences (tools/check.py --version us --native,
 * that file's flags, -mvu0-use-vf0-vf2 -O2 -G8 -fopt-stack -mno-check-zero-division @ps2as): $vf1 and $vf2 are
 * swapped in the first VU0 add, where retail loads a into $vf2 and the moby's position into $vf1.
 *
 * PAL's C with only the life count changed gives 91: without the division by 6 the loop is small enough for gcc's
 * loop pass to hoist 1.3f into $f21, where PAL and NTSC-U load it in the loop. Writing the first add as separate
 * statements, as here, keeps 1.3f in the loop; PAL's single block with $vf1/$vf2 written in does not. The data
 * names carry this function's address, because PAL's C in that file uses D_L30_001DED34-3C for other globals.
 * Tried without change to the swap: every declaration order of the vu0_q locals, the moby load first, the store
 * of c after the add, a separate result, a matched ("0") input, both loads in one asm (10), and vec_add_ab or
 * vec_add_ba for the second add (7); vec_copy then vec_add_ab reloads c (66). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L30_003B1CD0 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_003B1CD0;

extern u8 *D_L30_0021F098[];
extern void fe_func_00382580(void *, f32, f32);
extern s32 D_L30_001DED34_003B1CD0;
__asm__(".extern D_L30_001DED34_003B1CD0, 4");
extern s32 D_L30_001DED38_003B1CD0;
__asm__(".extern D_L30_001DED38_003B1CD0, 4");
extern f32 D_L30_001DED3C_003B1CD0;
__asm__(".extern D_L30_001DED3C_003B1CD0, 4");
extern f32 D_L30_001DED40_003B1CD0;
__asm__(".extern D_L30_001DED40_003B1CD0, 4");
extern f32 D_L30_001DED44_003B1CD0;
__asm__(".extern D_L30_001DED44_003B1CD0, 4");
extern s32 fe_func_00382498(s32, s32);
extern f32 fe_func_0038CEA8(void *);
extern void fe_func_0038CF68(void *, void *, f32);
extern u8 *func_L01_0046D570(u8 *position, s32 life, s32 colour, s32 a3, s32 spin, void *velocity, s32 t2,
                             s32 t3, s16 arg8, s32 arg9, f32 size, f32 start_size);

void func_L30_003B1CD0(u8 *moby, s32 n) {
    V_003B1CD0 a;
    V_003B1CD0 b;
    V_003B1CD0 d;
    V_003B1CD0 c;
    vu0_q qa, qb, qc, qr;
    u8 *p;
    s32 r;
    s32 i;

    for (i = 0; i < n; i++) {
        r = fe_func_00382498(D_L30_001DED34_003B1CD0 - 5, D_L30_001DED34_003B1CD0);
        fe_func_00382580(&a, D_L30_001DED3C_003B1CD0 * 0.7f, D_L30_001DED3C_003B1CD0);
        a.y = -fabs_asm(a.y);
        fe_func_00382580(&b, D_L30_001DED40_003B1CD0 * 0.7f, D_L30_001DED40_003B1CD0);
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(a));
        __asm__("lqc2 %0, %1" : "=j"(qc) : "m"(*(vu0_v4 *)(moby + 0x10)));
        __asm__("sqc2 %1, %0" : "=m"(c) : "j"(qc));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qc));
        __asm__("sqc2 %1, %0" : "=m"(a) : "j"(qa));
        __asm__("lqc2 %0, %2\n\tlqc2 %1, %3" : "=j"(qb), "=j"(qc) : "m"(b), "m"(c));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qb), "j"(qc));
        __asm__("sqc2 %1, %0" : "=m"(b) : "j"(qr));
        vec_sub_ab(&d, &b, &a);
        fe_func_0038CF68(&d, &d, fe_func_0038CEA8(&d) / (f32)r * 1.3f);
        p = func_L01_0046D570((u8 *)&a, r, D_L30_001DED38_003B1CD0, 0, 1, &d, 0, 0, 6, 0,
                              D_L30_001DED44_003B1CD0 * 0.25f, D_L30_001DED44_003B1CD0);
        if (p != 0) {
            p[2] = D_L30_0021F098[0x5C][1];
        }
    }
}
/* localdecomp:end func_L30_003B1CD0 */
