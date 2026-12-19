#include "structs/mp_net.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00198A38(void *connection, s32 index, s32 client, void *payload);
extern s32 func_00198A98(void *connection, s32 index, s32 client, void *payload);
extern s32 func_00198AF8(void *connection, s32 index, s32 client, void *payload);
extern s32 func_00198B58(void *connection, s32 index, s32 client, void *payload);
extern s32 func_00198BB8(void *connection, s32 index, s32 client, void *payload);
extern s32 func_00198C18(void *connection, s32 index, s32 client, void *payload);
extern s32 func_00198C78(void *connection, s32 index, s32 client, void *payload);
extern s32 func_00198CD8(void *connection, s32 index, s32 client, void *payload);
extern s32 func_00198D38(void *connection, s32 index, s32 client, void *payload);
extern s32 func_00198D98(void *connection, s32 index, s32 client, void *payload);
extern s32 func_00198E10(void *connection, s32 index, s32 client, void *payload);
extern s32 func_00198E70(void *connection, s32 index, s32 client, void *payload);
extern s32 func_00198ED0(void *connection, s32 index, s32 client, void *payload);
extern s32 func_00198F30(void *connection, s32 index, s32 client, void *payload);
extern s32 func_00198F90(void *connection, s32 index, s32 client, void *payload);
extern s32 func_00198FF0(void *connection, s32 index, s32 client, void *payload);
/* --- end of declarations from other files --- */

extern MpNetworkState D_001A5CD0;

/* The DME dispatcher passes the message body in a3. Each channel updates
 * the clock for a known slot and forwards all four arguments to the map. */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);

/* localdecomp:start func_00198A38 */
s32 func_00198A38(void *connection, s32 index, s32 client, void *payload) {
    s32 slot = D_001A5CD0.slotByClient[client];

    if ((u32)slot < 8) {
        D_001A5CD0.lastMessage[slot] = D_001A5CD0.time;
    }
    return D_002405E8[0] == 0 ? -1 : D_002405E8[0](connection, index, client, payload);
}
/* localdecomp:end func_00198A38 */

/* localdecomp:start func_00198A98 */
s32 func_00198A98(void *connection, s32 index, s32 client, void *payload) {
    s32 slot = D_001A5CD0.slotByClient[client];

    if ((u32)slot < 8) {
        D_001A5CD0.lastMessage[slot] = D_001A5CD0.time;
    }
    return D_002405E8[1] == 0 ? -1 : D_002405E8[1](connection, index, client, payload);
}
/* localdecomp:end func_00198A98 */

/* localdecomp:start func_00198AF8 */
s32 func_00198AF8(void *connection, s32 index, s32 client, void *payload) {
    s32 slot = D_001A5CD0.slotByClient[client];

    if ((u32)slot < 8) {
        D_001A5CD0.lastMessage[slot] = D_001A5CD0.time;
    }
    return D_002405E8[2] == 0 ? -1 : D_002405E8[2](connection, index, client, payload);
}
/* localdecomp:end func_00198AF8 */

/* localdecomp:start func_00198B58 */
s32 func_00198B58(void *connection, s32 index, s32 client, void *payload) {
    s32 slot = D_001A5CD0.slotByClient[client];

    if ((u32)slot < 8) {
        D_001A5CD0.lastMessage[slot] = D_001A5CD0.time;
    }
    return D_002405E8[3] == 0 ? -1 : D_002405E8[3](connection, index, client, payload);
}
/* localdecomp:end func_00198B58 */

/* localdecomp:start func_00198BB8 */
s32 func_00198BB8(void *connection, s32 index, s32 client, void *payload) {
    s32 slot = D_001A5CD0.slotByClient[client];

    if ((u32)slot < 8) {
        D_001A5CD0.lastMessage[slot] = D_001A5CD0.time;
    }
    return D_002405E8[4] == 0 ? -1 : D_002405E8[4](connection, index, client, payload);
}
/* localdecomp:end func_00198BB8 */

/* localdecomp:start func_00198C18 */
s32 func_00198C18(void *connection, s32 index, s32 client, void *payload) {
    s32 slot = D_001A5CD0.slotByClient[client];

    if ((u32)slot < 8) {
        D_001A5CD0.lastMessage[slot] = D_001A5CD0.time;
    }
    return D_002405E8[5] == 0 ? -1 : D_002405E8[5](connection, index, client, payload);
}
/* localdecomp:end func_00198C18 */

/* localdecomp:start func_00198C78 */
s32 func_00198C78(void *connection, s32 index, s32 client, void *payload) {
    s32 slot = D_001A5CD0.slotByClient[client];

    if ((u32)slot < 8) {
        D_001A5CD0.lastMessage[slot] = D_001A5CD0.time;
    }
    return D_002405E8[6] == 0 ? -1 : D_002405E8[6](connection, index, client, payload);
}
/* localdecomp:end func_00198C78 */

