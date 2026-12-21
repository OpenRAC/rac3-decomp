#include "common.h"
#include "structs/mp_dme_item.h"
#include "structs/mp_dme.h"
#include "structs/mp_dme_transport.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* net_reset_dma_chain: Called with the startup DMA chain address when the network reset flag is
 * set. The caller ignores any result. */
ASM_FUNC("asm/mp_core/handwritten", func_00195438);
/* localdecomp:start net_connect_target */
typedef struct {
    u8 pad0[4];
    s32 connection;
    u8 pad8[0x118];
    s32 state;
    u8 pad124[0x4C];
    s32 offline;
    u8 pad174[8];
    s32 localWorld;
} ConnectSession;

extern ConnectSession mp_network_state;
extern s32 net_pending_join_count;
extern void *func_0011D534(void *, s32, u32);
extern s32 net_world_reporting_enabled(void);
extern s32 dme_default_connect_info(ConnectInfo *);
extern s32 sce_cd_read_clock(void *clock);
extern void func_0019D500(u32 seed);
extern s32 func_0019D510(void);
extern void net_ready_stub(void);
extern void net_configure_voice();
extern s32 dme_connect(void *, void *);
extern void net_begin_wait(void);
extern s32 func_00127108(s32);
extern void mp_net_pump(void);
extern s32 dme_update(void);
extern s32 dme_connect_status(s32 *out, DmeConnection *connection);

/* net_connect_target: Open an eight-client DME connection to target and poll for completion.
 * Offline and local host paths can skip the connection. Return 0 on success or 1 on failure. */
s32 net_connect_target(ConnectTarget *target)
{
    ConnectInfo info;
    ConnectResult result;
    u8 clock[8];
    s32 connectStatus;
    s32 port;
    s32 updateError;

    if (mp_network_state.offline == 1) {
        mp_network_state.connection = 0;
        mp_network_state.state = 7;
        return 0;
    }
    if (mp_network_state.state >= 10) {
        return 0;
    }
    net_pending_join_count = 0;
    if (net_world_reporting_enabled() != 0 && mp_network_state.localWorld != 0) {
        mp_network_state.state = 7;
        return 0;
    }
    connectStatus = 2;
    mp_network_state.state = 6;
    func_0011D534(&info, 0, sizeof(info));
    func_0011D534(&result, 0, sizeof(result));
    if (dme_default_connect_info(&info) != 0) {
        return 1;
    }
    sce_cd_read_clock(clock);
    func_0019D500((clock[1] << 24 | clock[2] << 16 | clock[3] << 8 | clock[5]) ^ *(volatile s32 *)0x10000800);
    /* Pick a local port from 6500 through 6999. */
    port = func_0019D510() % 500 + 0x1964;
    info.target = *target;
    info.onReady = (void (*)(ConnectEvent *))net_ready_stub;
    info.capacity = 8;
    info.port = port;
    info.onClose = 0;
    info.onConnect = 0;
    info.onDisconnect = 0;
    info.onStatus = 0;
    info.statusUser = 0;
    net_configure_voice(&info.voice);
    if (dme_connect(&info, &result) != 0) {
        return 1;
    }
    net_begin_wait();
    do {
        func_00127108(1000);
        mp_net_pump();
        updateError = dme_update();
        /* Update code 12 is tolerated while the connection is pending. */
        if (updateError != 0 && updateError != 12) {
            mp_network_state.state = 8;
            return 1;
        }
        if (dme_connect_status(&connectStatus, result.connection) != 0) {
            mp_network_state.state = 8;
            return 1;
        }
    } while (connectStatus == 2);
    if (connectStatus != 1) {
        mp_network_state.state = 8;
        return 1;
    }
    mp_network_state.state = 7;
    mp_network_state.connection = (s32)result.connection;
    return 0;
}
/* localdecomp:end net_connect_target */

