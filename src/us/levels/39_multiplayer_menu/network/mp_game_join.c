#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/multiplayer_menu_records.h"

extern void *mp_lobby_context_us;
extern u8 mp_network_state_us[];
extern long timer_ticks_us(void);
extern long divide_u64_us(long, long);
extern void net_set_request_status_us(s32);
extern s32 net_get_request_status_us(void);
void *mp_strcpy_us(void *, void *);
long timer_ticks_us(void);
long divide_u64_us(long, long);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);
void mp_net_pump_us(void);
s32 net_request_check_timeout_us(u8 *);
extern void *mp_strcpy_us(void *, void *);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);
extern void mp_memset_us(void *, s32, s32);
void mp_memset_us(void *, s32, s32);
extern void text_to_utf8_n(s32, s32, s32);
extern void mp_net_pump_us(void);
extern s32 net_request_check_timeout_us(u8 *);

/* localdecomp:start func_L39_006D0D50 */
__asm__(".extern D_L39_0024D860, 16");
__asm__(".extern D_L39_002407C8, 16");
typedef struct {
    u8 pad0;
    u8 pending;
    u8 pad2[6];
    s32 started_at;
    u8 padC[4];
    s32 error;
    s32 first_error;
    u8 pad18[4];
    u8 pumping;
    u8 pad1D[0x13];
    s32 *account;
    u8 pad34[0x1C];
    void *connection;
} JoinLobby;
typedef struct {
    u16 unk_00;
    u8 pad2[0x13];
    u8 unk_15[0x13];
    s32 world_id;
    u8 pad2C[4];
    u8 unk_30[0x20];
    s32 join_option;
    u8 pad54[0x70];
} JoinRequest;
typedef struct {
    /* 0x00 */ u8 b[0x20];
} JoinBlock;
typedef struct {
    /* 0x00 */ u8 b[0x10];
} JoinBlock84;
typedef struct {
    s32 local_players;
    s32 unk_04;
    JoinBlock84 unk_08;
    JoinBlock84 unk_18;
    u16 team;
    u16 team2;
    u16 unk_2C;
    u16 unk_2E;
    u8 unk_30[0x10];
    u8 unk_40[0x10];
    u8 unk_50[8];
} JoinRoomRequest;
typedef struct {
    u8 pad0[4];
    s32 unk_04;
    u8 pad8[4];
    s32 local_players;
    u8 pad10[8];
    s32 team;
    s32 unk_1C;
    u8 pad20[0x3E];
    u8 unk_5E[0x22];
    u8 unk_80[8];
    JoinBlock unk_88;
    u8 padA8[0x56];
    u8 unk_FE[0x10];
    u8 pad10E[0x1CE];
    s32 unk_2DC;
    u8 pad2E0[0x350];
    u8 unk_630;
    u8 pad631[3];
    s32 unk_634;
} D_006D34D8;
extern u16 mp_game_message_id_us[];
extern u8 mp_guest_name_format_us[];
extern u8 mp_guest_long_name_format_us[];
extern s32 mp_room_join_message_us;
extern u8 net_game_join_callback_us[];
extern s32 mp_game_drain_queries_us(void *);
extern u32 mp_strlen_us(void *);
extern s32 medius_send_game_join_us(void *, void *, s32);
extern s32 net_connect_target_us(void *);
extern s32 net_join_session_us(void);
extern s32 net_world_reporting_enabled_us(void);
s32 mp_game_leave_us(void);
extern s32 mp_sprintf_us(u8 *, u8 *, ...);
extern s32 mp_game_request_players_us(struct MpGameRecord *);
extern void dme_send_app_us(s32, s32, s32, s32, s32, void *);
extern void net_set_world_id_us(s32);
extern void net_start_voice_timer_us(s32);
extern void voice_set_team_route_us(s32);

/* Mark the network update in progress and return the timeout check. */
static __inline__ s32 pump_006D34D8(JoinLobby *g) {
    g->pumping = 1;
    mp_net_pump_us();
    g->pumping = 0;
    return net_request_check_timeout_us((u8 *)g);
}

/* Join the lobby world and DME session. A guest sends room message 16 and waits for host
   approval. Return 1 on success, 0 on failure. */
