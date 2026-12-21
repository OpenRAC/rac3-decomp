#include "common.h"
#include "structs/mp_dme_item.h"
#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 rt_get_local_ipv4();
extern s32 rt_get_interface_ipv4();
extern s32 rt_resolve();
extern s32 rt_network_idle();
extern s32 rt_send_platform_stream(s32, const void *, u32, u32 *);
extern s32 rt_send_platform_datagram(s32, u32, u32, const void *, u32, u32 *);
extern s32 rt_query_platform_endpoint(s32, s32 *, u32, s32);
extern s32 rt_read_platform_stream(s32, void *, u32, u32 *);
extern s32 rt_read_platform_datagram(s32, u32 *, s32 *, void *, u32, u32 *);
extern s32 rt_read_platform_endpoint(s32, s32 *, s32 *, s32 *);
extern s32 rt_peek_platform_socket(s32, s32 *);
extern s32 rt_read_socket_address(s32, s32 *);
extern s32 rt_check_platform_ready(s32, s32 *);
extern s32 rt_wait_for_interface(void);
extern s32 rt_read_local_ipv4(s32 *);
extern s32 rt_read_interface_ipv4(s32 *);
/* --- end of declarations from other files --- */

extern s32 rt_network_started;
extern u8 rt_network_rpc_client[];
extern u8 rt_network_rpc_packet[];
extern s32 net_queue_stream_send(void *, void *, void *, const void *, u32, u32 *, s32);

/* localdecomp:start rt_send_platform_stream */
/* rt_send_platform_stream: Queue up to size bytes from the buffer on the stream handle. Store
 * the accepted count and return the platform status. */
s32 rt_send_platform_stream(s32 handle, const void *buffer, u32 size, u32 *sent) {
    u32 status = 0;
    s32 result;

    if (!rt_network_started) {
        return 5;
    }
    if (handle < 0) {
        return 2;
    }
    result = net_queue_stream_send(rt_network_rpc_client, rt_network_rpc_packet, (void *)handle, buffer, size, &status, 0);
    if (result < 0) {
        return 1;
    }
    *sent = result;
    return 0;
}
/* localdecomp:end rt_send_platform_stream */

extern s32 rt_network_started;
extern u8 rt_network_rpc_client[];
extern u8 rt_network_rpc_packet[];
extern void rt_pack_ipv4(AddressRecord *, u32);
extern s32 net_queue_datagram(void *, void *, s32, const void *, u32, s32 *, AddressRecord *, u32, s32);

extern s32 rt_network_started;
extern u8 rt_network_rpc_client[];
extern u8 rt_network_rpc_packet[];
extern void rt_pack_ipv4(AddressRecord *, u32);
extern s32 net_queue_endpoint_query(u8 *, u8 *, s32, u16, AddressRecord *);
extern s32 rt_network_started;
extern u8 rt_network_rpc_client[];
extern u8 rt_network_rpc_packet[];
extern s32 net_read_stream(void *, void *, s32, void *, u32, u32 *, s32);
typedef struct { u32 words[4]; } NetAddress;
extern s32 rt_network_started;
extern u8 rt_network_rpc_client[];
extern u8 rt_network_rpc_packet[];
extern s32 net_read_datagram(void *, void *, s32, void *, u32, s32 *, NetAddress *, u32 *, s32);
extern u32 rt_unpack_ipv4(const u8 *);
typedef struct { u32 data[4]; } Record;
typedef struct { u16 id; u8 padding[14]; } RecordInfo;
typedef struct { Record record; RecordInfo info; } QueryResult;
extern s32 rt_network_started;
extern u8 rt_network_rpc_client[];
extern u8 rt_network_rpc_packet[];
extern s32 net_pop_endpoint(void *, void *, void *, void *, void *);
extern u32 rt_unpack_ipv4(const u8 *);

/* localdecomp:start rt_send_platform_datagram */
/* rt_send_platform_datagram: Queue the given buffer and size on the socket for an IPv4 address
 * and 16-bit port. Write the count sent and return a status. */
