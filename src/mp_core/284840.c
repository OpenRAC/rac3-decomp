#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00284840 */
typedef struct { u8 p0[0x14]; s32 a[8]; s32 b[16]; s32 c[1]; } S_0038E798;
typedef struct { u32 w; u32 x; } E_0038E798;
extern S_0038E798 *D_00244420_00284840[];
extern E_0038E798 *D_0024442C_00284840[];
extern E_0038E798 *D_00244430_00284840[];
void func_00284840(s32 n, s32 size) {
    s32 i;
    s32 j;
    s32 end;
    if (D_00244420_00284840[0]->c[n] == 0) {
        size = (size + 0xF) & 0xFFFFFFF0;
        D_00244420_00284840[0]->c[n] = size;
        i = (n != 0) ? D_00244420_00284840[0]->a[n - 1] : 0;
        end = D_00244420_00284840[0]->a[n];
        for (j = i; j < end; j++) {
            D_00244430_00284840[0][j].w &= 0x7FFFFFFF;
            D_00244430_00284840[0][j].w += size;
        }
        i = (n != 0) ? D_00244420_00284840[0]->b[n - 1] : 0;
        end = D_00244420_00284840[0]->b[n];
        for (j = i; j < end; j++) {
            D_0024442C_00284840[0][j].w &= 0x7FFFFFFF;
            D_0024442C_00284840[0][j].w += size;
        }
    }
}
/* localdecomp:end func_00284840 */
