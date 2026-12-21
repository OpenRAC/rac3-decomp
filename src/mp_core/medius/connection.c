#include "common.h"
#include "structs/mp_dme_item.h"
#include "structs/mp_dme_transport.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 medius_send_lobby_message(s32, s32, s32, void *);
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/mp_core/remnants", func_0017DE10);
/* localdecomp:start medius_initialize */
/* The reply handlers a client registers when it connects to the lobby. The
 * callbacks arrive as integers: under type-based aliasing their loads do not
 * wait for the pointer stores, which is how PAL schedules them. */
typedef void (*LobbyCallback_0017DE30)(void *, void *);
typedef struct {
    s32 callback;
    void *context;
} LobbyHandler_0017DE30;

extern s16 medius_initialized;
extern LobbyCallback_0017DE30 medius_reply_callbacks[124];
extern void *medius_reply_contexts[124];
extern void medius_set_address_state(s32 value);
extern s32 medius_register_messages(void);

/* medius_initialize: Install five notice handlers and register lobby messages. Write 0 to result
 * on success or -1 on failure. Return 0, -19 if already initialized or -1 on registration
 * failure. */
s32 medius_initialize(LobbyHandler_0017DE30 *handlers, s32 *result) {
    if (medius_initialized == 1) {
        *result = -1;
        return -19;
    }
    medius_set_address_state(0);
    /* The five slots handle chat, binary messages, a notice, server errors and world changes. */
    medius_reply_callbacks[27] = (LobbyCallback_0017DE30)handlers[0].callback;
    medius_reply_contexts[27] = handlers[0].context;
    medius_reply_callbacks[73] = (LobbyCallback_0017DE30)handlers[1].callback;
    medius_reply_contexts[73] = handlers[1].context;
    medius_reply_callbacks[31] = (LobbyCallback_0017DE30)handlers[2].callback;
    medius_reply_contexts[31] = handlers[2].context;
    medius_reply_callbacks[0] = (LobbyCallback_0017DE30)handlers[3].callback;
    medius_reply_contexts[0] = handlers[3].context;
    medius_reply_callbacks[52] = (LobbyCallback_0017DE30)handlers[4].callback;
    medius_reply_contexts[52] = handlers[4].context;
    if (medius_register_messages() != 0) {
        *result = -1;
        return -1;
    }
    medius_initialized = 1;
    *result = 0;
    return 0;
}
/* localdecomp:end medius_initialize */
LINKER_REMNANT("asm/mp_core/remnants", func_0017DF18);

extern char *func_00120D28(char *, const char *, u32);
extern char medius_session_key[];

/* localdecomp:start medius_get_session_key */
/* medius_get_session_key: Copy the 17-byte session string to key. Return 0 or -11 if unavailable. */
s32 medius_get_session_key(char *key) {
    if (!medius_session_key[0]) {
        return -11;
    }
    func_00120D28(key, medius_session_key, 17);
    return 0;
}
/* localdecomp:end medius_get_session_key */

extern char medius_session_key_0017DF58[17];
extern s16 medius_initialized_0017E480;
extern void *func_0011D534(void *, s32, u32);

LINKER_REMNANT("asm/mp_core/remnants", func_0017DF58);

/* localdecomp:start medius_shutdown */
/* medius_shutdown: Clear the session key and initialization flag. Return 0 or -15 if already
 * inactive. */
s32 medius_shutdown(void) {
    func_0011D534(medius_session_key_0017DF58, 0, sizeof(medius_session_key_0017DF58));
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    medius_initialized_0017E480 = 0;
    return 0;
}
/* localdecomp:end medius_shutdown */

extern void *medius_connection;
extern s32 dme_send_message(s8, void *, s32, s32, s32, s32, void *);

/* localdecomp:start medius_send_lobby_message */
/* medius_send_lobby_message: Send size bytes of payload for message class group and type id to
 * the lobby server. Return the DME send status. */
s32 medius_send_lobby_message(s32 group, s32 id, s32 size, void *payload) {
    /* The lobby server uses destination 0xFFFF. */
    return dme_send_message(0x40, medius_connection, 0xFFFF, group, id, size, payload);
}
/* localdecomp:end medius_send_lobby_message */

/* localdecomp:start medius_connect */
/* What the caller fills in to join a lobby; 0017DFE0 copies it into a ConnectInfo. */
typedef struct {
    ConnectTarget target;
    VoiceConfig voice;
    s32 capacity;
    LobbyEventCallback onEvent;
    void (*onConnect)(DmeClientEvent *);
    void (*onDisconnect)(DmeClientEvent *);
} LobbyConfig_17DFE0;

typedef struct {
    DmeConnection *connection;
    s32 status;
} LobbyResult_17DFE0;

extern s16 medius_initialized_0017E480;
extern void *medius_connection;
extern s16 medius_restore_channel_filter;
extern s32 medius_last_dme_error;
extern void *func_0011D380(void *, const void *, u32);
extern s32 dme_default_connect_info(ConnectInfo *);
extern s32 dme_connect(void *, void *);
extern void medius_set_connection_listener(LobbyEventCallback, void *);
extern void medius_clear_connection_listener(void);
/* Called without arguments here, so no prototype (17DD30.c passes the connection). */
extern void medius_restore_filter();
extern void medius_connection_event();

