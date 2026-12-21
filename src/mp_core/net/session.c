#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 net_stop_session(void);
/* --- end of declarations from other files --- */

typedef struct {
    s32 uid;
    void *connection;
    u8 pad08[0x120 - 8];
    s32 state;
    u8 pad124[8];
    s32 clientCount;
    u8 pad130[0x169 - 0x130];
    u8 changed;
    u8 pad16A[0x638 - 0x16A];
    s16 mapOption;
    u8 pad63A[6];
    s32 requestedBy[8];
    u8 pad660[0x20];
    s32 updatePending;
    u8 pad684[0x7D5 - 0x684];
    u8 nameSaved[8];
    char savedNames[8][16];
    u8 messageReady;
} StartupSession;

extern StartupSession mp_network_state;
extern u8 net_voice_state[] __attribute__((section(".sdata")));
extern struct VoiceCodec *net_voice_codec;
extern struct VoiceCodec *voice_open_network_codec(void);
extern s32 net_reset_voice_settings(s32 *);
extern s32 net_init_headset(void);
extern s32 net_create_voice_thread(void);
extern s32 net_start_dme(void);
extern s32 net_register_handlers(void);

/* localdecomp:start net_start_session */
/* net_start_session: Initialize voice, clear the eight slot requests and start DME. Register
 * channels and objects before entering state 5. Return 0 on success or 1 on failure. */
s32 net_start_session(void)
{
    s32 slot;

    net_voice_codec = voice_open_network_codec();
    net_reset_voice_settings((s32 *)net_voice_state);
    if (net_init_headset()) {
        return 1;
    }
    net_create_voice_thread();
    mp_network_state.uid = 1;
    mp_network_state.connection = 0;
    mp_network_state.clientCount = 0;
    mp_network_state.mapOption = 0;
    mp_network_state.changed = 0;
    for (slot = 0; slot < 8; slot++) {
        mp_network_state.requestedBy[slot] = -1;
        mp_network_state.nameSaved[slot] = 0;
        mp_network_state.savedNames[slot][0] = 0;
    }
    mp_network_state.updatePending = 0;
    mp_network_state.messageReady = 0;
    if (net_start_dme()) {
        return 1;
    }
    mp_network_state.state = 4;
    if (net_register_handlers()) {
        return 1;
    }
    mp_network_state.state = 5;
    return 0;
}
/* localdecomp:end net_start_session */

typedef struct {
    u8 pad0[0x2D4];
    void *requestStatus;
    s32 updateStatus;
    s32 error;
} RequestSession;

extern RequestSession mp_network_state_00198560;

/* localdecomp:start net_clear_status */
/* net_clear_status: Reset the request, update and error slots when tearing down the session. */
void net_clear_status(void)
{
    mp_network_state_00198560.error = 0;
    mp_network_state_00198560.requestStatus = 0;
    mp_network_state_00198560.updateStatus = 0;
}
/* localdecomp:end net_clear_status */

typedef struct {
    s32 uid;
    void *connection;
    s32 client;
    s32 localCount;
    u8 pad10[0x120 - 0x10];
    s32 state;
    u8 pad124[0x168 - 0x124];
    u8 host;
    u8 changed;
} ShutdownSession;

extern ShutdownSession mp_network_state_00198578;
extern struct VoiceCodec *net_voice_codec;
extern void net_destroy_voice_thread(void);
extern s32 net_close_headset(void);
extern void voice_close_network_codec(struct VoiceCodec *);
extern void net_clear_status(void);
extern s32 dme_disconnect(void *);
extern s32 dme_shutdown(void);

/* localdecomp:start net_stop_session */
/* net_stop_session: Shut down voice and the active connection, clear host state and return to
 * state 3 if needed. Return 1 on DME shutdown failure or 0 otherwise. */
s32 net_stop_session(void)
{
    net_destroy_voice_thread();
    net_close_headset();
    voice_close_network_codec(net_voice_codec);
    net_voice_codec = 0;
    net_clear_status();
    if (mp_network_state_00198578.connection) {
        dme_disconnect(mp_network_state_00198578.connection);
        mp_network_state_00198578.connection = 0;
        mp_network_state_00198578.uid = 1;
        mp_network_state_00198578.localCount = 1;
    }
    if (mp_network_state_00198578.state > 3) {
        mp_network_state_00198578.state = 3;
    }
    mp_network_state_00198578.host = 0;
    mp_network_state_00198578.changed = 0;
    return dme_shutdown() != 0;
}
/* localdecomp:end net_stop_session */
