#include "structs/mp_net.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 net_channel_recv_0(void *connection, s32 index, s32 client, void *payload);
extern s32 net_channel_recv_1(void *connection, s32 index, s32 client, void *payload);
extern s32 net_channel_recv_2(void *connection, s32 index, s32 client, void *payload);
extern s32 net_channel_recv_3(void *connection, s32 index, s32 client, void *payload);
extern s32 net_channel_recv_4(void *connection, s32 index, s32 client, void *payload);
extern s32 net_channel_recv_5(void *connection, s32 index, s32 client, void *payload);
extern s32 net_channel_recv_6(void *connection, s32 index, s32 client, void *payload);
extern s32 net_channel_recv_7(void *connection, s32 index, s32 client, void *payload);
extern s32 net_channel_recv_8(void *connection, s32 index, s32 client, void *payload);
extern s32 net_channel_recv_9(void *connection, s32 index, s32 client, void *payload);
extern s32 net_channel_recv_10(void *connection, s32 index, s32 client, void *payload);
extern s32 net_channel_recv_11(void *connection, s32 index, s32 client, void *payload);
extern s32 net_channel_recv_12(void *connection, s32 index, s32 client, void *payload);
extern s32 net_channel_recv_13(void *connection, s32 index, s32 client, void *payload);
extern s32 net_channel_recv_14(void *connection, s32 index, s32 client, void *payload);
extern s32 net_channel_recv_15(void *connection, s32 index, s32 client, void *payload);
/* --- end of declarations from other files --- */

extern MpNetworkState mp_network_state;

/* The DME dispatcher passes the message body in a3. Each channel updates
 * the clock for a known slot and forwards all four arguments to the map. */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);

/* localdecomp:start net_channel_recv_0 */
/* net_channel_recv_0: Stamp the last message time for a valid client slot. Pass connection,
 * index, client and payload to channel 0. Return its handler result or -1 if unset. */
s32 net_channel_recv_0(void *connection, s32 index, s32 client, void *payload) {
    s32 slot = mp_network_state.slotByClient[client];

    if ((u32)slot < 8) {
        mp_network_state.lastMessage[slot] = mp_network_state.time;
    }
    return net_app_handlers[0] == 0 ? -1 : net_app_handlers[0](connection, index, client, payload);
}
/* localdecomp:end net_channel_recv_0 */

/* localdecomp:start net_channel_recv_1 */
/* net_channel_recv_1: Stamp the last message time for a valid client slot. Pass connection,
 * index, client and payload to channel 1. Return its handler result or -1 if unset. */
s32 net_channel_recv_1(void *connection, s32 index, s32 client, void *payload) {
    s32 slot = mp_network_state.slotByClient[client];

    if ((u32)slot < 8) {
        mp_network_state.lastMessage[slot] = mp_network_state.time;
    }
    return net_app_handlers[1] == 0 ? -1 : net_app_handlers[1](connection, index, client, payload);
}
/* localdecomp:end net_channel_recv_1 */

/* localdecomp:start net_channel_recv_2 */
/* net_channel_recv_2: Stamp the last message time for a valid client slot. Pass connection,
 * index, client and payload to channel 2. Return its handler result or -1 if unset. */
s32 net_channel_recv_2(void *connection, s32 index, s32 client, void *payload) {
    s32 slot = mp_network_state.slotByClient[client];

    if ((u32)slot < 8) {
        mp_network_state.lastMessage[slot] = mp_network_state.time;
    }
    return net_app_handlers[2] == 0 ? -1 : net_app_handlers[2](connection, index, client, payload);
}
/* localdecomp:end net_channel_recv_2 */

/* localdecomp:start net_channel_recv_3 */
/* net_channel_recv_3: Stamp the last message time for a valid client slot. Pass connection,
 * index, client and payload to channel 3. Return its handler result or -1 if unset. */
s32 net_channel_recv_3(void *connection, s32 index, s32 client, void *payload) {
    s32 slot = mp_network_state.slotByClient[client];

    if ((u32)slot < 8) {
        mp_network_state.lastMessage[slot] = mp_network_state.time;
    }
    return net_app_handlers[3] == 0 ? -1 : net_app_handlers[3](connection, index, client, payload);
}
/* localdecomp:end net_channel_recv_3 */

