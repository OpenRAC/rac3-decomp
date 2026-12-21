#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void net_finish_join(void);
/* --- end of declarations from other files --- */

typedef struct {
    s32 uid;
    void *connection;
    s32 client;
    u8 pad0C[0x168 - 0xC];
    u8 host;
    u8 pad169[3];
    s32 hostClient;
    s32 offline;
} HostSession;

extern HostSession mp_network_state;
typedef struct {
    void (*onJoin)(void);
    u8 pad04[0x70 - 4];
    s32 client;
} JoinState;

extern JoinState net_join_state __attribute__((section(".sdata")));
extern s32 net_create_game_settings(void);
extern s32 dme_get_host_index(s32 *, void *);

/* localdecomp:start net_finish_join */
/* net_finish_join: Record the local client and determine who hosts this session. Initialize game
 * settings on the host and run the optional join callback. */
void net_finish_join(void)
{
    net_join_state.client = mp_network_state.client;
    if (mp_network_state.offline == 1) {
        mp_network_state.host = 1;
        net_create_game_settings();
    } else {
        mp_network_state.host = 0;
        dme_get_host_index(&mp_network_state.hostClient, mp_network_state.connection);
        if (mp_network_state.client == mp_network_state.hostClient) {
            mp_network_state.host = 1;
            net_create_game_settings();
        }
    }
    if (net_join_state.onJoin) {
        net_join_state.onJoin();
    }
}
/* localdecomp:end net_finish_join */
