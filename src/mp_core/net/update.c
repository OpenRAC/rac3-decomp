#include "structs/mp_net.h"
#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void net_ready_stub(void);
/* --- end of declarations from other files --- */

typedef struct {
    s32 uid;
    void *connection;
    s32 client;
    u8 pad0C[0x88 - 0xC];
    MpPlayerStats stats;
    u8 padBC[0x120 - 0xBC];
    s32 state;
    s32 reserved124;
    s32 time;
    s32 clientCount;
    u8 pad130[0x148 - 0x130];
    s32 clients[8];
    u8 host;
    u8 pad169[3];
    s32 hostClient;
    s32 offline;
    u8 pad174[4];
    u8 reset;
    u8 pad179[0x2DC - 0x179];
    s32 error;
    s32 errors;
    u8 active;
    u8 pad2E5;
    u8 updateLobby;
    u8 pad2E7;
    s32 realTime;
    u8 pad2EC[0x47C - 0x2EC];
    u8 reportPlayer;
    u8 pad47D[3];
    s32 playerTime;
    u8 reportWorld;
    u8 pad485[3];
    s32 worldTime;
    u8 pad48C[0x63C - 0x48C];
    s32 stalled;
    u8 pad640[0x68C - 0x640];
    s32 lastReceive[8];
    u8 hostSilent;
    u8 slotByClient[8];
    u8 pad6B5[0x7B0 - 0x6B5];
    s32 lastState[8];
    s32 lastHostMessage;
    u8 reliable;
} Session;

typedef struct {
    s32 size;
    s32 firstConnection;
    struct {
        s32 error;
        s32 detail;
    } event[4];
} NetworkStatus;

typedef struct {
    char id[21];
    char key[17];
} KeepAlive;

typedef struct {
    u8 pad0[12];
    u8 command;
    u8 rest[0x68 - 13];
} MatchMessage;

extern Session mp_network_state;
extern s32 net_pending_removals;
extern s32 net_pending_join_count;
extern u8 net_keep_alive_pending;
extern s32 net_last_probe_time;
extern s32 mp_current_mode;
extern s32 net_app_channel_5;
extern u8 mp_startup_dma_chain[];
extern void net_process_player_removals(void);
extern void dme_get_time(void *);
extern long timer_ticks(void);
extern long func_00130760(long, long);
extern s32 medius_update(void);
extern s32 medius_update_deferred(void);
extern s32 medius_update_no_drop(void);
extern s32 net_session_is_open(void);
extern s32 net_can_report_players(void);
extern s32 net_get_world_id(void);
extern s32 net_world_reporting_enabled(void);
extern s32 net_send_player_report(s32, MpPlayerStats *);
extern s32 net_send_world_report(s32);
extern s32 net_upload_career_stats(u8 *, s32);
extern void net_clear_report_times(void);
extern void voice_before_network_poll(void);
extern s32 net_poll_dme(void);
extern void dme_get_poll_status(NetworkStatus *);
extern void voice_after_network_poll(void);
extern s32 medius_get_session_key(char *);
extern void net_keep_alive_reply(void *, void *);
extern s32 medius_send_keep_alive(u8 *, void (*)(void *, void *), void *);
extern void dme_send_app(s32, void *, s32, s32, s32, void *);
extern void net_update_voice(void);
extern void func_00195438(void *);
extern void net_set_request_status(s32);
extern s32 net_get_request_status(void);

/* Ps2EeAs needs the compiler-declared object sizes before the first access. */
__asm__(".extern net_pending_join_count, 4");
__asm__(".extern net_last_probe_time, 4");

/* localdecomp:start net_update */
/* net_update: Process one network frame. Update the clock, Medius reports, DME errors, peer
 * liveness and voice. Honor a pending reset and return 0. States below 5 skip the update. */
