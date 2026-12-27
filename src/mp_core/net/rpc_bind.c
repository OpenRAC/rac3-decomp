#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start net_rpc_bind */
extern s32 ring_rpc_bind();

typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ s32 unk_24;
} RpcBindChannel;


/*
 * Bind channel to network service 0x80001201 with size, bufferSize and options. Return zero when
 * bound or a negative error for invalid size or bind failure.
 */
s32 net_rpc_bind(RpcBindChannel *channel, s32 size, s32 bufferSize, s32 options) {
    s32 delay;
    s32 end;

    if (size < 0x100) {
        return -0x21F;
    }
    if (size != ((size + 0x3F) & ~0x3F)) {
        return -0x21F;
    }
    while (1) {
        if (ring_rpc_bind(channel, 0x80001201, 0, size, bufferSize, options) < 0) {
            return -0x21C;
        }
        if (channel->unk_24 != 0) {
            break;
        }
        end = -1;
        delay = 0xFFFF;
        do {
            delay -= 4;
        } while (delay != end);
    }
    return 0;
}
/* localdecomp:end net_rpc_bind */
