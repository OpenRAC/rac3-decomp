#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00280A60 */
typedef struct { u32 f0; u32 f4; } E_0038E1F8;
typedef struct { s32 n; E_0038E1F8 e[1]; } H_0038E1F8;
extern void *D_00241458_00280A60[2];
extern E_0038E1F8 *D_00241460_00280A60[2];
extern u8 *D_00241468_00280A60[2];
void func_00280A60(s32 i, void *a1, void *table) {
    H_0038E1F8 *p = table;
    s32 n = p->n;
    s32 j;
    D_00241458_00280A60[i] = a1;
    D_00241460_00280A60[i] = p->e;
    D_00241468_00280A60[i] = (u8 *)p + n * 8 + 4;
    for (j = 0; j < n; j++) {
        E_0038E1F8 *e = &D_00241460_00280A60[i][j];
        u8 *q = D_00241468_00280A60[i] + ((e->f0 >> 2) & 0x3FFC);
        if (q != 0 && q[3] != 0) {
            e->f0 &= 0xFFFF000F;
        }
    }
}
/* localdecomp:end func_00280A60 */