/* medius_connect: Open the lobby connection from config and bind user to its event callback. With
 * no callback, make the connection current immediately. Write the handle and status to result.
 * Return 0, -15 before initialization, -17 if connected or -2 on failure. */
s32 medius_connect(LobbyConfig_17DFE0 *config, LobbyResult_17DFE0 *result, void *user) {
    ConnectInfo info;
    ConnectResult connected;
    s32 status;

    if (medius_initialized_0017E480 != 1) {
        result->connection = 0;
        result->status = -15;
        return -15;
    }
    if (medius_connection != 0) {
        result->connection = 0;
        result->status = -17;
        return -17;
    }
    dme_default_connect_info(&info);
    func_0011D380(&info.target, &config->target, sizeof(info.target));
    info.capacity = config->capacity;
    if (config->onEvent != 0) {
        medius_set_connection_listener(config->onEvent, user);
        info.onReady = (void (*)(ConnectEvent *))medius_connection_event;
    } else {
        medius_set_connection_listener(0, 0);
    }
    info.onConnect = config->onConnect;
    info.onDisconnect = config->onDisconnect;
    func_0011D380(&info.voice, &config->voice, sizeof(info.voice));
    status = dme_connect(&info, &connected);
    if (status != 0) {
        medius_last_dme_error = status;
        result->connection = connected.connection;
        result->status = -2;
        medius_clear_connection_listener();
        return -2;
    }
    if (config->onEvent == 0) {
        medius_connection = connected.connection;
        if (medius_restore_channel_filter == 1) {
            medius_restore_filter();
        }
    }
    result->connection = connected.connection;
    result->status = 0;
    return 0;
}
/* localdecomp:end medius_connect */

extern s16 medius_initialized_0017E480;
extern void *medius_connection;
extern s32 dme_disconnect(void *);

/* localdecomp:start medius_disconnect */
/* medius_disconnect: Close the lobby handle and forget it. Return 0, -15 before initialization,
 * -16 offline or -3 on disconnect failure. */
s32 medius_disconnect(void) {
    s32 status;

    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    status = dme_disconnect(medius_connection);
    medius_connection = 0;
    return status ? -3 : 0;
}
/* localdecomp:end medius_disconnect */

extern s16 medius_initialized_0017E480;
extern void *medius_connection;
extern s32 medius_expected_fields;
extern s32 medius_received_fields;
extern s32 medius_disconnect_pending;
extern s32 medius_last_dme_error;
extern s32 dme_get_local_time(s32 *time);
extern s32 dme_update(void);
extern s32 medius_flush_game_request(void);
extern s32 dme_disconnect(void *);

/* localdecomp:start medius_update_no_drop */
/* medius_update_no_drop: Refresh time, send deferred requests and poll DME without processing a
 * pending disconnect. Return 0, -15 before initialization or -10 on failure. */
s32 medius_update_no_drop(void) {
    s32 now = 0;
    s32 status;
    s32 pollError;

    dme_get_local_time(&now);
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    status = medius_flush_game_request();
    if (status != 0) {
        return status;
    }
    pollError = dme_update();
    if (pollError == 0) {
        return 0;
    }
    medius_last_dme_error = pollError;
    return -10;
}
/* localdecomp:end medius_update_no_drop */
/* localdecomp:start medius_update */
/* medius_update: Poll DME and disconnect once the received fields match the pending mask. Return
 * 0, -15 before initialization, -10 on update failure or -3 on disconnect failure. */
s32 medius_update(void) {
    s32 now = 0;
    s32 status;
    s32 pollError;

    dme_get_local_time(&now);
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    status = medius_flush_game_request();
    if (status != 0) {
        return status;
    }
    pollError = dme_update();
    /* A pending disconnect waits for every requested field. */
    if (medius_disconnect_pending == 1 && medius_expected_fields == medius_received_fields) {
        medius_disconnect_pending = 0;
        medius_expected_fields = 0;
        medius_received_fields = 0;
        status = dme_disconnect(medius_connection);
        medius_connection = 0;
        return status ? -3 : 0;
    }
    if (pollError == 0) {
        return 0;
    }
    medius_last_dme_error = pollError;
    return -10;
}
/* localdecomp:end medius_update */

extern s16 medius_initialized_0017E480;
extern s32 dme_get_local_time(s32 *);
extern s32 medius_flush_game_request(void);

/* localdecomp:start medius_update_deferred */
/* medius_update_deferred: Refresh time and service deferred requests when the caller polls DME
 * separately. Return 0, -15 before initialization or -10 on failure. */
s32 medius_update_deferred(void) {
    s32 now = 0;

    dme_get_local_time(&now);
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    return medius_flush_game_request();
}
/* localdecomp:end medius_update_deferred */
