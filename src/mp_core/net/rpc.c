#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad[0x30];
    s32 capacity;
} RingRpcClient;
extern const char net_rpc_capacity_message[];
extern const char net_rpc_sizes_format[];
extern void func_00128BF0(const char *, ...);
extern s32 ring_rpc_call(RingRpcClient *, s32, s32, void *, s32, void *, s32, void (*)(void *), void *);

/* localdecomp:start net_rpc_call */
/* net_rpc_call: Round sendSize and recvSize up to 64 bytes. Submit command through handle with
 * a shared buffer. Return -543 on overflow or the RPC result. */
s32 net_rpc_call(void *handle, s32 command, void *buffer, s32 sendSize, s32 recvSize) {
    RingRpcClient *client = handle;
    s32 capacity;

    sendSize = (s32)(((u32)sendSize + 63U) & ~63U);
    recvSize = (s32)(((u32)recvSize + 63U) & ~63U);
    capacity = client->capacity;
    if (capacity < sendSize || capacity < recvSize) {
        func_00128BF0(net_rpc_capacity_message);
        func_00128BF0(net_rpc_sizes_format, command, sendSize, recvSize, capacity);
        return -543;
    }
    return ring_rpc_call(client, command, 0, buffer, sendSize, buffer, recvSize, 0, 0);
}
/* localdecomp:end net_rpc_call */

/* localdecomp:start net_rpc_copy_in */
extern void *func_0011D380(void *, const void *, u32);

/* net_rpc_copy_in: Copy size bytes from src to packet at wordIndex within the client capacity.
 * Return zero for success or null src and -543 for invalid size. */
s32 net_rpc_copy_in(s32 *client, s32 packet, s32 wordIndex, const void *src, s32 size) {
    s32 room = client[12] - wordIndex * 4;

    if (src == 0) {
        return 0;
    }
    if (size < 0 || room < size) {
        return -0x21F;
    }
    func_0011D380((void *)(wordIndex * 4 + packet), src, size);
    return 0;
}
/* localdecomp:end net_rpc_copy_in */
/* localdecomp:start net_rpc_copy_out */
/* net_rpc_copy_out: Copy size bytes from packet at wordIndex to dst within the client capacity.
 * Return zero for success or null dst and -543 for invalid size. */
s32 net_rpc_copy_out(s32 *client, void *dst, s32 packet, s32 wordIndex, s32 size) {
    s32 room = client[12] - wordIndex * 4;

    if (dst == 0) {
        return 0;
    }
    if (size < 0 || room < size) {
        return -0x21F;
    }
    func_0011D380(dst, (void *)(wordIndex * 4 + packet), size);
    return 0;
}
/* localdecomp:end net_rpc_copy_out */

typedef struct {
    u8 pad_00[0x30];
    s32 max_len;
} StreamCtx;
extern u32 func_00120884(const char *);
extern char *func_001206F4(char *, const char *);

/* localdecomp:start net_rpc_copy_name */
/* net_rpc_copy_name: Copy str including its terminator into buf at word_idx within the ctx
 * limit. Return bytes copied, zero for null or -543 on overflow. */
s32 net_rpc_copy_name(StreamCtx *ctx, u32 *buf, s32 word_idx, const char *str) {
    s32 remain;
    s32 len;

    remain = ctx->max_len - word_idx * 4;
    if (str == 0) {
        return 0;
    }
    len = func_00120884(str) + 1;
    if (len < 0) {
        return -0x21F;
    }
    if (len > remain) {
        return -0x21F;
    }
    func_001206F4((char *)&buf[word_idx], str);
    return len;
}
/* localdecomp:end net_rpc_copy_name */

/* localdecomp:start net_rpc_resolve */
/* A request header: the flags, two values, an optional value read from the
 * variable arguments when flag 0x80 is set, then the name's length and the
 * name from word 5. */
typedef struct {
    u32 flags;
    s32 option1;
    s32 option2;
    s32 extra;
    s32 length;
    char name[1];
} ResolveRequest;

extern s32 net_rpc_copy_name();
extern s32 net_rpc_call(void *handle, s32 command, void *buffer, s32 sendSize, s32 recvSize);
extern s32 net_rpc_copy_out(s32 *, void *, s32, s32, s32);