s32 rt_send_platform_datagram(s32 handle, u32 address, u32 port, const void *buffer, u32 size, u32 *sent) {
    AddressRecord info;
    s32 status = 0;
    s32 result;
    s32 socket = handle;
    u32 requestPort = port;
    u32 *sentOut = sent;
    const void *requestBuffer = buffer;
    u32 requestSize = size;

    if (rt_network_started == 0) {
        return 5;
    }
    if (socket < 0) {
        return 2;
    }
    if (address == 0) {
        return 2;
    }
    if (requestPort & 0xFFFF0000U) {
        return 2;
    }

    *sentOut = 0;
    rt_pack_ipv4(&info, address);
    result = net_queue_datagram(rt_network_rpc_client, rt_network_rpc_packet, socket, requestBuffer, requestSize, &status, &info, requestPort, 0);
    if (result >= 0) {
        *sentOut = result;
        return 0;
    }
    return 1;
}
/* localdecomp:end rt_send_platform_datagram */

/* localdecomp:start rt_query_platform_endpoint */
/* rt_query_platform_endpoint: Submit a target address and port on the endpoint socket. Set
 * matched for a positive result and return the request status. */
s32 rt_query_platform_endpoint(s32 handle, s32 *matched, u32 target, s32 port) {
    AddressRecord address;
    s32 started;
    s32 result;

    *matched = 0;
    started = rt_network_started;
    if (started != 1) {
        return 5;
    }
    if (handle < 0) {
        return 2;
    }
    if (!target) {
        return 2;
    }

    rt_pack_ipv4(&address, target);
    result = net_queue_endpoint_query(rt_network_rpc_client, rt_network_rpc_packet, handle, (u16)port, &address);
    if (result < 0) {
        return 1;
    }
    if (result > 0)
        *matched = started;
    return 0;
}
/* localdecomp:end rt_query_platform_endpoint */

/* localdecomp:start rt_read_platform_stream */
/* rt_read_platform_stream: Read up to the buffer size or 4096 bytes from the stream handle.
 * Write the byte count and return status 13 for flag 4, even with a partial read. */
s32 rt_read_platform_stream(s32 handle, void *buffer, u32 size, u32 *outCount) {
    u32 flags = 0;
    s32 count;

    if (!rt_network_started) {
        return 5;
    }
    if (handle < 0) {
        return 2;
    }
    if (size > 0x1000)
        size = 0x1000;
    count = net_read_stream(rt_network_rpc_client, rt_network_rpc_packet, handle, buffer, size, &flags, 2);
    if (count < 0) {
        if (flags & 4) {
            return 13;
        }
        return 1;
    }
    if (flags & 4) {
        *outCount = count & 0xFFFF;
        return 13;
    }
    *outCount = count;
    return 0;
}
/* localdecomp:end rt_read_platform_stream */

/* localdecomp:start rt_read_platform_datagram */
/* rt_read_platform_datagram: Read up to the buffer length or 4096 bytes on the socket. Write
 * the received count and source address and port. Return zero or an error. */
s32 rt_read_platform_datagram(s32 socket, u32 *address, s32 *port, void *buffer, u32 length, u32 *received) {
    NetAddress source;
    s32 flags = 0;
    u32 sourcePort;
    s32 count;

    if (!rt_network_started) {
        return 5;
    }
    if (socket < 0) {
        return 2;
    }

    *received = 0;
    if (length > 0x1000)
        length = 0x1000;

    count = net_read_datagram(rt_network_rpc_client, rt_network_rpc_packet, socket, buffer, length, &flags, &source, &sourcePort, 2);
    if (count < 0) {
        /* An empty receive queue is a successful read of zero bytes. */
        if (count != -500) {
            return 1;
        }
        count = 0;
    }
    if (count > 0) {
        *port = sourcePort;
        *address = rt_unpack_ipv4((const u8 *)&source);
    }
    *received = count;
    return 0;
}
/* localdecomp:end rt_read_platform_datagram */

/* localdecomp:start rt_read_platform_endpoint */
/* rt_read_platform_endpoint: Poll the endpoint handle. Set found and write the address and port
 * for a reply. Return zero for an empty queue or success, otherwise an error. */
s32 rt_read_platform_endpoint(s32 handle, s32 *found, s32 *address, s32 *port) {
    QueryResult result;
    s32 status;

    *found = 0;
    if (rt_network_started == 0) {
        return 5;
    }
    if (handle < 0) {
        return 2;
    }
    status = net_pop_endpoint(rt_network_rpc_client, rt_network_rpc_packet, (void *)handle, &result.info, &result.record);
    if (status < 0) {
        if (status == -500)
            status = 0;
        else
            return 1;
    }
    if (status <= 0) {
        return 0;
    }
    *found = 1;
    *port = result.info.id;
    *address = rt_unpack_ipv4((const u8 *)&result.record);
    return 0;
}
/* localdecomp:end rt_read_platform_endpoint */

extern s32 rt_network_started;
extern s32 net_peek_socket_result(s32, u32 *);

