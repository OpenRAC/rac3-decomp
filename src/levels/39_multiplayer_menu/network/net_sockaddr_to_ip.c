#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_005193C0 */
/*
 * Clears 16 bytes at arg0 and stores the host-order value of the address at arg1[0], byte swapped
 * by htonl (`byte_swap_u32`), at arg0[1].
 */
extern void mp_memset(void *, s32, s32);
extern s32 byte_swap_u32(s32);
/* Clears the 16 bytes at out and stores the word at in[0], byte swapped by htonl
   (`byte_swap_u32`), in out[1]. */
void net_sockaddr_to_ip(s32 *out, s32 *in) {
    mp_memset(out, 0, 0x10);
    out[1] = byte_swap_u32(in[0]);
}
/* localdecomp:end func_L39_005193C0 */

/* localdecomp:start func_L39_00519408 */
typedef struct NetSockAddr {
    /* 0x00 */ char _p0[4];
    /* 0x04 */ s32 addr;
} NetSockAddr;
/* Stores the byte swapped (htonl, `byte_swap_u32`) address of the sockaddr sa in *out. */
void net_ip_from_sockaddr(s32 *out, NetSockAddr *sa) {
    *out = byte_swap_u32(sa->addr);
}
/* localdecomp:end func_L39_00519408 */