/* net_rpc_resolve: Send name, flags, option1 and option2 through handle using request 6. Flag
 * 0x80 adds a variadic word. Copy the 16-byte address to out and return status or a negative
 * error. */
s32 net_rpc_resolve(s32 *handle, ResolveRequest *request, u32 flags, void *out, const char *name,
                  s32 option1, s32 option2, ...) {
    char *extraArg;
    s32 result;

    request->flags = flags;
    request->option1 = option1;
    request->option2 = option2;
    request->extra = 0;
    if (flags & 0x80) {
        extraArg = (char *)__builtin_next_arg(option2)
             - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
        request->extra = *(s32 *)extraArg;
    }
    result = net_rpc_copy_name(handle, request, 5, name);
    if (result < 0) {
        return result;
    }
    request->length = result;
    if (net_rpc_call(handle, 6, request, result + 0x14, 0x14) < 0) {
        return -0x21E;
    }
    result = net_rpc_copy_out(handle, out, (s32)request, 1, 0x10);
    if (result < 0) {
        return result;
    }
    return request->flags;
}
/* localdecomp:end net_rpc_resolve */
LINKER_REMNANT("asm/mp_core/remnants", func_001487E0);

extern s32 net_rpc_copy_in(s32 *, s32, s32, const void *, s32);
extern s32 net_rpc_call(void *, s32, void *, s32, s32);

/* localdecomp:start net_rpc_create */
/* net_rpc_create: Send the 64-byte settings in client packet 1. Return a nonzero handle or a
 * negative error. */
s32 net_rpc_create(void *client, s32 *packet, void *settings) {
    s32 status;

    status = net_rpc_copy_in(client, packet, 1, settings, 0x40);
    if (status < 0) {
        return status;
    }
    if (net_rpc_call(client, 1, packet, 0x44, 4) < 0) {
        return -0x21E;
    }
    if (*packet == 0) {
        return -0x21C;
    }
    return *packet;
}
/* localdecomp:end net_rpc_create */

extern s32 net_rpc_call(void *, s32, void *, s32, s32);

/* localdecomp:start func_00148860 */
/* net_rpc_open: Send socket and timeout in args to command 2 on handle. Return the reply or
 * -542 on RPC failure. */
s32 func_00148860(void *handle, s32 *args, s32 socket, s32 timeout) {
    args[0] = socket;
    args[1] = timeout;
    if (net_rpc_call(handle, 2, args, 8, 4) < 0) {
        return -542;
    }
    return args[0];
}
/* localdecomp:end func_00148860 */

/* localdecomp:start net_rpc_command_three */
/* net_rpc_command_three: Send first and second in args to command 3 on handle. Return the reply
 * or -542 on RPC failure. */
s32 net_rpc_command_three(void *handle, s32 *args, s32 first, s32 second) {
    args[0] = first;
    args[1] = second;
    if (net_rpc_call(handle, 3, args, 8, 4) < 0) {
        return -542;
    }
    return args[0];
}
/* localdecomp:end net_rpc_command_three */

typedef struct {
    s32 result;
    s32 value;
    u32 length;
    s32 flags;
} ReceiveRequest;
extern s32 net_rpc_call(void *, s32, void *, s32, s32);
extern s32 net_rpc_copy_out(s32 *, void *, s32, s32, s32);

/* localdecomp:start net_rpc_receive */
/* net_rpc_receive: Use req to read up to length bytes from socket into buffer with flags and
 * optional in-out value on handle. Return byte count or a negative error. */
s32 net_rpc_receive(void *handle, ReceiveRequest *req, s32 socket, void *buffer, u32 length, s32 *value, s32 flags) {
    s32 status;

    req->result = socket;
    if (value != 0)
        req->value = *value;
    else
        req->value = 0;
    req->length = length;
    req->flags = flags;

    if (net_rpc_call(handle, 4, req, 16, length + 8) < 0) {
        return -0x21E;
    }
    if (req->result < 0) {
        return req->result;
    }
    if (value != 0)
        *value = req->value;

    status = net_rpc_copy_out(handle, buffer, req, 2, req->result);
    if (status < 0) {
        return status;
    }
    return req->result;
}
/* localdecomp:end net_rpc_receive */

