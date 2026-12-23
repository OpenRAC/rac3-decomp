#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00335D60 (src/levels/shared/L01_003355B8.c). */
#include "common.h"


/* localdecomp:start func_L01_00335720 */
s32 order_update_action_cycle(u8 *a, u8 *b, u8 *c, u8 *d, u8 *cfg, u8 *vt) {
    extern s32 func_00388398(u8 *);
    extern s32 func_0037E208(s32,s32);
    if (a[0xbc] == 0) {
        if (*(void (**)(u8 *,s32,s32))(vt+0x5c))
            (*(void (**)(u8 *,s32,s32))(vt+0x5c))(c,1,10);
        if (b[0x5d]) {
            a[0xbc]=1;
            *(s32 *)(b+0x60)=func_0037E208(120,240);
        }
    } else if (a[0xbc]==1) {
        if (*(void (**)(u8 *,s32,s32))(vt+0x60))
            (*(void (**)(u8 *,s32,s32))(vt+0x60))(c,0,3);
        if ((cfg[0x16]!=2 && func_00388398(b+0x60)) ||
            (((s8 *)b)[0x5c]!=-1 && func_00388398(b+0x7c))) a[0xbc]=2;
    } else if (a[0xbc]==2) {
        if (*(void (**)(u8 *,s32,s32))(vt+0x64))
            (*(void (**)(u8 *,s32,s32))(vt+0x64))(c,1,3);
        if (b[0x5d]) {
            a[0xbc]=3;
            *(s32 *)(b+0x60)=func_0037E208(60,150);
        }
    } else if (a[0xbc]==3) {
        if (*(void (**)(u8 *,s32,s32))(vt+0x68))
            (*(void (**)(u8 *,s32,s32))(vt+0x68))(c,1,3);
        if (func_00388398(b+0x60) && b[0x5d]) a[0xbc]=0;
    }
    return 0;
}
/* localdecomp:end func_L01_00335720 */
