/* Near miss of func_00168158 (src/mp_core/168158.c), flags @ee296 @newas -O2 -G0 (the line of
   its neighbours 00167FF8 and 00168560; with the file's own line, -O2 -G8 -fopt-stack, 231):
   222 diff (tools/check.py --target mp_core). Aligned by instruction, the code is the
   original's but for:
   - the saved registers: address, port and keyed sit in $s7, $fp and $s6 where the original
     has $s6, $s7 and $fp, and flags and target are swapped ($s2/$s3);
   - index is in $v1 and the range test in $v0 (the original: the other way round);
   - `target == 0` jumps straight to the return with 5 in its delay slot, where the original
     keeps `b return; li 5` in line after a `bnez` (one word longer, so everything after
     it is one word off);
   - the flags & 0x40 tests of the two zero-length branches are `beql` (the original: `beqz`
     with the same delay slot), and the last `flags != 0` test is `bnez` over the return
     (the original: `bnel` to it).
   The order of the blocks is the original's: the 0x14 check of a known remote, then the
   packets of an unknown sender, then those of a known remote; the 0x408000 handshake of an
   unknown sender shares the result test of func_00169220 (`b` to it), which takes a
   `return 0` shared with the failed mask test. Without the two `goto out` (the shared
   `return 0` at the end), each `if (result) return result; return 0;` becomes `return result`.
   It checks a received packet (12-byte header, payload, and 4 key bytes when flag 0x80 is set
   on a non-empty packet), picks the endpoint of its channel (D_001D7DC8 for channels 0 to 7),
   finds the remote of its sender and hands the packet on by its flags. */
#include "common.h"
#include "structs/mp_dme_item.h"

/* The 4 bytes an encrypted packet carries after its payload. */
typedef struct {
    u8 bytes[4];
} Key_168158;

/* The decrypt entry of the client API at 0x40 (the encrypt one at 0x3C, as in 00167C58). */
typedef struct {
    u8 pad00[0x40];
    s32 (*decrypt)(s32 handle, s32 client, u32 key, u8 *data, u32 length);
} ClientApi_168158;

extern ClientApi_168158 *D_001A1DE0;
extern DmeEndpointState *D_001D7DC8[8];
extern s32 func_001658B8(void);
extern DmeRemote *func_001692E0(DmeEndpointState *table, DmePeerInfo *owner, u32 keyA, u32 keyB);
extern s32 func_00168A10(DmeEndpointState *session, DmePeerInfo *peer, u32 destination, u32 channel);
extern s32 func_00169430(DmeEndpointState *connection, s32 destination, s32 channel, u32 value);
extern s32 func_00168560(DmeEndpointState *session, DmeRemote *conn, DmePeerInfo *peer, const DmeHandshake *data, s32 size);
extern s32 func_001688B8(DmeEndpointState *session, DmePeerInfo *peer, DmeRemote *conn);
extern s32 func_00168C08(DmeEndpointState *context, DmePeerInfo *data, DmeRemote *obj);
extern s32 func_00168CE0();
extern s32 func_00168D30();
extern s32 func_00168DE8();
extern s32 func_00168F50(DmeEndpointState *ctx, DmePacketHeader *header, DmeRemote *remote);
extern s32 func_00169220(DmeEndpointState *ctx, const void *header, u32 first, u32 second, const void *payload, u32 size);

s32 func_00168158(DmeEndpointState *ctx, u32 address, s32 port, u32 received) {
    DmePacketHeader *header;
    u8 *payload;
    u8 flags;
    s32 keyed;
    Key_168158 key;
    DmeEndpointState *target;
    DmeRemote *remote;
    s32 index;
    s32 result;

    if (address == 0) {
        return 1;
    }
    if (port == 0) {
        return 1;
    }
    received -= 12;
    payload = ctx->receiveBuffer;
    header = (DmePacketHeader *)payload;
    payload += 12;
    flags = header->flags;
    if (header->length != 0 && (flags & 0x80)) {
        key = *(Key_168158 *)(payload + received - 4);
        received -= 4;
        keyed = 1;
    } else {
        keyed = 0;
    }
    if (keyed && func_001658B8() != 1) {
        return 0x13;
    }
    if (received != header->length) {
        return 5;
    }
    index = header->channel & 0x7F;
    target = ctx;
    if (index < 8) {
        if (index >= 0) {
            target = D_001D7DC8[index];
            if (target == 0) {
                return 5;
            }
        }
    }
    remote = func_001692E0(target, (DmePeerInfo *)header, address, port);
    if (remote != 0) {
        if (!keyed && header->length != 0 && func_001658B8() == 1) {
            return 0x14;
        }
    } else {
        if (keyed) {
            if ((*(u32 *)header & 0xFFFF8000) == 0x408000) {
                result = func_00168A10(target, (DmePeerInfo *)header, address, port);
                if (result != 0) {
                    return result;
                }
            }
            return 0;
        }
        if (received == 0) {
            if (flags & 0x40) {
                if (func_001658B8() != 1) {
                    result = func_00168A10(target, (DmePeerInfo *)header, address, port);
                    if (result != 0) {
                        return result;
                    }
                }
            } else {
                if (!(flags & 0x10)) {
                    if (flags & 8) {
                        return 3;
                    }
                }
                result = func_00169430(target, address, port, header->id);
                if (result != 0) {
                    return result;
                }
            }
            goto out;
        }
        if (flags & 0x20) {
            return 3;
        }
        if (flags & 0x40) {
            return 0;
        }
        goto plain;
    }
    if (keyed && D_001A1DE0->decrypt(-1, remote->handle, *(u32 *)&key, payload, received) != 0) {
        return 0;
    }
    if ((*(u32 *)header & 0xFFFF8000) == 0x408000) {
        result = func_00168560(target, remote, (DmePeerInfo *)header, (DmeHandshake *)payload, received);
        if (result != 0) {
            return result;
        }
    } else if (header->length == 0) {
        if (flags & 0x40) {
            if (func_001658B8() == 1) {
                remote->state = 6;
                return 0;
            }
            result = func_001688B8(target, (DmePeerInfo *)header, remote);
            if (result != 0) {
                return result;
            }
        } else if (flags & 0x10) {
            result = func_00168C08(target, (DmePeerInfo *)header, remote);
            if (result != 0) {
                return result;
            }
        } else if (flags & 8) {
            result = func_00168CE0(remote);
            if (result != 0) {
                return result;
            }
        } else {
            result = func_00168D30(target, header, remote);
            if (result != 0) {
                return result;
            }
        }
    } else {
        if (flags & 0x20) {
            result = func_00168DE8(remote, payload, received);
            if (result != 0) {
                return result;
            }
        }
        if (flags & 0x40) {
            result = func_00168F50(target, header, remote);
            if (result != 0) {
                return result;
            }
        }
    plain:
        if (flags != 0) {
            return 0;
        }
        result = func_00169220(target, header, address, port, payload, received);
        if (result != 0) {
            return result;
        }
    }
out:
    return 0;
}
