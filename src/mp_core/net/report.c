#include "common.h"
#include "structs/mp_net.h"
#include "structs/mp_net_report.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 net_send_player_report(s32, MpPlayerStats *);
extern void net_set_request_status(s32);
extern s32 net_get_request_status(void);
extern void net_refresh_world_report(void);
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad0[0x2D4];
    s32 requestStatus;
    u8 pad2D8[0x47C - 0x2D8];
    u8 reportPlayer;
} RequestSession;

extern RequestSession mp_network_state;

/* localdecomp:start net_set_request_status */
/* net_set_request_status: Save the latest Medius submission or update status for the polling
 * loops. */
void net_set_request_status(s32 status)
{
    mp_network_state.requestStatus = status;
}
/* localdecomp:end net_set_request_status */

/* localdecomp:start net_get_request_status */
/* net_get_request_status: Return the most recently saved Medius status. A nonzero value stops the
 * waiting request. */
s32 net_get_request_status(void)
{
    return mp_network_state.requestStatus;
}
/* localdecomp:end net_get_request_status */

/* localdecomp:start net_request_player_report */
/* net_request_player_report: Mark the player statistics for submission on the next network
 * update. */
void net_request_player_report(void)
{
    mp_network_state.reportPlayer = 1;
}
/* localdecomp:end net_request_player_report */

extern ReportSession mp_network_state_00196218;

typedef struct {
    char key[20];
    s32 world;
    MpPlayerStats stats;
    u8 pad4C[0x118 - 0x4C];
} PlayerReport;

extern void *func_0011D534(void *, s32, s32);
extern s32 medius_get_session_key(char *);
extern s32 net_get_world_id(void);
extern s32 medius_send_player_stats_report(u8 *);
extern void net_set_request_status(s32);
extern s32 net_get_request_status(void);

/* localdecomp:start net_send_player_report */
/* net_send_player_report: Send stats and the session key for the current world and record time in
 * milliseconds. Return 1 if the send succeeded or 0 on error or no world. */
s32 net_send_player_report(s32 time, MpPlayerStats *stats)
{
    PlayerReport report;
    s32 world = net_get_world_id();
    s32 result = 0;

    if (world >= 0) {
        mp_network_state_00196218.playerTime = time;
        mp_network_state_00196218.reportPlayer = 0;
        func_0011D534(&report, 0, sizeof(report));
        medius_get_session_key(report.key);
        report.world = world;
        report.stats = *stats;
        net_set_request_status(medius_send_player_stats_report((u8 *)&report));
        result = !net_get_request_status();
    }
    return result;
}
/* localdecomp:end net_send_player_report */

extern ReportSession mp_network_state_00196218;

extern void *func_0011D534(void *, s32, s32);
extern s32 medius_get_session_key(char *);
extern s32 net_get_world_id(void);
extern s32 net_get_world_status(void);

/* localdecomp:start net_clear_world_stats */
/* net_clear_world_stats: Clear the 256-byte statistics area of the cached world report without
 * changing its settings. */
void net_clear_world_stats(void)
{
    func_0011D534(mp_network_state_00196218.report.stats, 0, sizeof(mp_network_state_00196218.report.stats));
}
/* localdecomp:end net_clear_world_stats */

/* localdecomp:start net_refresh_world_report */
/* net_refresh_world_report: Refresh the session key, world ID and status for the next game report
 * and clear its stats area. */
void net_refresh_world_report(void)
{
    medius_get_session_key(mp_network_state_00196218.report.key);
    mp_network_state_00196218.report.world = net_get_world_id();
    mp_network_state_00196218.report.status = net_get_world_status();
    net_clear_world_stats();
}
/* localdecomp:end net_refresh_world_report */
