#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void rt_close_platform_socket(s32);
/* --- end of declarations from other files --- */

extern s32 rt_network_started;
extern u8 rt_network_rpc_client[];
extern u8 rt_network_rpc_packet[];
extern s32 net_queue_socket_close(void *, void *, s32, u32);

/* localdecomp:start rt_close_platform_socket */
/* rt_close_platform_socket: Queue a close for a nonnegative platform handle while the network
 * is running. */
void rt_close_platform_socket(s32 handle) {
    if (rt_network_started && handle >= 0) {
        net_queue_socket_close(rt_network_rpc_client, rt_network_rpc_packet, handle, 500);
    }
}
/* localdecomp:end rt_close_platform_socket */
