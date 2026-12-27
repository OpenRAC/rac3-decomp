#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/network_types.h"
#include "structs/globals_network.h"

extern void *mp_lobby_context_us;
extern u8 mp_network_state_us[];
extern long timer_ticks_us(void);
extern long divide_u64_us(long, long);
extern void net_set_request_status_us(s32);
extern s32 net_get_request_status_us(void);

/* localdecomp:start func_L39_006CC290 */
typedef struct {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u8 unk_02[0x13];
    /* 0x15 */ u8 unk_15[0x13];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
} RefreshRequest;
typedef struct {
    char _p0[0x30];
    s32 unk_30;
    char _p34[0x104 - 0x34];
    s32 unk_104;
    char _p108[0x190 - 0x108];
} RefreshRecord;
typedef struct {
    char _p0[0x1];
    u8 pending;
    char _p2[0x8 - 0x2];
    s32 started_at;
    char _pC[0x10 - 0xC];
    s32 error;
    s32 first_error;
    char _p18[0x1C - 0x18];
    u8 pumping;
    char _p1D[0x30 - 0x1D];
    s32 *unk_30;
    char _p34[0x44 - 0x34];
    void *unk_44;
    void *players;
    char _p4C[0x50 - 0x4C];
    s32 connection;
} RefreshLobby;
typedef struct {
    char _p0[0x40];
    s32 online;
} RefreshPresence;

__asm__(".extern D_L39_0024D860, 16");
void mp_strncpy_us(s32, s32, s32);
void *mp_strcpy_us(void *, void *);
long timer_ticks_us(void);
long divide_u64_us(long, long);
s32 medius_send_my_clan_us(void *, void *, s32);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);
void mp_net_pump_us(void);
void net_request_player_report_us(void);
s32 net_request_check_timeout_us(u8 *);
s32 mp_ladder_read_stats_us(void *, s32, s32, void *);
void mp_ladder_write_stats_us(void *, s32, void *);
s32 mp_clan_get_opponent(void *, void *, void *);
void mp_clan_set_opponent(void *, s32, s32);
RefreshPresence *mp_player_lookup_account_info_us(void *, s32);
extern u8 D_00197970[];
extern u16 mp_clan_message_id_us[];

/* Menu save-slot routine: starts a request with `medius_send_my_clan_us`, polls it for errors (status 0x14 on
 * failure), then updates the global slot id and flags and the record; returns 1 on success, else 0. */
s32 mp_clan_refresh_us(RefreshMembership *a, s32 arg1) {
    RefreshRequest loc;
    RefreshRecord loc2;
    s32 o1;
    s32 o2;
    RefreshLobby *g;
    s32 r;
    void *name;

    g = mp_lobby_context_us;
    name = (void *)g->connection;
    loc.unk_00 = mp_clan_message_id_us[0];
    mp_strcpy_us(loc.unk_15, name);
    loc.unk_28 = 1;
    loc.unk_2C = 1;
    a->pending = 1;
    g->pending = 1;
    r = 1;
    g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(medius_send_my_clan_us(&loc, D_00197970, 0));
    while (a->pending != 0) {
        if (net_get_request_status_us() != 0 || ((struct MpNetworkState *)mp_network_state_us)->error != 0) {
            g->error = 0x14;
            if (g->first_error == 0) {
                g->first_error = 0x14;
            }
            r = 0;
            break;
        }
        g->pumping = 1;
        mp_net_pump_us();
        g->pumping = 0;
        if (net_request_check_timeout_us((u8 *)g) == 0) {
            r = 0;
            break;
        }
    }
    g->pending = 0;
    a->pending = 0;
    if (a->status >= 2) {
        g->error = 0x14;
        if (g->first_error == 0) {
            g->first_error = 0x14;
        }
        r = 0;
    }
    if (r != 0) {
        s32 id;
        s32 key;

        mp_strncpy_us((s32)(u8 *)&((struct MpNetworkState *)mp_network_state_us)->clan_tag, (s32)a->tag, 4);
        ((struct MpNetworkState *)mp_network_state_us)->unk_81[3] = 0;
        id = a->clan_id;
        key = *((RefreshLobby *)mp_lobby_context_us)->unk_30;
        if (((struct MpNetworkState *)mp_network_state_us)->unk_AC != id || ((struct MpNetworkState *)mp_network_state_us)->unk_A8[1] != a->is_leader || arg1 != 0) {
            ((struct MpNetworkState *)mp_network_state_us)->unk_AC = id;
            ((struct MpNetworkState *)mp_network_state_us)->unk_A8[1] = a->is_leader;
            net_request_player_report_us();
            if (mp_ladder_read_stats_us(((RefreshLobby *)mp_lobby_context_us)->unk_44, key, 0, &loc2) != 0) {
                loc2.unk_30 = id;
                loc2.unk_104 = id;
                mp_ladder_write_stats_us(((RefreshLobby *)mp_lobby_context_us)->unk_44, 0, &loc2);
            }
        }
        if (a->is_leader != 0) {
            a->leader_online = 1;
            if (mp_clan_get_opponent(a, &o1, &o2) == 0 && o1 >= 0) {
                mp_clan_set_opponent(a, -1, -1);
            }
        } else {
            RefreshPresence *e = mp_player_lookup_account_info_us(((RefreshLobby *)mp_lobby_context_us)->players, a->account_id);
            a->leader_online = e != 0 && e->online != 0;
        }
    }
    return r;
}
/* localdecomp:end func_L39_006CC290 */
