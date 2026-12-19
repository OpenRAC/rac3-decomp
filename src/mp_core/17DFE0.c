#include "structs/mp_dme_item.h"
#include "structs/mp_dme_transport.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0017DFE0 */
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

extern s16 D_001A30D8_0017E480;
extern void *D_001A30DC;
extern s16 D_001A30E0;
extern s32 D_001A310C;
extern void *func_0011D380(void *, const void *, u32);
extern s32 func_0014DD58(ConnectInfo *);
extern s32 func_0014ADD0(void *, void *);
extern void func_0017DDC0(LobbyEventCallback, void *);
extern void func_0017DDF8(void);
/* Called without arguments here, so no prototype (17DD30.c passes the connection). */
extern void func_0017FCB0();
extern void func_0017DD30();

/* Join the lobby: -15 when the lobby layer is not up, -17 when a connection is already open;
   otherwise connect with the caller's target, callbacks and voice settings. On success the
   connection goes to *result (and becomes the current one unless the caller handles events). */
s32 func_0017DFE0(LobbyConfig_17DFE0 *config, LobbyResult_17DFE0 *result, void *user) {
    ConnectInfo info;
    ConnectResult connected;
    s32 status;

    if (D_001A30D8_0017E480 != 1) {
        result->connection = 0;
        result->status = -15;
        return -15;
    }
    if (D_001A30DC != 0) {
        result->connection = 0;
        result->status = -17;
        return -17;
    }
    func_0014DD58(&info);
    func_0011D380(&info.target, &config->target, sizeof(info.target));
    info.capacity = config->capacity;
    if (config->onEvent != 0) {
        func_0017DDC0(config->onEvent, user);
        info.onReady = (void (*)(ConnectEvent *))func_0017DD30;
    } else {
        func_0017DDC0(0, 0);
    }
    info.onConnect = config->onConnect;
    info.onDisconnect = config->onDisconnect;
    func_0011D380(&info.voice, &config->voice, sizeof(info.voice));
    status = func_0014ADD0(&info, &connected);
    if (status != 0) {
        D_001A310C = status;
        result->connection = connected.connection;
        result->status = -2;
        func_0017DDF8();
        return -2;
    }
    if (config->onEvent == 0) {
        D_001A30DC = connected.connection;
        if (D_001A30E0 == 1) {
            func_0017FCB0();
        }
    }
    result->connection = connected.connection;
    result->status = 0;
    return 0;
}
/* localdecomp:end func_0017DFE0 */
