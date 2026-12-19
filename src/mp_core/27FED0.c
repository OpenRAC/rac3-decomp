#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0027FED0 */
extern s32 D_00240310_0027FED0;
extern s32 D_00240314_0027FED0;
void func_0027FED0(int i0, int i1, int i2, int i3, int tag, s32 *x)
{
    unsigned long v[4];
    v[0] = (((i0 << 4) + D_00240310_0027FED0) - 8)
         | ((long)(((i1 << 4) + D_00240314_0027FED0) - 8) << 16)
         | ((long)tag << 32);
    v[1] = (((i2 << 4) + D_00240310_0027FED0) - 8)
         | ((long)(((i1 << 4) + D_00240314_0027FED0) - 8) << 16)
         | ((long)tag << 32);
    v[2] = (((i0 << 4) + D_00240310_0027FED0) - 8)
         | ((long)(((i3 << 4) + D_00240314_0027FED0) - 8) << 16)
         | ((long)tag << 32);
    v[3] = (((i2 << 4) + D_00240310_0027FED0) - 8)
         | ((long)(((i3 << 4) + D_00240314_0027FED0) - 8) << 16)
         | ((long)tag << 32);
    func_0027FE08((long *)v, x);
}
/* localdecomp:end func_0027FED0 */
