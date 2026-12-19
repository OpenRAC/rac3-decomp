#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013F3B0 */
typedef struct {
    s32 x;
    s32 y;
} Mv_131D30;

extern s32 func_0013FF08_0013F3B0();
extern void func_0013EF88();

void func_0013F3B0(void *p, Mv_131D30 *mv, s32 a6, s32 *a5, s32 idx, s32 fwd, s32 bwd, s32 rx, s32 ry, s32 isB, s32 dual)
{
    if (fwd == 1) {
        if (bwd == 0 && isB == 0) {
            s32 v = func_0013FF08_0013F3B0(p, 1);
            a5[idx] = v;
            a5[idx + 2] = v;
        }
        func_0013EF88(p, &mv[idx], a6, rx, ry, isB, dual, 0);
        mv[idx + 2].x = mv[idx].x;
        mv[idx + 2].y = mv[idx].y;
    } else {
        a5[idx] = func_0013FF08_0013F3B0(p, 1);
        func_0013EF88(p, &mv[idx], a6, rx, ry, isB, dual, 0);
        a5[idx + 2] = func_0013FF08_0013F3B0(p, 1);
        func_0013EF88(p, &mv[idx + 2], a6, rx, ry, isB, dual, 0);
    }
}
/* localdecomp:end func_0013F3B0 */
