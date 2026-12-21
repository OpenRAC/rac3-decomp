#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void net_clear_report_times(void);
extern s32 net_is_keeping_client(void);
extern s32 net_kept_client(void);
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad0[0x480];
    s32 playerTime;
    u8 pad484[4];
    s32 worldTime;
} ReportTimers;

extern ReportTimers mp_network_state;
extern s32 (*net_reservation_callback)(s32);
extern u8 net_keep_client_flag;
extern s32 net_kept_client_id;

/* localdecomp:start net_set_reservation_callback */
/* net_set_reservation_callback: Install the menu callback that looks up an account's slot
 * reservation. Passing null removes it. */
void net_set_reservation_callback(s32 (*callback)(s32))
{
    net_reservation_callback = callback;
}
/* localdecomp:end net_set_reservation_callback */

/* localdecomp:start net_account_reservation */
/* net_account_reservation: Return the reservation for account from the installed callback or 0 if
 * there is none. */
s32 net_account_reservation(s32 account)
{
    s32 result = 0;

    if (net_reservation_callback) {
        result = net_reservation_callback(account);
    }
    return result;
}
/* localdecomp:end net_account_reservation */

/* localdecomp:start net_clear_report_times */
/* net_clear_report_times: Reset both report timestamps after leaving a world or when world
 * reporting is inactive. */
void net_clear_report_times(void)
{
    mp_network_state.worldTime = 0;
    mp_network_state.playerTime = 0;
}
/* localdecomp:end net_clear_report_times */

/* localdecomp:start net_kept_client */
/* net_kept_client: Return the client ID protected from removal during a transition. */
s32 net_kept_client(void)
{
    return net_kept_client_id;
}
/* localdecomp:end net_kept_client */

/* localdecomp:start net_keep_client */
/* net_keep_client: Mark client so a departure preserves its settings and player record during a
 * transition. */
void net_keep_client(s32 client)
{
    net_kept_client_id = client;
    net_keep_client_flag = 1;
}
/* localdecomp:end net_keep_client */

/* localdecomp:start net_clear_kept_client */
/* net_clear_kept_client: End client preservation and reset the stored ID to -1. */
void net_clear_kept_client(void)
{
    net_keep_client_flag = 0;
    net_kept_client_id = -1;
}
/* localdecomp:end net_clear_kept_client */

/* localdecomp:start net_is_keeping_client */
/* net_is_keeping_client: Return the flag that tells leave and cleanup handlers to preserve a
 * client. */
s32 net_is_keeping_client(void)
{
    return net_keep_client_flag;
}
/* localdecomp:end net_is_keeping_client */

/* localdecomp:start net_rating_index */
/* net_rating_index: Convert game mode to a rating slot. Modes 1 and 2 select slots 2 and 1
 * respectively. Other modes use slot 0. */
s32 net_rating_index(s32 mode)
{
    s32 index = 0;

    switch (mode) {
    case 0:
        index = 0;
        break;
    case 1:
        index = 2;
        break;
    case 2:
        index = 1;
        break;
    }
    return index;
}
/* localdecomp:end net_rating_index */