typedef struct {
    s32 uid;
    void *connection;
    s32 client;
    u8 pad0C[0x5E - 0xC];
    char name[16];
    u8 pad6E[0x120 - 0x6E];
    s32 state;
    u8 pad124[0x48];
    s32 hostClient;
    s32 offline;
    u8 pad174[8];
    s32 localWorld;
    u8 pad180;
    u8 noTimeout;
    u8 pad182[0x68C - 0x182];
    s32 lastReceive[8];
    u8 hostSilent;
    u8 pad6AD[0x7B0 - 0x6AD];
    s32 lastState[8];
    s32 lastHostMessage;
    u8 reliable;
} NetSession;

extern NetSession mp_network_state_00195810;
extern void net_begin_wait(void);
extern void mp_net_pump(void);
extern s32 func_00127108(s32);
extern s32 dme_update(void);

typedef struct {
    s32 version;
    void *connection;
    char name[12];
    s32 joinOption;
    s32 reservedOption;
    s32 type;
    void (*onJoin)(s32 *);
    u8 pad24[4];
    void (*onClient)(void *);
    u8 pad2C[4];
    void (*onHost)(void *);
    u8 pad34[0x48 - 0x34];
} JoinOptions;

extern u8 net_keep_alive_pending;
extern void net_finish_join(void);
extern s32 dme_configure_voice(void *, s32);
extern s32 dme_default_join_options(JoinOptions *);
extern char *func_00120D28(char *, const char *, u32);
extern void net_join_complete(s32 *);
extern void net_client_event(void *);
extern void net_host_event(void *);
extern s32 dme_join(JoinOptions *, void *);
extern s32 net_stop_session(void);
extern s32 dme_set_timeouts(void *, s32, s32);

/* localdecomp:start net_join_session */
/* net_join_session: Clear peer timers and join the current connection. Register client and host
 * callbacks and wait for the assigned client ID. Return 0 on success or 1 on failure. */
s32 net_join_session(void)
{
    JoinOptions options;
    u8 result[16];
    s32 slot;
    s32 updateError;
    s32 sendTimeout;
    s32 receiveTimeout;

    mp_network_state_00195810.reliable = 0;
    mp_network_state_00195810.hostSilent = 0;
    for (slot = 0; slot < 8; slot++) {
        mp_network_state_00195810.lastReceive[slot] = 0;
        mp_network_state_00195810.lastState[slot] = 0;
    }
    net_keep_alive_pending = 0;
    mp_network_state_00195810.lastHostMessage = 0;
    if (mp_network_state_00195810.state >= 10) {
        return 0;
    }
    if (mp_network_state_00195810.offline == 1) {
        mp_network_state_00195810.client = 0;
        mp_network_state_00195810.state = 10;
        mp_network_state_00195810.hostClient = 0;
        net_finish_join();
        return 0;
    }
    dme_configure_voice(mp_network_state_00195810.connection, 0);
    /* The join callback changes pending state 9 to 10 on success or 11 on failure. */
    mp_network_state_00195810.state = 9;
    if (dme_default_join_options(&options)) {
        return 1;
    }
    options.connection = mp_network_state_00195810.connection;
    func_00120D28(options.name, mp_network_state_00195810.name, 12);
    options.joinOption = 3;
    options.type = 2;
    options.reservedOption = 0;
    options.onJoin = net_join_complete;
    options.onClient = net_client_event;
    options.onHost = net_host_event;
    if (dme_join(&options, result)) {
        return 1;
    }
    net_begin_wait();
    do {
        func_00127108(1000);
        mp_net_pump();
        updateError = dme_update();
        if (updateError && updateError != 12) {
            net_stop_session();
            return 1;
        }
    } while (mp_network_state_00195810.state == 9);
    if (mp_network_state_00195810.state != 10) {
        return 1;
    }
    net_finish_join();
    /* Use longer timeouts for a local world. Zero disables both limits. */
    if (mp_network_state_00195810.noTimeout) {
        sendTimeout = 0;
        receiveTimeout = 0;
    } else if (mp_network_state_00195810.localWorld) {
        sendTimeout = 90;
        receiveTimeout = 90;
    } else {
        sendTimeout = 30;
        receiveTimeout = 30;
    }
    return dme_set_timeouts(mp_network_state_00195810.connection, sendTimeout, receiveTimeout) != 0;
}
/* localdecomp:end net_join_session */