/* localdecomp:start rt_peek_platform_socket */
/* rt_peek_platform_socket: Copy the next socket result to the output without consuming it.
 * Return 13 for codes -510 through -508 or flag 4, otherwise a platform status. */
s32 rt_peek_platform_socket(s32 handle, s32 *pending) {
    u32 flags = 0;
    s32 result;

    if (!rt_network_started) {
        return 5;
    }
    if (handle < 0) {
        return 2;
    }

    *pending = 0;
    result = net_peek_socket_result(handle, &flags);
    if (result < 0) {
        if ((u32)result + 510U < 3U) {
            return 13;
        }
        return 1;
    }
    if (flags & 4) {
        return 13;
    }

    *pending = result;
    return 0;
}
/* localdecomp:end rt_peek_platform_socket */

extern s32 rt_network_started;
extern s32 rt_local_ipv4;
extern s32 rt_network_started;
extern s32 rt_interface_ipv4;

/* localdecomp:start rt_get_local_ipv4 */
/* rt_get_local_ipv4: Copy the cached local IPv4 address to the caller. Return 5 if the network
 * is down or zero on success. */
s32 rt_get_local_ipv4(s32 *address) {
    if (!rt_network_started) {
        return 5;
    }
    *address = rt_local_ipv4;
    return 0;
}
/* localdecomp:end rt_get_local_ipv4 */

/* localdecomp:start rt_get_interface_ipv4 */
/* rt_get_interface_ipv4: Copy the address from interface control 11 to the caller. Return zero
 * if initialized or 5 otherwise. */
s32 rt_get_interface_ipv4(s32 *address) {
    if (!rt_network_started) {
        return 5;
    }
    *address = rt_interface_ipv4;
    return 0;
}
/* localdecomp:end rt_get_interface_ipv4 */

extern s32 rt_network_started;
extern u8 rt_network_rpc_client[];
extern u8 rt_network_rpc_packet[];
extern s32 net_rpc_resolve(void *, void *, s32, void *, const char *, s32, s32);
extern u32 rt_unpack_ipv4(const u8 *);
typedef struct {
    u8 padding[0x24];
    u8 data[0x28];
} SocketControlRecord;
extern s32 rt_network_started;
extern u8 rt_network_rpc_client[];
extern u8 rt_network_rpc_packet[];
extern s32 net_socket_control(void *, void *, s32, s32, SocketControlRecord *, u32);
extern u32 rt_unpack_ipv4(const u8 *);

/* localdecomp:start rt_resolve */
/* rt_resolve: Resolve a host name through network RPC and write its IPv4 address. Return zero
 * or a network, argument or lookup error. */
s32 rt_resolve(const char *hostName, u32 *address) {
    u8 record[16];

    if (!rt_network_started) {
        return 5;
    }
    if (!hostName) {
        return 2;
    }
    if (net_rpc_resolve(rt_network_rpc_client, rt_network_rpc_packet, 0, record, hostName, 0, 0) < 0) {
        return 1;
    }
    *address = rt_unpack_ipv4(record);
    return 0;
}
/* localdecomp:end rt_resolve */

/* localdecomp:start rt_read_socket_address */
/* rt_read_socket_address: Query control 1 on a stream handle and extract the address into the
 * output word. Return zero or a platform error. */
s32 rt_read_socket_address(s32 handle, s32 *address) {
    SocketControlRecord record;

    if (!rt_network_started) {
        return 5;
    }
    if (handle < 0) {
        return 2;
    }
    if (net_socket_control(rt_network_rpc_client, rt_network_rpc_packet, handle, 1, &record, sizeof(record)) != 1) {
        return 1;
    }
    *address = rt_unpack_ipv4(record.data);
    return 0;
}
/* localdecomp:end rt_read_socket_address */

extern s32 rt_network_started;
extern u8 rt_network_rpc_client[];
extern s32 func_00149C78(void *);

/* localdecomp:start rt_network_idle */
/* rt_network_idle: Call the network idle hook. Return 5 before startup or the hook's failure
 * flag. */
s32 rt_network_idle(void) {
    if (!rt_network_started) {
        return 5;
    }
    return func_00149C78(rt_network_rpc_client) != 0;
}
/* localdecomp:end rt_network_idle */

extern s32 rt_network_started;
extern s32 net_get_socket_status(s32, s32 *);

/* localdecomp:start rt_check_platform_ready */
/* rt_check_platform_ready: Check the platform handle and write one if its status is nonzero.
 * Return zero or a query error. */
