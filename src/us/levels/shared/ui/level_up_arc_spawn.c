#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00319258 (src/levels/shared/L01_00314158.c). */
#include "common.h"
typedef int u128_t __attribute__((mode(TI)));
#include "vu0.h"
#include "vu0.h"
extern f32 rand_range_signed(f32, f32);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern void level_up_arc_spawn(void *, void *, s32);
#include "vu0.h"
#include "vu0.h"
extern f32 rand_range_signed(f32, f32);
#include "vu0.h"

/* localdecomp:start func_L01_00318E00 */
#include "vu0.h"
typedef struct {
    u128_t q0, q10, q20, q30, q40;
    f32 f50, f54, f58, f5C, f60, f64, f68, f6C, f70, f74, f78, f7C, f80, f84, f88, f8C, f90, f94;
    s32 s98, s9C, sA0, sA4, sA8;
    u8 padAC[4];
} P_00319258;
extern P_00319258 D_L01_00273C00[];
extern u128_t hero_pickup_point_us;
extern f32 func_0037E250(f32 a, f32 b);
extern f32 rand_range_signed(f32 a, f32 b);
void level_up_arc_spawn(void *a, void *bb, s32 c) {
    s32 i;
    P_00319258 *tbl = D_L01_00273C00;
    u128_t *src = &hero_pickup_point_us;
    u128_t *b = bb;
    for (i = 0; i < 6; i++) {
        P_00319258 *p = &tbl[i];
        if (p->s9C == 0) {
            p->s9C = (s32)a;
            p->q20 = *src;
            p->q40 = *b;
            p->f50 = func_0037E250(-3.14159274101f, 3.14159274101f);
            p->f54 = func_0037E250(-3.14159274101f, 3.14159274101f);
            p->f58 = func_0037E250(-3.14159274101f, 3.14159274101f);
            p->f74 = func_0037E250(-3.14159274101f, 3.14159274101f);
            p->f78 = func_0037E250(-3.14159274101f, 3.14159274101f);
            p->f7C = func_0037E250(-3.14159274101f, 3.14159274101f);
            p->f5C = rand_range_signed(0.001f, 0.005f);
            p->f60 = rand_range_signed(0.001f, 0.005f);
            p->f64 = rand_range_signed(0.001f, 0.005f);
            p->f80 = rand_range_signed(0.001f, 0.005f);
            p->f84 = rand_range_signed(0.001f, 0.005f);
            p->f88 = rand_range_signed(0.001f, 0.005f);
            p->f68 = func_0037E250(3.25f, 4.75f);
            p->f6C = func_0037E250(3.25f, 4.75f);
            p->f70 = func_0037E250(3.25f, 4.75f);
            p->f8C = func_0037E250(3.25f, 4.75f);
            p->f90 = func_0037E250(3.25f, 4.75f);
            p->f94 = func_0037E250(3.25f, 4.75f);
            p->sA0 = c;
            p->s98 = 20;
            qzero(&p->q0);
            p->sA4 = c;
            qzero(&p->q10);
            p->sA8 = 0;
            break;
        }
    }
}
/* localdecomp:end func_L01_00318E00 */
