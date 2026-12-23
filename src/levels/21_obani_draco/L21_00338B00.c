#include "common.h"

/* declared by functions of L21_00336EF0.c, which this file was cut from */
extern s32 func_L01_0043B568(s32, s32, s32);

/* localdecomp:start func_L21_00338B00 */
extern s32 func_L01_0043B568(s32, s32, s32);
extern u8 *D_L21_001DED9C_00338B00;
extern s32 D_L21_001DEDD8;
extern u16 *D_L21_0021B860[];
/* For every helper in status 3 whose ready check passes, calls its first function with 0
   (probably telling it to attack). */
void func_L21_00338B00(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *helper_funcs = (u8 *)func_L01_0043B568(0x1C18, 0, 0x44);
    u16 *member_ref;
    s32 k;
    u8 *helper;

    if (helper_funcs == 0)
        return;
    member_ref = D_L21_0021B860[*(s32 *)(pvars + 0x28)];
    while (1) {
        k = *(s32 *)(pvars + 0x28);
        if ((k & 0xFF) == 0xFF) break;
        if (D_L21_001DEDD8 < k) break;
        if (member_ref == 0) break;
        if (!((s16)member_ref[-1] >= 0 || member_ref == D_L21_0021B860[k])) break;
        helper = D_L21_001DED9C_00338B00 + ((*member_ref & 0x7FFF) << 8);
        if (helper == 0) break;
        if (((s32 (*)(u8 *))(*(void **)(helper_funcs + 0x1C)))(helper) == 3)
            if (((s32 (*)(u8 *))(*(void **)(helper_funcs + 0x40)))(helper) != 0)
                ((void (*)(u8 *, s32))(*(void **)(helper_funcs + 0x0)))(helper, 0);
        member_ref++;
    }
}
/* localdecomp:end func_L21_00338B00 */

/* localdecomp:start func_L21_00338C20 */
extern s32 func_L01_0043B568(s32, s32, s32);
extern s32 D_L21_001DED9C;

/* Reports through `out` that both busy flags (0x7B, 0x7E) are clear. */
static __inline__ void check_00338C20(u8 *p, s32 *out) {
    if (p[0x7B] == 0) {
        if (p[0x7E] == 0) {
            *out = 1;
        }
    }
}

/* Returns 1 when no helpers are left to deal with: none are out (or one is and the boss holds a
   position) and none are waiting. */
s32 func_L21_00338C20(void *moby) {
    u8 *pvars;
    s32 boss;
    u8 *boss_funcs;
    s32 result;

    pvars = *(u8 **)((u8 *)moby + 0x68);
    boss = D_L21_001DED9C + (*(s32 *)(pvars + 0x24) << 8);
    result = 0;
    boss_funcs = (u8 *)func_L01_0043B568(0x1BC5, 0, 0x44);
    if (pvars[0x7A] == 0 || (pvars[0x7A] == 1 && ((s32 (*)(s32))(*(void **)(boss_funcs + 0x2C)))(boss) != -1)) {
        check_00338C20(pvars, &result);
    }
    return result;
}
/* localdecomp:end func_L21_00338C20 */