/* localdecomp:start net_channel_recv_4 */
/* net_channel_recv_4: Stamp the last message time for a valid client slot. Pass connection,
 * index, client and payload to channel 4. Return its handler result or -1 if unset. */
s32 net_channel_recv_4(void *connection, s32 index, s32 client, void *payload) {
    s32 slot = mp_network_state.slotByClient[client];

    if ((u32)slot < 8) {
        mp_network_state.lastMessage[slot] = mp_network_state.time;
    }
    return net_app_handlers[4] == 0 ? -1 : net_app_handlers[4](connection, index, client, payload);
}
/* localdecomp:end net_channel_recv_4 */

/* localdecomp:start net_channel_recv_5 */
/* net_channel_recv_5: Stamp the last message time for a valid client slot. Pass connection,
 * index, client and payload to channel 5. Return its handler result or -1 if unset. */
s32 net_channel_recv_5(void *connection, s32 index, s32 client, void *payload) {
    s32 slot = mp_network_state.slotByClient[client];

    if ((u32)slot < 8) {
        mp_network_state.lastMessage[slot] = mp_network_state.time;
    }
    return net_app_handlers[5] == 0 ? -1 : net_app_handlers[5](connection, index, client, payload);
}
/* localdecomp:end net_channel_recv_5 */

/* localdecomp:start net_channel_recv_6 */
/* net_channel_recv_6: Stamp the last message time for a valid client slot. Pass connection,
 * index, client and payload to channel 6. Return its handler result or -1 if unset. */
s32 net_channel_recv_6(void *connection, s32 index, s32 client, void *payload) {
    s32 slot = mp_network_state.slotByClient[client];

    if ((u32)slot < 8) {
        mp_network_state.lastMessage[slot] = mp_network_state.time;
    }
    return net_app_handlers[6] == 0 ? -1 : net_app_handlers[6](connection, index, client, payload);
}
/* localdecomp:end net_channel_recv_6 */

/* localdecomp:start net_channel_recv_7 */
/* net_channel_recv_7: Stamp the last message time for a valid client slot. Pass connection,
 * index, client and payload to channel 7. Return its handler result or -1 if unset. */
s32 net_channel_recv_7(void *connection, s32 index, s32 client, void *payload) {
    s32 slot = mp_network_state.slotByClient[client];

    if ((u32)slot < 8) {
        mp_network_state.lastMessage[slot] = mp_network_state.time;
    }
    return net_app_handlers[7] == 0 ? -1 : net_app_handlers[7](connection, index, client, payload);
}
/* localdecomp:end net_channel_recv_7 */

/* localdecomp:start net_channel_recv_8 */
/* net_channel_recv_8: Stamp the last message time for a valid client slot. Pass connection,
 * index, client and payload to channel 8. Return its handler result or -1 if unset. */
s32 net_channel_recv_8(void *connection, s32 index, s32 client, void *payload) {
    s32 slot = mp_network_state.slotByClient[client];

    if ((u32)slot < 8) {
        mp_network_state.lastMessage[slot] = mp_network_state.time;
    }
    return net_app_handlers[8] == 0 ? -1 : net_app_handlers[8](connection, index, client, payload);
}
/* localdecomp:end net_channel_recv_8 */

/* Channel 9 also records the last player state and the host heartbeat. */
/* localdecomp:start net_channel_recv_9 */
/* net_channel_recv_9: Stamp the last message, state and host times for a valid client slot. Pass
 * connection, index, client and payload to channel 9. Return its handler result or -1 if unset. */
s32 net_channel_recv_9(void *connection, s32 index, s32 client, void *payload) {
    s32 slot = mp_network_state.slotByClient[client];

    if ((u32)slot < 8) {
        mp_network_state.lastMessage[slot] = mp_network_state.time;
        mp_network_state.lastState[slot] = mp_network_state.time;
        mp_network_state.lastHost = mp_network_state.time;
    }
    return net_app_handlers[9] == 0 ? -1 : net_app_handlers[9](connection, index, client, payload);
}
/* localdecomp:end net_channel_recv_9 */

