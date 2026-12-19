#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00152FB8(void *, s32, s32, u8 *, u32, NextClient);
extern s32 func_00152EE0(u32, u32, ReceiveHandler);
/* --- end of declarations from other files --- */


extern u8 D_001A27C4;
extern u8 *D_001A27C8;
extern ReceiveHandler *D_001A27CC;
extern u32 *D_001A27D0;
extern u32 *D_001A27D4;
extern ObserveMessage D_001A27D8;
extern u32 D_001D21F0;
extern u32 D_001D21F4;
extern u32 D_001D21F8;

extern void *func_0011D380(void *, const void *, u32);
extern s32 func_001531C8(u32, u32, ReceiveHandler *);

/* localdecomp:start func_00152EE0 */
s32 func_00152EE0(u32 id, u32 kind, ReceiveHandler handler) {
    u32 index;

    if (D_001A27C4 != 1) {
        return 3;
    }
    if (!D_001A27CC) {
        return 3;
    }
    if (!D_001A27D0) {
        return 3;
    }
    if (id >= 256) {
        return 2;
    }
    if (kind >= D_001D21F4) {
        return 2;
    }
    if (D_001A27D0[kind] > D_001D21F0) {
        return 5;
    }
    if (id >= D_001A27D0[kind]) {
        D_001A27D0[kind] = id;
        D_001A27D0[kind]++;
    }
    index = kind * D_001D21F0 + id;
    if (D_001A27CC[index]) {
        return 8;
    }
    D_001A27CC[index] = handler;
    return 0;
}
/* localdecomp:end func_00152EE0 */

/* localdecomp:start func_00152FB8 */
s32 func_00152FB8(void *connection, s32 index, s32 client, u8 *packet, u32 size, NextClient next) {
    ReceiveHandler receive;
    void *currentConnection;
    s32 currentIndex;
    s32 currentClient;
    u32 offset;
    u32 kind;
    u32 id;
    s32 used;

    if (D_001A27C4 != 1) {
        return 3;
    }
    if (!D_001A27CC) {
        return 3;
    }
    if (!D_001A27D0) {
        return 3;
    }
    if (!D_001A27C8) {
        return 3;
    }
    if (!D_001A27D4) {
        return 3;
    }
    if (!packet) {
        return 2;
    }
    if (size < 2) {
        return 2;
    }
    if (size > D_001D21F8) {
        return 2;
    }
    currentConnection = connection;
    currentIndex = index;
    currentClient = client;
    offset = 0;
    while (offset < size) {
        kind = packet[offset];
        id = packet[offset + 1];
        offset += 2;
        if (kind >= D_001D21F4 || id >= D_001D21F0) {
            return 7;
        }
        if (func_001531C8(kind, id, &receive)) {
            return 7;
        }
        if (!receive) {
            return 7;
        }
        D_001A27D4[kind * D_001D21F0 + id]++;
        func_0011D380(D_001A27C8, packet + offset, size - offset);
        if (D_001A27D8) {
            D_001A27D8(kind, id, currentConnection, currentIndex, currentClient, D_001A27C8);
        }
        used = receive(currentConnection, currentIndex, currentClient, D_001A27C8);
        if (used < 0) {
            return 7;
        }
        offset += used;
        if (offset > size) {
            return 7;
        }
        if (next) {
            next(&currentConnection, &currentIndex, &currentClient);
        }
    }
    return 0;
}
/* localdecomp:end func_00152FB8 */

/* localdecomp:start func_001531C8 */
s32 func_001531C8(u32 kind, u32 id, ReceiveHandler *out) {
    if (!out) {
        return 2;
    }
    *out = 0;
    if (D_001A27C4 != 1) {
        return 3;
    }
    if (!D_001A27CC) {
        return 3;
    }
    if (!D_001A27D0) {
        return 3;
    }
    if (kind >= D_001D21F4) {
        return 2;
    }
    if (id >= D_001D21F0) {
        return 2;
    }
    *out = D_001A27CC[kind * D_001D21F0 + id];
    return *out ? 0 : 2;
}
/* localdecomp:end func_001531C8 */
