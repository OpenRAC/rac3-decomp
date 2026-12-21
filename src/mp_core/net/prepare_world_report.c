#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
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

extern void *func_0011D534(void *, s32, s32);
extern char *func_001206F4(char *, const char *);
extern s32 net_get_world_id(void);
extern s32 net_get_world_status(void);

/* localdecomp:start net_prepare_world_report */
/* net_prepare_world_report: Initialize a one-player world report for name and copy the eight
 * lobby options in wire order. */
void net_prepare_world_report(char *name, s32 option0, s32 option1, s32 option2, s32 option3, s32 option4, s32 option5, s32 option6, s32 option7)
{
    func_0011D534(&mp_network_state.report, 0, sizeof(mp_network_state.report));
    mp_network_state.report.world = net_get_world_id();
    mp_network_state.report.players = 1;
    func_001206F4(mp_network_state.report.name, name);
    mp_network_state.report.options[0] = option0;
    mp_network_state.report.options[1] = option1;
    mp_network_state.report.options[2] = option2;
    mp_network_state.report.options[3] = option3;
    mp_network_state.report.options[4] = option4;
    mp_network_state.report.options[5] = option5;
    mp_network_state.report.options[6] = option6;
    mp_network_state.report.options[7] = option7;
    mp_network_state.report.status = net_get_world_status();
}
/* localdecomp:end net_prepare_world_report */

typedef struct {
    u8 pad0[0x484];
    u8 reportWorld;
} WorldSession;

extern WorldSession mp_network_state_00196468;

/* localdecomp:start net_request_world_report */
/* net_request_world_report: Flag the current world for a report after membership or settings
 * change. */
void net_request_world_report(void)
{
    mp_network_state_00196468.reportWorld = 1;
}
/* localdecomp:end net_request_world_report */