s32 mp_game_join_us(struct MpGameRecord *game, s32 world_id, u8 *password, s32 local_players, s32 team, s32 join_option) {
    JoinLobby *g;
    JoinRequest loc;
    JoinRoomRequest msg;
    s32 r;
    u8 *name;

    r = mp_game_drain_queries_us(game);
    if (r == 0) {
        return 0;
    }
    game->unk_02 = 0;
    game->unk_11 = 0;
    g = mp_lobby_context_us;
    mp_memset_us(&loc, 0, sizeof(loc));
    loc.unk_00 = mp_game_message_id_us[0];
    mp_strcpy_us(loc.unk_15, g->connection);
    loc.world_id = world_id;
    text_to_utf8_n((s32)loc.unk_30, (s32)password, mp_strlen_us(password));
    loc.join_option = join_option;
    game->game = 1;
    g->pending = 1;
    g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(medius_send_game_join_us(&loc, net_game_join_callback_us, 0));
    while (game->game != 0) {
        if (net_get_request_status_us() != 0 || ((D_006D34D8 *)mp_network_state_us)->unk_2DC != 0) {
            g->error = 0x28;
            if (g->first_error == 0) {
                g->first_error = 0x28;
            }
            r = 0;
            break;
        }
        if (pump_006D34D8(g) == 0) {
            r = 0;
            break;
        }
    }
    g->pending = 0;
    game->game = 0;
    if (r != 0) {
        if (net_connect_target_us(game->target) != 0) {
            r = 0;
        }
        if (r != 0) {
            ((D_006D34D8 *)mp_network_state_us)->local_players = local_players;
            ((D_006D34D8 *)mp_network_state_us)->team = team;
            if (net_join_session_us() != 0) {
                r = 0;
            }
        }
    }
    if (net_world_reporting_enabled_us() != 0) {
        if (r == 0) {
            ((s32 (*)(u8 *))mp_game_leave_us)(game);
        }
        return r;
    }
    ((D_006D34D8 *)mp_network_state_us)->unk_630 = 1;
    if (r != 0) {
        name = ((D_006D34D8 *)mp_network_state_us)->unk_5E;
        msg.unk_04 = *g->account;
        msg.local_players = ((D_006D34D8 *)mp_network_state_us)->local_players;
        msg.team = ((D_006D34D8 *)mp_network_state_us)->team;
        msg.unk_2C = ((D_006D34D8 *)mp_network_state_us)->unk_1C;
        msg.team2 = ((D_006D34D8 *)mp_network_state_us)->team;
        msg.unk_2E = ((D_006D34D8 *)mp_network_state_us)->unk_1C;
        mp_strcpy_us(msg.unk_30, name);
        mp_strcpy_us(msg.unk_50, ((D_006D34D8 *)mp_network_state_us)->unk_80);
        msg.unk_50[4] = 0;
        if (mp_strlen_us(name) < 10) {
            mp_sprintf_us(msg.unk_40, mp_guest_name_format_us, name, 2);
        } else {
            mp_sprintf_us(msg.unk_40, mp_guest_long_name_format_us, name, 2);
        }
        /* KEPT: the same copy through a field of the network state gives other instructions. */
        msg.unk_08 = *(JoinBlock84 *)&((struct MpNetworkState *)mp_network_state_us)->rating_a[0];
        msg.unk_18 = *(JoinBlock84 *)&((struct MpNetworkState *)mp_network_state_us)->rating_a[4];
        dme_send_app_us(0x50, ((D_006D34D8 *)mp_network_state_us)->unk_04, -1, mp_room_join_message_us, 0x58, &msg);
        net_set_world_id_us(world_id);
        if (r != 0) {
            g->pending = 1;
            g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
            while (((D_006D34D8 *)mp_network_state_us)->unk_630 != 0) {
                if (net_get_request_status_us() != 0 || ((D_006D34D8 *)mp_network_state_us)->unk_2DC != 0) {
                    g->error = 0x28;
                    if (g->first_error == 0) {
                        g->first_error = 0x28;
                    }
                    r = 0;
                    break;
                }
                if (pump_006D34D8(g) == 0) {
                    r = 0;
                    break;
                }
            }
            g->pending = 0;
        }
    }
    ((D_006D34D8 *)mp_network_state_us)->unk_630 = 0;
    if (r != 0) {
        if (((D_006D34D8 *)mp_network_state_us)->unk_634 == 4) {
            g->error = 0x31;
            if (g->first_error == 0) {
                g->first_error = 0x31;
            }
            ((s32 (*)(u8 *))mp_game_leave_us)(game);
            r = 0;
        } else if (((D_006D34D8 *)mp_network_state_us)->unk_634 == 1) {
            g->error = 0x32;
            if (g->first_error == 0) {
                g->first_error = 0x32;
            }
            ((s32 (*)(u8 *))mp_game_leave_us)(game);
            r = 0;
        } else if (((D_006D34D8 *)mp_network_state_us)->unk_634 == 3) {
            g->error = 0x33;
            if (g->first_error == 0) {
                g->first_error = 0x33;
            }
            ((s32 (*)(u8 *))mp_game_leave_us)(game);
            r = 0;
        } else if (((D_006D34D8 *)mp_network_state_us)->unk_634 == 5) {
            g->error = 0x34;
            if (g->first_error == 0) {
                g->first_error = 0x34;
            }
            ((s32 (*)(u8 *))mp_game_leave_us)(game);
            r = 0;
        } else if (((D_006D34D8 *)mp_network_state_us)->unk_634 == 2) {
            r = 0;
        }
        if (r != 0 && game->unk_12 == 0) {
            r = mp_game_request_players_us(game);
        }
    }
    mp_strcpy_us(((D_006D34D8 *)mp_network_state_us)->unk_FE, password);
    if (r == 0) {
        ((s32 (*)(u8 *))mp_game_leave_us)(game);
    } else {
        net_start_voice_timer_us(6);
        voice_set_team_route_us(1);
    }
    return r;
}
/* localdecomp:end func_L39_006D0D50 */
