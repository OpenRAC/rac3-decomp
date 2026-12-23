#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_005192F8 */
/*
 * net_errno_ptr: Returns the address of the calling thread's errno word (context +0xC), or the
 * shared one (`net_shared_errno`) when it has no context. This is the socket layer's __errno().
 */
extern s32 net_context_get(s32);
extern void net_unlock(void);
extern s32 net_shared_errno[];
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
/*
 * net_h_errno_ptr: Returns the address of the calling thread's resolver error word (context
 * +0x10, the h_errno of gethostbyname), or the shared one (`net_shared_h_errno`).
 */
extern s32 net_context_get(s32);
extern void net_unlock(void);
extern s32 net_shared_h_errno[];
s32 *net_h_errno_ptr(void) {
    s32 ctx = net_context_get(1);
    if (ctx == 0) {
        return net_shared_h_errno;
    }
    net_unlock();
    return (s32 *)(ctx + 0x10);
}
/* localdecomp:end func_L39_00519340 */
