#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void net_join_complete(s32 *);
/* --- end of declarations from other files --- */

typedef struct {
    s32 uid;
    void *connection;
    s32 client;
    u8 pad0C[0x120 - 0xC];
    s32 state;
    u8 pad124[8];
    s32 count;
    u8 pad130[0x148 - 0x130];
    s32 clients[8];
    u8 pad168[0x6AD - 0x168];
    u8 indices[8];
} JoinSession;

extern JoinSession mp_network_state;
extern s32 dme_my_index(s32 *, void *);

/* localdecomp:start net_join_complete */
/* net_join_complete: Check the join result in status. On success append the assigned local client
 * and record its slot. Select state 10 for success or 11 for failure. */
void net_join_complete(s32 *status)
{
    if (!status || *status) {
        mp_network_state.state = 11;
        return;
    }
    if (dme_my_index(&mp_network_state.client, mp_network_state.connection)) {
        mp_network_state.state = 11;
        return;
    }
    mp_network_state.state = 10;
    mp_network_state.clients[mp_network_state.count] = mp_network_state.client;
    mp_network_state.indices[mp_network_state.client] = mp_network_state.count;
    mp_network_state.count++;
}
/* localdecomp:end net_join_complete */

typedef struct {
    char key[20];
    s32 world;
    s32 players;
    char name[0x40];
    u8 stats[0x100];
    s32 options[8];
    s32 status;
} WorldReport;

typedef struct {
    s32 uid;
    void *connection;
    s32 client;
    u8 pad0C[0x120 - 0xC];
    s32 state;
    u8 pad124[8];
    s32 count;
    s32 playerCount;
    u8 pad134[0x168 - 0x134];
    u8 host;
    u8 changed;
    u8 pad16A[0x47C - 0x16A];
    u8 reportPlayer;
    u8 pad47D[3];
    s32 playerTime;
    u8 reportWorld;
    u8 pad485[3];
    s32 worldTime;
    WorldReport report;
} ReportSession;

extern ReportSession mp_network_state_00196038;


typedef struct {
    char key[20];
    s32 world;
    char name[64];
    char password[32];
    s32 reason;
} LeaveReport;

extern s32 net_world_reporting_enabled(void);
extern void net_refresh_world_report(void);
extern s32 medius_send_game_report(WorldReport *);
extern s32 medius_send_game_leave_report(u8 *);
extern s32 medius_get_session_key(char *);
extern s32 net_get_world_id(void);
extern void net_stop_voice_timer(void);
extern s32 dme_leave(void *);
extern s32 dme_disconnect(void *);
extern s32 net_is_keeping_client(void);
extern void net_reset_player_slots(void);
extern void net_clear_report_times(void);
extern void net_set_request_status(s32);
extern s32 net_get_request_status(void);

/* localdecomp:start net_leave_session */
/* net_leave_session: Send the host's final world and leave reports where applicable. Stop voice,
 * leave the joined connection and reset the session to state 5. */
void net_leave_session(void)
{
    LeaveReport leave;

    if (net_world_reporting_enabled()) {
        net_refresh_world_report();
        mp_network_state_00196038.report.status = 3;
        net_set_request_status(medius_send_game_report(&mp_network_state_00196038.report));
        net_get_request_status();
        /* Send a normal leave with an empty game name and password. */
        leave.reason = 0;
        leave.password[0] = 0;
        leave.name[0] = 0;
        medius_get_session_key(leave.key);
        leave.world = net_get_world_id();
        net_set_request_status(medius_send_game_leave_report((u8 *)&leave));
        net_get_request_status();
    }
    net_stop_voice_timer();
    if (mp_network_state_00196038.state == 10) {
        dme_leave(mp_network_state_00196038.connection);
        dme_disconnect(mp_network_state_00196038.connection);
        mp_network_state_00196038.host = 0;
        mp_network_state_00196038.state = 5;
        mp_network_state_00196038.changed = 0;
        if (!net_is_keeping_client()) {
            mp_network_state_00196038.client = -1;
        }
        mp_network_state_00196038.connection = 0;
        mp_network_state_00196038.uid = 1;
        mp_network_state_00196038.count = 0;
        mp_network_state_00196038.playerCount = 0;
        if (!net_is_keeping_client()) {
            net_reset_player_slots();
        }
        net_clear_report_times();
    }
}
/* localdecomp:end net_leave_session */
