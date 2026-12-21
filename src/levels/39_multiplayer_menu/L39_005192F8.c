#include "common.h"

/* localdecomp:start func_L39_005192F8 */
/*
 * net_errno_ptr: Returns the address of the calling thread's errno word (context +0xC), or the
 * shared one (D_L39_0046F55C) when it has no context. This is the socket layer's __errno().
 */
extern s32 func_L39_005190E8(s32);
extern void func_L39_005190C8(void);
extern s32 D_L39_0046F55C[];
s32 *func_L39_005192F8(void) {
    s32 ctx = func_L39_005190E8(1);
    if (ctx == 0) {
        return D_L39_0046F55C;
    }
    func_L39_005190C8();
    return (s32 *)(ctx + 0xC);
}
/* localdecomp:end func_L39_005192F8 */

/* localdecomp:start func_L39_00519340 */
/*
 * net_h_errno_ptr: Returns the address of the calling thread's resolver error word (context
 * +0x10, the h_errno of gethostbyname), or the shared one (D_L39_0046F560).
 */
extern s32 func_L39_005190E8(s32);
extern void func_L39_005190C8(void);
extern s32 D_L39_0046F560[];
s32 *func_L39_00519340(void) {
    s32 ctx = func_L39_005190E8(1);
    if (ctx == 0) {
        return D_L39_0046F560;
    }
    func_L39_005190C8();
    return (s32 *)(ctx + 0x10);
}
/* localdecomp:end func_L39_00519340 */
