#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00293110 */
typedef struct { u16 pad; u16 flags; } Q_3C8E70;
typedef struct { u8 pad[6]; s16 n; u8 pad2[0x18]; Q_3C8E70 *arr[1]; } P_3C8E70;
extern P_3C8E70 *D_00244560[];
extern void func_00293318_00293110(Q_3C8E70 *);
extern void func_00293170_00293110(Q_3C8E70 *);
void func_00293110(s32 i) {
    P_3C8E70 *p = D_00244560[0];
    if (i < p->n) {
        Q_3C8E70 *q = p->arr[i];
        if (q->flags & 1) func_00293318_00293110(q);
        else func_00293170_00293110(q);
    }
}
/* localdecomp:end func_00293110 */
