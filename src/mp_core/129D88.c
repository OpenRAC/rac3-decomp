#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00129D88 */
typedef struct B_122780 {
    s32 x0, x4, x8, xC, x10, x14, x18, x1C; void *x20; s32 x24, x28, x2C, x30, x34, x38;
    struct B_122780 *x3C;
    struct Q_122780 *x40;
} B_122780;
typedef struct Q_122780 { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; } Q_122780;
typedef struct { s32 x0, x4, x8, xC, x10; void *x14; s32 x18, x1C, x20, x24, x28, x2C, x30; B_122780 *x34; } A_122780;
extern void func_00127068(s32);
void func_00129D88(A_122780 *a) {
    B_122780 *b = a->x34;
    Q_122780 *q = b->x40;
    if (q->fC == 0) {
        q->fC = (s32)b;
    } else {
        ((B_122780 *)q->f10)->x3C = b;
    }
    q->f10 = (s32)b;
    b->x20 = a->x14;
    b->x1C = a->x1C;
    b->x24 = a->x20;
    b->xC = a->x24;
    b->x28 = a->x28;
    b->x2C = a->x2C;
    b->x30 = a->x30;
    b->x34 = a->x10;
    if (q->f0 >= 0 && q->f4 == 0) {
        func_00127068(q->f0);
    }
}
/* localdecomp:end func_00129D88 */
