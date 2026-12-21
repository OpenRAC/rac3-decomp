#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 net_send_world_report(s32);
/* --- end of declarations from other files --- */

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
    u8 pad0[0x47C];
    u8 reportPlayer;
    u8 pad47D[3];
    s32 playerTime;
    u8 reportWorld;
    u8 pad485[3];
    s32 worldTime;
    WorldReport report;
} ReportSession;

extern ReportSession mp_network_state;

extern void *net_game_settings;
extern s32 net_world_reporting_enabled(void);
extern void net_refresh_world_report(void);
extern s32 medius_send_game_report(WorldReport *);
extern void net_set_request_status(s32);
extern s32 net_get_request_status(void);

/* localdecomp:start net_send_world_report */
/* net_send_world_report: If world reporting is active, refresh the game report and record time in
 * milliseconds. Return 1 on successful submission or 0 otherwise. */
s32 net_send_world_report(s32 time)
{
    s32 slot;
    s32 result;

    if (net_game_settings) {
        /* PAL visits all eight slots without reading or writing any fields. */
        for (slot = 0; slot < 8; slot++) {
        }
    }
    result = 0;
    if (net_world_reporting_enabled()) {
        mp_network_state.worldTime = time;
        mp_network_state.reportWorld = 0;
        net_refresh_world_report();
        net_set_request_status(medius_send_game_report(&mp_network_state.report));
        result = !net_get_request_status();
    }
    return result;
}
/* localdecomp:end net_send_world_report */
