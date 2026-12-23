#include "common.h"

/* localdecomp:start func_L39_005193C0 */
/*
 * net_sockaddr_to_ip: Clears 16 bytes at arg0 and stores the host-order value of the address at
 * arg1[0], byte swapped by htonl (func_L39_00518A38), at arg0[1].
 */
extern void func_0011D534(void *, s32, s32);
extern s32 func_L39_00518A38(s32);
/* Clears the 16 bytes at out and stores the word at in[0], byte swapped by htonl
   (func_L39_00518A38), in out[1]. */
void func_L39_005193C0(s32 *out, s32 *in) {
    func_0011D534(out, 0, 0x10);
    out[1] = func_L39_00518A38(in[0]);
}
/* localdecomp:end func_L39_005193C0 */

/* localdecomp:start func_L39_00519408 */
/*
 * net_ip_from_sockaddr: Stores the byte swapped (htonl, func_L39_00518A38) address found at +4
 * of arg1, a sockaddr, in *arg0.
 */
typedef struct S_00519408 { char _p0[4]; s32 addr; } S_00519408;
extern s32 func_L39_00518A38(s32);
/* Stores the byte swapped (htonl, func_L39_00518A38) address of the sockaddr sa in *out. */
void func_L39_00519408(s32 *out, S_00519408 *sa) {
    *out = func_L39_00518A38(sa->addr);
}
/* localdecomp:end func_L39_00519408 */
