#include "structs/mp_dme_item.h"
#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 rt_start_network(void);
extern void rt_stop_network(void);
extern s32 rt_poll_network(void);
/* --- end of declarations from other files --- */

extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start rt_pack_ipv4 */
/* rt_pack_ipv4: Clear the address record and store the IPv4 address with the high byte first. */
void rt_pack_ipv4(AddressRecord *record, u32 address) {
    func_0011D534(record, 0, sizeof(*record));
    record->type = 0;
    record->address[0] = address >> 24;
    record->address[1] = address >> 16;
    record->address[2] = address >> 8;
    record->address[3] = address;
}
/* localdecomp:end rt_pack_ipv4 */

/* localdecomp:start rt_unpack_ipv4 */
/* rt_unpack_ipv4: Return the IPv4 word assembled from bytes four through seven of a platform
 * address record. */
u32 rt_unpack_ipv4(const u8 *record) {
    return ((((((u32)record[4] << 8) + record[5]) << 8) + record[6]) << 8) + record[7];
}
/* localdecomp:end rt_unpack_ipv4 */

extern s32 rt_network_started;
extern s32 rt_local_ipv4;
extern s32 rt_interface_ipv4;
extern s32 rt_interface_id;
extern u8 rt_network_rpc_client[];
extern u8 rt_network_rpc_packet[];
extern void ring_rpc_initialize(s32);
extern void net_rpc_bind(void *, s32, s32, s32);
extern s32 net_rpc_start(void *, s32 *);
extern void net_connect_rings(void *, void *);
extern s32 rt_wait_for_interface(void);
extern s32 rt_read_local_ipv4(s32 *);
extern s32 rt_read_interface_ipv4(s32 *);

/* localdecomp:start rt_start_network */
/* rt_start_network: Bind the network RPC client, connect its rings and cache addresses for an
 * active interface. Return zero, 4 if already started or a setup error. */
s32 rt_start_network(void) {
    s32 result;

    if (rt_network_started != 0) {
        return 4;
    }

    ring_rpc_initialize(0);
    net_rpc_bind(rt_network_rpc_client, 0x800, 0x2000, 0x20);
    if (net_rpc_start(rt_network_rpc_client, (s32 *)rt_network_rpc_packet) < 0) {
        return 1;
    }

    net_connect_rings(rt_network_rpc_client, rt_network_rpc_packet);
    result = rt_wait_for_interface();
    if (result != 0) {
        return result;
    }
    if (rt_interface_id < 0) {
        return 1;
    }

    result = rt_read_local_ipv4(&rt_local_ipv4);
    if (result != 0) {
        return result;
    }
    result = rt_read_interface_ipv4(&rt_interface_ipv4);
    if (result != 0) {
        return result;
    }

    rt_network_started = 1;
    return 0;
}
/* localdecomp:end rt_start_network */

extern u8 rt_network_rpc_client[];
extern u8 rt_network_rpc_packet[];
extern s32 rt_interface_id;
extern s32 rt_network_started;
extern s32 net_disconnect_rings(void *, void *);
extern s32 net_rpc_stop(void *, void *);
extern s32 net_rpc_unbind(void *);

/* localdecomp:start rt_stop_network */
/* rt_stop_network: Disconnect the rings and stop RPC service. On success unbind the client and
 * clear the interface and startup state. */
void rt_stop_network(void)
{
    net_disconnect_rings(rt_network_rpc_client, rt_network_rpc_packet);
    if (net_rpc_stop(rt_network_rpc_client, rt_network_rpc_packet) >= 0) {
        net_rpc_unbind(rt_network_rpc_client);
        rt_interface_id = -1;
        rt_network_started = 0;
    }
}
/* localdecomp:end rt_stop_network */

extern u8 rt_network_rpc_client[];
extern void net_pump_rings(void *);

/* localdecomp:start rt_poll_network */
/* rt_poll_network: Pump the platform send and receive rings during the socket update. Return
 * zero. */
s32 rt_poll_network(void) {
    net_pump_rings(rt_network_rpc_client);
    return 0;
}
/* localdecomp:end rt_poll_network */
