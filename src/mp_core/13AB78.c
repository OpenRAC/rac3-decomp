#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013AB78 */
extern s32 D_001A1800[];
/* libdma: sceDmaReset; 2.9-ee-991111 */
typedef struct { u8 b[0x14]; } E_12D678;

extern void func_0013AB18(void *, s32);
extern s32 func_0013AC58_0013AB78(void *);

extern s32 D_001B60D8[];

s32 func_0013AB78(s32 mode) {
    E_12D678 env;
    s32 old;
    s32 i;

    old = *(volatile u32 *)0x1000E000 & 1;
    for (i = 0; i < 10; i++) {
        if (D_001B60D8[i] != 0) {
            u32 *c = (u32 *)D_001A1800[i];
            c[0x00 / 4] = 0;
            c[0x30 / 4] = 0;
            c[0x10 / 4] = 0;
            c[0x50 / 4] = 0;
            c[0x40 / 4] = 0;
            c[0x80 / 4] = 0;
        }
    }
    *(volatile u32 *)0x1000E010 = 0xFF1F;
    *(u32 *)0x1000E010 &= 0xFF1F0000;
    func_0013AB18(&env, 0x14);
    func_0013AC58_0013AB78(&env);
    if (mode == 1) {
        *(volatile u32 *)0x1000E000 |= 1;
    }
    return old;
}
/* localdecomp:end func_0013AB78 */

/* localdecomp:start func_0013AC58 */
typedef struct {
    u8 sts;
    u8 std;
    u8 mfd;
    u8 rcyc;
    u16 express;
    u16 notify;
    u16 sqwc;
    u16 tqwc;
    void *rbadr;
    u32 rbmsk;
} Env_12D758;

extern u8 D_001B6100[];
extern u8 D_001B6110[];
extern u8 D_001B6120[];
extern Env_12D758 D_001CB058;

s32 func_0013AC58(Env_12D758 *env)
{
    u32 ctrl;
    u32 pcr;
    u32 sqwc;
    u32 rbor;
    u32 rbsr;

    ctrl = *(volatile u32 *)0x1000E000;
    pcr = *(volatile u32 *)0x1000E020;
    sqwc = *(volatile u32 *)0x1000E030;
    rbor = *(volatile u32 *)0x1000E050;
    rbsr = *(volatile u32 *)0x1000E040;
    if (env->sts >= 10) {
        return -1;
    }
    if (env->std >= 10) {
        return -2;
    }
    if (env->mfd >= 10) {
        return -3;
    }
    if (env->rcyc >= 7) {
        return -4;
    }
    ctrl = (ctrl & ~0x30) | (D_001B6100[env->sts] << 4);
    ctrl = (ctrl & ~0xC0) | (D_001B6110[env->std] << 6);
    ctrl = (ctrl & ~0xC) | (D_001B6120[env->mfd] << 2);
    if (env->rcyc != 0) {
        ctrl |= 2;
        ctrl = (ctrl & ~0x300) | ((env->rcyc - 1) << 8);
    } else {
        ctrl &= ~2;
    }
    pcr = (env->express << 16) | env->notify;
    sqwc = (env->tqwc << 16) | env->sqwc;
    rbor = (u32)env->rbadr;
    rbsr = env->rbmsk;
    *(volatile u32 *)0x1000E000 = ctrl;
    *(volatile u32 *)0x1000E020 = pcr;
    *(volatile u32 *)0x1000E030 = sqwc;
    *(volatile u32 *)0x1000E050 = rbor;
    *(volatile u32 *)0x1000E040 = rbsr;
    D_001CB058 = *env;
    return 0;
}
/* localdecomp:end func_0013AC58 */