typedef struct {
    s32 result;
    s32 value;
    u32 size;
    s32 flags;
} SendCommand;
extern s32 net_rpc_copy_in(s32 *, s32, s32, const void *, s32);
extern s32 net_rpc_call(void *, s32, void *, s32, s32);

/* localdecomp:start net_rpc_send */
/* net_rpc_send: Use req to send size bytes of data on socket with flags and optional in-out
 * value through ctx. Return the reply or a negative error. */
s32 net_rpc_send(void *ctx, SendCommand *req, s32 socket, const void *data, u32 size, s32 *value, s32 flags) {
    s32 status;

    req->result = socket;
    if (value != 0)
        req->value = *value;
    else
        req->value = 0;
    req->size = size;
    req->flags = flags;

    status = net_rpc_copy_in(ctx, req, 4, data, size);
    if (status < 0) {
        return status;
    }
    if (net_rpc_call(ctx, 5, req, size + 16U, 8) < 0) {
        return -542;
    }
    if (value != 0)
        *value = req->value;
    return req->result;
}
/* localdecomp:end net_rpc_send */

LINKER_REMNANT("asm/mp_core/remnants", func_00148A60);

extern s32 net_rpc_call(void *, s32, void *, s32, s32);

/* localdecomp:start net_rpc_command_fifteen */
/* net_rpc_command_fifteen: Send first and second in args to command 15 on handle. Return the
 * reply or -542 on RPC failure. */
s32 net_rpc_command_fifteen(void *handle, s32 *args, s32 first, s32 second) {
    args[0] = first;
    args[1] = second;
    if (net_rpc_call(handle, 15, args, 8, 4) < 0) {
        return -542;
    }
    return args[0];
}
/* localdecomp:end net_rpc_command_fifteen */

extern s32 net_rpc_call(void *, s32, void *, s32, s32);
extern s32 net_rpc_copy_out(s32 *, void *, s32, s32, s32);
typedef struct { s32 result; s32 argument; u32 size; } InterfaceRequest;
extern s32 net_rpc_copy_in(s32 *, s32, s32, const void *, s32);
extern s32 net_rpc_call(void *, s32, void *, s32, s32);
extern s32 net_rpc_copy_out(s32 *, void *, s32, s32, s32);

/* localdecomp:start net_rpc_list_interfaces */
/* net_rpc_list_interfaces: Request up to capacity interface IDs in packet on client. Fill
 * interfaces and return the count or a negative error. */
s32 net_rpc_list_interfaces(void *client, s32 *packet, void *interfaces, s32 capacity) {
    s32 status;

    *packet = capacity;
    if (net_rpc_call(client, 8, packet, 4, capacity * 4 + 4) < 0) {
        return -542;
    }
    if (*packet < 0) {
        return *packet;
    }
    status = net_rpc_copy_out(client, interfaces, packet, 1, *packet * 4);
    if (status < 0) {
        return status;
    }
    return *packet;
}
/* localdecomp:end net_rpc_list_interfaces */

/* localdecomp:start net_rpc_interface_control */
/* net_rpc_interface_control: Submit operation on interfaceId in the context's RPC packet.
 * Exchange size bytes through data. Return the command result or a negative error. */
s32 net_rpc_interface_control(void *context, void *packet, s32 interfaceId, s32 operation, void *data, u32 size) {
    InterfaceRequest *request = packet;
    s32 status;

    request->result = interfaceId;
    request->argument = operation;
    request->size = size;
    status = net_rpc_copy_in(context, request, 3, data, size);
    if (status < 0) {
        return status;
    }
    if (net_rpc_call(context, 9, request, size + 12, size + 12) < 0) {
        return -0x21E;
    }
    status = net_rpc_copy_out(context, data, request, 3, size);
    if (status < 0) {
        return status;
    }
    return request->result;
}
/* localdecomp:end net_rpc_interface_control */

LINKER_REMNANT("asm/mp_core/remnants", func_00148BF0);
