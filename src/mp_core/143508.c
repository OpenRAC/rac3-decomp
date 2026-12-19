#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00143508();
/* --- end of declarations from other files --- */

/* localdecomp:start func_00143508 */
typedef struct { u8 pad[0x28]; s32 x28; } C_135E88;
typedef struct { u8 pad[0x1C8]; C_135E88 *a0; C_135E88 *b0; u8 p1[8]; C_135E88 *a1; C_135E88 *b1; u8 p2[8]; C_135E88 *a2; C_135E88 *b2; } T_135E88;
typedef struct { u8 pad[0x40]; T_135E88 *x40; } S_135E88;
s32 func_00143508(S_135E88 *p) {
    T_135E88 *q = p->x40;
    if (q->a0 != 0) q->a0->x28 = 0;
    if (q->a1 != 0) q->a1->x28 = 0;
    if (q->a2 != 0) q->a2->x28 = 0;
    if (q->b0 != 0) q->b0->x28 = 0;
    if (q->b1 != 0) q->b1->x28 = 0;
    if (q->b2 != 0) q->b2->x28 = 0;
    return 1;
}
/* localdecomp:end func_00143508 */
