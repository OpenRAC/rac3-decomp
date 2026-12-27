#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_005192F8 */
extern s32 net_context_get(s32);
extern void net_unlock(void);
extern s32 net_shared_errno[];
/*
 * Returns the address of the network error of this thread, or of the shared one. This is the
 * socket layer's __errno().
 */
s32 *net_errno_ptr(void) {
    s32 ctx = net_context_get(1);
    if (ctx == 0) {
        return net_shared_errno;
    }
    net_unlock();
    return (s32 *)(ctx + 0xC);
}
/* localdecomp:end func_L39_005192F8 */

/* localdecomp:start func_L39_00519340 */
extern s32 net_shared_h_errno[];
/* Returns the address of the host lookup error of this thread, or of the shared one. */
s32 *net_h_errno_ptr(void) {
    s32 ctx = net_context_get(1);
    if (ctx == 0) {
        return net_shared_h_errno;
    }
    net_unlock();
    return (s32 *)(ctx + 0x10);
}
/* localdecomp:end func_L39_00519340 */
