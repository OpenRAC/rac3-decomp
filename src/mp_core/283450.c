#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00283450 */
extern s32 D_00240430[];
extern s32 D_00240434[];
extern s32 D_00240438[];
extern s32 D_0024043C[];
extern s32 D_00240440[];
extern s32 D_00240444[];
extern s32 D_00240408[];
void func_00283450(void) {
    *(unsigned long *)((u8 *)D_00240408[0] + 0x18) = (long)D_00240430[0] | ((long)D_00240434[0] << 12) | ((long)D_00240438[0] << 23) | ((long)D_0024043C[0] << 27) | ((long)D_00240440[0] << 32) | ((long)D_00240444[0] << 44);
}
/* localdecomp:end func_00283450 */