s32 net_update(void)
{
    union {
        struct {
            NetworkStatus status;
            MatchMessage probe __attribute__((aligned(16)));
        } monitor;
        KeepAlive keepAlive;
        MatchMessage reliable;
    } message;
    s32 previousTime;

    if (mp_network_state.state < 5) {
        return 0;
    }
    if (net_pending_removals) {
        net_process_player_removals();
    }
    if (net_pending_join_count) {
        net_pending_join_count = 0;
    }

    previousTime = mp_network_state.time;
    if (mp_network_state.active) {
        dme_get_time(&mp_network_state.time);
        mp_network_state.realTime = (s32)func_00130760(timer_ticks(), 0x24000);
        if (mp_network_state.updateLobby) {
            net_set_request_status(medius_update());
            net_get_request_status();
        } else {
            if (net_session_is_open()) {
                net_set_request_status(medius_update_deferred());
            } else {
                net_set_request_status(medius_update_no_drop());
            }
            net_get_request_status();
        }
        if (net_can_report_players() && net_get_world_id() != -1) {
            /* Send player and world reports every 15 seconds or when requested. */
            if (mp_network_state.time >= mp_network_state.playerTime + 15000 || mp_network_state.reportPlayer) {
                net_send_player_report(mp_network_state.time, &mp_network_state.stats);
            }
            if (net_world_reporting_enabled() &&
                (mp_network_state.time >= mp_network_state.worldTime + 15000 || mp_network_state.reportWorld)) {
                net_send_world_report(mp_network_state.time);
            }
        } else {
            if (mp_network_state.reportPlayer) {
                net_upload_career_stats((u8 *)&mp_network_state.stats, 0);
                mp_network_state.reportPlayer = 0;
            }
            net_clear_report_times();
        }
        if (net_session_is_open()) {
            s32 index;

            voice_before_network_poll();
            net_poll_dme();
            mp_network_state.error = 0;
            message.monitor.status.size = sizeof(message.monitor.status);
            dme_get_poll_status(&message.monitor.status);
            for (index = 0; index < 4; index++) {
                if (message.monitor.status.event[index].error) {
                    mp_network_state.error = message.monitor.status.event[index].error;
                    mp_network_state.errors++;
                }
            }
            if (message.monitor.status.event[3].detail) {
                mp_network_state.error = message.monitor.status.event[3].detail;
            }
            if (!mp_network_state.error) {
                mp_network_state.errors = 0;
            }
            voice_after_network_poll();
        }
    }

    if (!mp_network_state.offline && previousTime >= mp_network_state.time) {
        if (mp_network_state.stalled < 240) {
            mp_network_state.stalled++;
        }
    } else if (--mp_network_state.stalled < 0) {
        mp_network_state.stalled = 0;
    }
    /* Advance by 20 ms offline or after more than 120 stalled updates. */
    if (mp_network_state.offline || mp_network_state.stalled > 120) {
        mp_network_state.time = previousTime + 20;
    }

    if (mp_network_state.connection && mp_network_state.state >= 10) {
        if (!mp_network_state.offline && mp_network_state.clientCount >= 2 && !mp_network_state.host &&
            mp_network_state.time - mp_network_state.lastReceive[mp_network_state.slotByClient[mp_network_state.hostClient]] > 1200) {
            mp_network_state.hostSilent = 1;
        } else {
            mp_network_state.hostSilent = 0;
        }

        if (!mp_network_state.offline && mp_network_state.clientCount >= 2 &&
            /* Request a keep-alive after 1.5 seconds without host traffic. */
            mp_network_state.lastHostMessage < mp_network_state.time - 1500 && !net_keep_alive_pending) {
            message.keepAlive.id[0] = 0;
            medius_get_session_key(message.keepAlive.key);
            if (!medius_send_keep_alive((u8 *)&message.keepAlive, net_keep_alive_reply, 0)) {
                net_keep_alive_pending = 1;
            }
        } else if (mp_network_state.time - 1500 < mp_network_state.lastHostMessage) {
            net_keep_alive_pending = 0;
        }

        if (!mp_current_mode && !mp_network_state.reliable && mp_network_state.time - 200 < previousTime &&
            mp_network_state.clientCount >= 2) {
            s32 useReliable = 1;
            s32 probeNeeded = 0;
            s32 index;

            for (index = 0; index < mp_network_state.clientCount; index++) {
                if (mp_network_state.clients[index] == mp_network_state.client) {
                    continue;
                }
                if (mp_network_state.lastState[index] > mp_network_state.time) {
                    mp_network_state.lastState[index] = mp_network_state.time;
                }
                if (mp_network_state.lastReceive[index] > mp_network_state.time) {
                    mp_network_state.lastReceive[index] = mp_network_state.time;
                }
                if (mp_network_state.lastHostMessage > mp_network_state.time) {
                    mp_network_state.lastHostMessage = mp_network_state.time;
                }
                if (mp_network_state.time - mp_network_state.lastState[index] > 3000) {
                    probeNeeded = 1;
                }
                if (mp_network_state.lastState[index] >= mp_network_state.lastReceive[index] - 10000 ||
                    mp_network_state.lastState[index] == 0) {
                    useReliable = 0;
                    break;
                }
            }
            if (probeNeeded) {
                if (net_last_probe_time < mp_network_state.time - 3000) {
                    /* Command 0x81 probes for state traffic at most once every three seconds. */
                    message.monitor.probe.command = 0x81;
                    if (!mp_network_state.offline) {
                        dme_send_app(mp_network_state.reliable | 0x40, mp_network_state.connection,
                                      -1, net_app_channel_5, sizeof(message.monitor.probe), &message.monitor.probe);
                    }
                    net_last_probe_time = mp_network_state.time;
                } else if (mp_network_state.time < net_last_probe_time) {
                    net_last_probe_time = mp_network_state.time;
                }
            } else {
                net_last_probe_time = 0;
            }
            if (useReliable) {
                /* Command 0x80 tells peers to use reliable delivery, flag 0x40. */
                message.reliable.command = 0x80;
                mp_network_state.reliable = 0x40;
                if (!mp_network_state.offline) {
                    dme_send_app(mp_network_state.reliable, mp_network_state.connection, -1,
                                  net_app_channel_5, sizeof(message.reliable), &message.reliable);
                }
            }
        }
        net_update_voice();
    }
    if (mp_network_state.reset) {
        func_00195438(mp_startup_dma_chain);
        mp_network_state.reset = 0;
    }
    return 0;
}
/* localdecomp:end net_update */

/* localdecomp:start net_ready_stub */
/* net_ready_stub: Empty ready callback supplied when connecting. The wait loop reads connection
 * status directly. */
void net_ready_stub(void)
{
}
/* localdecomp:end net_ready_stub */