s32 rt_check_platform_ready(s32 handle, s32 *ready) {
    s32 status = 0;
    s32 result;

    if (rt_network_started == 0) {
        return 5;
    }
    if (handle < 0) {
        return 2;
    }
    if (ready == 0) {
        return 2;
    }

    *ready = 0;
    result = net_get_socket_status(handle, &status);
    if (result != 0) {
        return 1;
    }
    if (status != 0)
        *ready = 1;
    return result;
}
/* localdecomp:end rt_check_platform_ready */

extern s32 rt_interface_id;
extern s32 rt_interface_ids[];
extern u8 rt_network_rpc_client[];
extern u8 rt_network_rpc_packet[];
extern s32 net_rpc_list_interfaces(void *, s32 *, void *, s32);
extern s32 net_rpc_interface_control(void *, void *, s32, s32, void *, u32);
extern s32 dme_timer_start(DmeTime *);
extern s32 dme_timer_elapsed(DmeTime *, u32 *);
extern s32 dme_busy_wait(u32);

/* localdecomp:start rt_wait_for_interface */
/* rt_wait_for_interface: Poll up to 32 interfaces two ticks apart until both low status bits
 * are set on one. Save its ID in D_001A2A64 and return zero. Return one on a list or query
 * failure or after 95 seconds. */
s32 rt_wait_for_interface(void) {
    DmeTime timer;
    s32 flags;
    u32 elapsed;
    s32 count;
    s32 index;
    s32 found;
    s32 interfaceId;
    s32 result;

    found = 0;
    elapsed = 0;
    count = net_rpc_list_interfaces(rt_network_rpc_client, (s32 *)rt_network_rpc_packet, rt_interface_ids, 0x20);
    result = 1;
    if (count > 0) {
        dme_timer_start(&timer);
    retry:
        for (index = 0; index < count; index++) {
            interfaceId = rt_interface_ids[index];
            if (net_rpc_interface_control(rt_network_rpc_client, rt_network_rpc_packet, interfaceId, 8, &flags, 4) != 0) {
                return 1;
            }
            if ((flags & 3) == 3) {
                found = 1;
                rt_interface_id = interfaceId;
                break;
            }
        }
        if (!found) {
            dme_timer_elapsed(&timer, &elapsed);
            /* Stop polling after 95 seconds. */
            if (elapsed > 0x17318) {
                return 1;
            }
            dme_busy_wait(2);
            goto retry;
        }
        result = 0;
    }
    return result;
}
/* localdecomp:end rt_wait_for_interface */

extern u8 rt_network_rpc_client[];
extern u8 rt_network_rpc_packet[];
extern void *func_0011D534(void *, s32, u32);
extern s32 net_select_interface_address(void *, void *, void *, s32, void *, u32);
extern u32 rt_unpack_ipv4(const u8 *);

/* localdecomp:start rt_read_local_ipv4 */
/* rt_read_local_ipv4: Select the local address through the network client. Write its IPv4 word
 * and return zero on success or one on failure. */
s32 rt_read_local_ipv4(s32 *address) {
    u8 record[16];
    u8 scratch[16];

    func_0011D534(record, 0, sizeof(record));
    if (net_select_interface_address(rt_network_rpc_client, rt_network_rpc_packet, scratch, 1, record, 2) < 0) {
        return 1;
    }

    *address = rt_unpack_ipv4(record);
    return 0;
}
/* localdecomp:end rt_read_local_ipv4 */

extern s32 rt_interface_id;
extern u8 rt_network_rpc_client[];
extern u8 rt_network_rpc_packet[];
extern void *func_0011D534(void *, s32, u32);
extern s32 net_rpc_interface_control(void *, void *, s32, s32, void *, u32);
extern u32 rt_unpack_ipv4(const u8 *);

/* localdecomp:start rt_read_interface_ipv4 */
/* rt_read_interface_ipv4: Read control 11 on the active interface. Write the IPv4 word and
 * return zero on success or one on failure. */
s32 rt_read_interface_ipv4(s32 *address) {
    u8 record[16];

    if (rt_interface_id < 0) {
        return 1;
    }

    func_0011D534(record, 0, sizeof(record));
    if (net_rpc_interface_control(rt_network_rpc_client, rt_network_rpc_packet, rt_interface_id, 11, record, sizeof(record)) != 0) {
        return 1;
    }

    *address = rt_unpack_ipv4(record);
    return 0;
}
/* localdecomp:end rt_read_interface_ipv4 */
TEXT_FILL(1);
