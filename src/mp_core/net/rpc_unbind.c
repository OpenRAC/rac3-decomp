#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start net_rpc_unbind */
/* net_rpc_unbind: Poll func_00192960 on channel until it reports 1. The five nops in the delay
 * loop are assembler padding for a short loop. Return zero on completion or -540 on error. */
s32 net_rpc_unbind(void *channel) {
    extern s32 ring_rpc_unbind(void *, s32);
    s32 status;
    s32 delay;

    for (;;) {
        status = ring_rpc_unbind(channel, 0);
        if (status < 0) {
            return -0x21C;
        }
        if (status == 1) {
            break;
        }
        delay = 0x10000;
        while (delay--) {
        }
    }
    return 0;
}
/* localdecomp:end net_rpc_unbind */

extern s32 net_rpc_call(void *, s32, void *, s32, s32);

/* localdecomp:start net_rpc_start */
/* net_rpc_start: Issue startup command 30 on handle. Return the response in value or -542 on
 * RPC failure. */
s32 net_rpc_start(void *handle, s32 *value) {
    if (net_rpc_call(handle, 30, value, 0, 4) < 0) {
        return -542;
    }
    return *value;
}
/* localdecomp:end net_rpc_start */

/* localdecomp:start net_rpc_stop */
/* net_rpc_stop: Issue shutdown command 31 on handle. Return the response in value or -542 on
 * RPC failure. */
s32 net_rpc_stop(void *handle, s32 *value) {
    if (net_rpc_call(handle, 31, value, 0, 4) < 0) {
        return -542;
    }
    return *value;
}
/* localdecomp:end net_rpc_stop */

LINKER_REMNANT("asm/mp_core/remnants", func_00148DF0);

extern s32 net_rpc_call(void *, s32, void *, s32, s32);

/* localdecomp:start net_rpc_read_words */
/* net_rpc_read_words: Run command on client and copy count words after the packet status into
 * output. Return that status or -542. */
s32 net_rpc_read_words(void *client, s32 *packet, s32 *output, s32 count, s32 command) {
    s32 i;

    if (net_rpc_call(client, command, packet, 0, count * 4 + 4) < 0) {
        return -0x21E;
    }
    for (i = 0; i < count; i++) {
        output[i] = packet[i + 1];
    }
    return packet[0];
}
/* localdecomp:end net_rpc_read_words */

extern s32 net_rpc_read_words(void *, s32 *, s32 *, s32, s32);

/* localdecomp:start net_rpc_get_interface_ids */
/* net_rpc_get_interface_ids: Request count interface IDs into ids with client packet command
 * 34. Return the RPC status. */
s32 net_rpc_get_interface_ids(void *client, s32 *packet, s32 *ids, s32 count) {
    return net_rpc_read_words(client, packet, ids, count, 34);
}
/* localdecomp:end net_rpc_get_interface_ids */