/* localdecomp:start net_channel_recv_10 */
/* net_channel_recv_10: Stamp the last message time for a valid client slot. Pass connection,
 * index, client and payload to channel 10. Return its handler result or -1 if unset. */
s32 net_channel_recv_10(void *connection, s32 index, s32 client, void *payload) {
    s32 slot = mp_network_state.slotByClient[client];

    if ((u32)slot < 8) {
        mp_network_state.lastMessage[slot] = mp_network_state.time;
    }
    return net_app_handlers[10] == 0 ? -1 : net_app_handlers[10](connection, index, client, payload);
}
/* localdecomp:end net_channel_recv_10 */

/* localdecomp:start net_channel_recv_11 */
/* net_channel_recv_11: Stamp the last message time for a valid client slot. Pass connection,
 * index, client and payload to channel 11. Return its handler result or -1 if unset. */
s32 net_channel_recv_11(void *connection, s32 index, s32 client, void *payload) {
    s32 slot = mp_network_state.slotByClient[client];

    if ((u32)slot < 8) {
        mp_network_state.lastMessage[slot] = mp_network_state.time;
    }
    return net_app_handlers[11] == 0 ? -1 : net_app_handlers[11](connection, index, client, payload);
}
/* localdecomp:end net_channel_recv_11 */

/* localdecomp:start net_channel_recv_12 */
/* net_channel_recv_12: Stamp the last message time for a valid client slot. Pass connection,
 * index, client and payload to channel 12. Return its handler result or -1 if unset. */
s32 net_channel_recv_12(void *connection, s32 index, s32 client, void *payload) {
    s32 slot = mp_network_state.slotByClient[client];

    if ((u32)slot < 8) {
        mp_network_state.lastMessage[slot] = mp_network_state.time;
    }
    return net_app_handlers[12] == 0 ? -1 : net_app_handlers[12](connection, index, client, payload);
}
/* localdecomp:end net_channel_recv_12 */

/* localdecomp:start net_channel_recv_13 */
/* net_channel_recv_13: Stamp the last message time for a valid client slot. Pass connection,
 * index, client and payload to channel 13. Return its handler result or -1 if unset. */
s32 net_channel_recv_13(void *connection, s32 index, s32 client, void *payload) {
    s32 slot = mp_network_state.slotByClient[client];

    if ((u32)slot < 8) {
        mp_network_state.lastMessage[slot] = mp_network_state.time;
    }
    return net_app_handlers[13] == 0 ? -1 : net_app_handlers[13](connection, index, client, payload);
}
/* localdecomp:end net_channel_recv_13 */

/* localdecomp:start net_channel_recv_14 */
/* net_channel_recv_14: Stamp the last message time for a valid client slot. Pass connection,
 * index, client and payload to channel 14. Return its handler result or -1 if unset. */
s32 net_channel_recv_14(void *connection, s32 index, s32 client, void *payload) {
    s32 slot = mp_network_state.slotByClient[client];

    if ((u32)slot < 8) {
        mp_network_state.lastMessage[slot] = mp_network_state.time;
    }
    return net_app_handlers[14] == 0 ? -1 : net_app_handlers[14](connection, index, client, payload);
}
/* localdecomp:end net_channel_recv_14 */

/* localdecomp:start net_channel_recv_15 */
/* net_channel_recv_15: Stamp the last message time for a valid client slot. Pass connection,
 * index, client and payload to channel 15. Return its handler result or -1 if unset. */
s32 net_channel_recv_15(void *connection, s32 index, s32 client, void *payload) {
    s32 slot = mp_network_state.slotByClient[client];

    if ((u32)slot < 8) {
        mp_network_state.lastMessage[slot] = mp_network_state.time;
    }
    return net_app_handlers[15] == 0 ? -1 : net_app_handlers[15](connection, index, client, payload);
}
/* localdecomp:end net_channel_recv_15 */