/* localdecomp:start func_00198CD8 */
s32 func_00198CD8(void *connection, s32 index, s32 client, void *payload) {
    s32 slot = D_001A5CD0.slotByClient[client];

    if ((u32)slot < 8) {
        D_001A5CD0.lastMessage[slot] = D_001A5CD0.time;
    }
    return D_002405E8[7] == 0 ? -1 : D_002405E8[7](connection, index, client, payload);
}
/* localdecomp:end func_00198CD8 */

/* localdecomp:start func_00198D38 */
s32 func_00198D38(void *connection, s32 index, s32 client, void *payload) {
    s32 slot = D_001A5CD0.slotByClient[client];

    if ((u32)slot < 8) {
        D_001A5CD0.lastMessage[slot] = D_001A5CD0.time;
    }
    return D_002405E8[8] == 0 ? -1 : D_002405E8[8](connection, index, client, payload);
}
/* localdecomp:end func_00198D38 */

/* Channel 9 also records the last player state and the host heartbeat. */
/* localdecomp:start func_00198D98 */
s32 func_00198D98(void *connection, s32 index, s32 client, void *payload) {
    s32 slot = D_001A5CD0.slotByClient[client];

    if ((u32)slot < 8) {
        D_001A5CD0.lastMessage[slot] = D_001A5CD0.time;
        D_001A5CD0.lastState[slot] = D_001A5CD0.time;
        D_001A5CD0.lastHost = D_001A5CD0.time;
    }
    return D_002405E8[9] == 0 ? -1 : D_002405E8[9](connection, index, client, payload);
}
/* localdecomp:end func_00198D98 */

/* localdecomp:start func_00198E10 */
s32 func_00198E10(void *connection, s32 index, s32 client, void *payload) {
    s32 slot = D_001A5CD0.slotByClient[client];

    if ((u32)slot < 8) {
        D_001A5CD0.lastMessage[slot] = D_001A5CD0.time;
    }
    return D_002405E8[10] == 0 ? -1 : D_002405E8[10](connection, index, client, payload);
}
/* localdecomp:end func_00198E10 */

/* localdecomp:start func_00198E70 */
s32 func_00198E70(void *connection, s32 index, s32 client, void *payload) {
    s32 slot = D_001A5CD0.slotByClient[client];

    if ((u32)slot < 8) {
        D_001A5CD0.lastMessage[slot] = D_001A5CD0.time;
    }
    return D_002405E8[11] == 0 ? -1 : D_002405E8[11](connection, index, client, payload);
}
/* localdecomp:end func_00198E70 */

/* localdecomp:start func_00198ED0 */
s32 func_00198ED0(void *connection, s32 index, s32 client, void *payload) {
    s32 slot = D_001A5CD0.slotByClient[client];

    if ((u32)slot < 8) {
        D_001A5CD0.lastMessage[slot] = D_001A5CD0.time;
    }
    return D_002405E8[12] == 0 ? -1 : D_002405E8[12](connection, index, client, payload);
}
/* localdecomp:end func_00198ED0 */

/* localdecomp:start func_00198F30 */
s32 func_00198F30(void *connection, s32 index, s32 client, void *payload) {
    s32 slot = D_001A5CD0.slotByClient[client];

    if ((u32)slot < 8) {
        D_001A5CD0.lastMessage[slot] = D_001A5CD0.time;
    }
    return D_002405E8[13] == 0 ? -1 : D_002405E8[13](connection, index, client, payload);
}
/* localdecomp:end func_00198F30 */

/* localdecomp:start func_00198F90 */
s32 func_00198F90(void *connection, s32 index, s32 client, void *payload) {
    s32 slot = D_001A5CD0.slotByClient[client];

    if ((u32)slot < 8) {
        D_001A5CD0.lastMessage[slot] = D_001A5CD0.time;
    }
    return D_002405E8[14] == 0 ? -1 : D_002405E8[14](connection, index, client, payload);
}
/* localdecomp:end func_00198F90 */

/* localdecomp:start func_00198FF0 */
s32 func_00198FF0(void *connection, s32 index, s32 client, void *payload) {
    s32 slot = D_001A5CD0.slotByClient[client];

    if ((u32)slot < 8) {
        D_001A5CD0.lastMessage[slot] = D_001A5CD0.time;
    }
    return D_002405E8[15] == 0 ? -1 : D_002405E8[15](connection, index, client, payload);
}
/* localdecomp:end func_00198FF0 */
