#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_network.h"
#include "structs/globals_ui.h"
#include "structs/mp_match.h"

extern void *mp_lobby_context_us;
extern u8 mp_network_state_us[];
extern long timer_ticks_us(void);
extern long divide_u64_us(long, long);
void *mp_strcpy_us(void *, void *);
long timer_ticks_us(void);
long divide_u64_us(long, long);
void mp_net_pump_us(void);
s32 net_request_check_timeout_us(u8 *);
extern void *mp_strcpy_us(void *, void *);
void dme_get_time_us(void *);
extern void mp_memset_us(void *, s32, s32);
extern void dme_get_time_us(void *);
void mp_memset_us(void *, s32, s32);
extern s32 medius_get_application_id_us(void);
extern void text_to_utf8_n(s32, s32, s32);
extern void mp_net_pump_us(void);
extern s32 net_request_check_timeout_us(u8 *);

/* localdecomp:start func_L39_006D12A8 */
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
    u8 pad34[4];
    s32 *clans;
    u8 pad3C[0x14];
    void *connection;
} CreateLobby;

typedef struct {
    /* 0x00 */ u8 pad0;
    /* 0x01 */ u8 create_pending;
    /* 0x02 */ u8 info_valid;
    /* 0x03 */ u8 info_pending;
    /* 0x04 */ u8 pad4[0xD];
    /* 0x11 */ u8 players_valid;
    /* 0x12 */ u8 unk_12[0xD2];
    /* 0xE4 */ u8 unk_E4[0x10];
} CreateState;

typedef struct {
    u8 name[0x20];
    s32 min_players;
    s32 max_players;
    s32 game_level;
    s32 skill;
    u8 pad30[0x104];
    u8 game_name[0x40];
    s32 rules_set;
    s32 unk_178;
    s32 unk_17C;
    s32 unk_180;
} CreateGameInfo;

typedef struct {
    u8 name[0x140];
    u8 password[0x24];
    s32 max_players;
    s32 min_players;
    s32 game_level;
    s32 skill;
    s32 rules_set;
    s32 unk_178;
    s32 unk_17C;
    s32 unk_180;
    s32 reserved_a;
    s32 reserved_b;
} CreateSettings;


typedef union {
    struct {
        u16 f0;
        u8 pad2[0x13];
        u8 f15[0x13];
        s32 f28;
        s32 f2C;
        s32 f30;
        s32 f34;
        u8 f38[0x40];
        u8 f78[0x40];
        s32 fB8;
        s32 fBC;
        s32 fC0;
        s32 fC4;
        s32 fC8;
        s32 fCC;
        u8 padD0[4];
    } a;
    struct {
        s32 f0;
        s32 f4;
        u8 pad8[0x20];
        u16 f28;
        u16 f2A;
        u16 f2C;
        u16 f2E;
        u8 f30[0x10];
        u8 f40[0x40];
    } b;
} B_006D3A30;

extern struct MpMatchRules mp_match_rules_us __attribute__((section(".sdata")));
__asm__(".extern D_L39_002417C0, 16");
extern struct MpMatchSettings *mp_match_settings_ptr_us;
extern u8 mp_guest_name_format_us[];
extern u8 mp_guest_long_name_format_us[];
__asm__(".extern D_L39_0024D860, 16");
extern u16 mp_game_message_id_us[];
s32 mp_game_request_info_us(u8 *);
s32 mp_game_leave_us(void);

s32 mp_game_settings_extract_request(s32, CreateSettings *);
s32 mp_game_drain_queries_us();
s32 net_get_world_id_us(void);
s32 mp_sprintf_us(u8 *, u8 *, ...);
s32 mp_game_join_us(CreateState *, s32, void *, s32, s32, s32);
s32 net_request_check_timeout_us(u8 *);
s32 medius_get_application_id_us(void);
s32 mp_strlen_us(void *);
s32 medius_send_game_create_us(void *, void *, s32);
void mp_game_create_reply_us();
void mp_net_pump_us(void);
void net_set_world_status_us(s32);
void net_request_world_report_us(void);
s32 net_join_session_us(void);
void dme_send_app_us(s32, s32, s32, s32, s32, void *);
void net_prepare_world_report_us(CreateSettings *, s32, s32, s32, s32, s32, s32, s32, s32);
s32 net_send_world_report_us(s32);
s32 mp_strcmp_us(void *, void *);
void net_start_voice_timer_us(s32);
void voice_set_team_route_us(s32);

/* Create and join a world, publish its settings and wait for matching game details. Return 1 on
   success or 0 after a failed setup. */
s32 mp_game_create_us(CreateState *game, CreateSettings *request, s32 local_players, s32 arg3) {
    CreateLobby *g;
    CreateLobby *h;
    struct MpNetworkState *p;
    CreateGameInfo *ent;
    void *name;
    u8 *q;
    s32 ok;
    s32 i;
    s32 handle;
    u16 x;
    u16 y;
    B_006D3A30 buf;

    ok = mp_game_drain_queries_us(game);
    if (ok == 0) {
        return 0;
    }
    game->info_valid = 0;
    game->players_valid = 0;
    h = mp_lobby_context_us;
    mp_match_rules_us.game_mode_ = mp_game_settings_extract_request(0x11, request);
    mp_match_rules_us.rules_set = mp_game_settings_extract_request(0xC, request);
    mp_match_rules_us.option22 = mp_game_settings_extract_request(0x16, request);
    if (mp_match_rules_us.rules_set == 2) {
        arg3 = *h->clans != mp_game_settings_extract_request(0xD, request);
    }
    g = mp_lobby_context_us;
    name = g->connection;
    mp_memset_us(&buf, 0, 0xD4);
    buf.a.f28 = medius_get_application_id_us();
    buf.a.f34 = request->game_level;
    buf.a.fCC = ((struct MpNetworkState *)mp_network_state_us)->connect_mode ? 4 : 0;
    text_to_utf8_n((s32)buf.a.f38, (s32)request, mp_strlen_us(request));
    text_to_utf8_n((s32)buf.a.f78, (s32)request->password, mp_strlen_us(request->password));
    buf.a.fC0 = request->unk_178;
    buf.a.fC4 = request->unk_17C;
    buf.a.fC8 = request->unk_180;
    buf.a.f30 = request->max_players;
    buf.a.f2C = request->min_players;
    buf.a.fB8 = request->skill;
    buf.a.fBC = request->rules_set;
    mp_strcpy_us(buf.a.f15, name);
    buf.a.f0 = mp_game_message_id_us[0];
    game->create_pending = 1;
    g->pending = 1;
    g->started_at = (s32)divide_u64_us(timer_ticks_us(), 0x24000);
    if (medius_send_game_create_us(&buf, mp_game_create_reply_us, 0) != 0) {
        game->create_pending = 0;
        g->error = 0x29;
        if (g->first_error == 0) {
            g->first_error = 0x29;
        }
        return 0;
    }
    while (game->create_pending != 0) {
        g->pumping = 1;
        mp_net_pump_us();
        g->pumping = 0;
        if (net_request_check_timeout_us((u8 *)g) == 0) {
            ok = 0;
            break;
        }
    }
    g->pending = 0;
    game->create_pending = 0;
    if (g->error != 0) {
        ok = 0;
    }
    g->error = 0;
    if (ok == 0) {
        goto fail;
    }
    ok = mp_game_join_us(game, net_get_world_id_us(), request->password, local_players, arg3, buf.a.fCC);
    if (ok == 0) {
        goto fail;
    }
    p = (struct MpNetworkState *)mp_network_state_us;
    net_set_world_status_us(1);
    net_request_world_report_us();
    p->local_count = local_players;
    p->player_count = local_players;
    p->max_players = request->max_players;
    p->team = arg3;
    p->reserved_a = request->reserved_a;
    p->reserved_b = request->reserved_b;
    p->initial_a = request->reserved_a;
    p->initial_b = request->reserved_b;
    p->level = mp_game_settings_extract_request(0x10, request) + 0x27;
    mp_strcpy_us(p->password, request->password);
    if (mp_match_settings_ptr_us != 0) {
        mp_match_settings_ptr_us->level = p->level;
    }
    if (p->game_flag != 0) {
        if (net_join_session_us() != 0) {
            ok = 0;
        }
    }
    if (ok == 0) {
        goto fail;
    }
    q = p->name;
    buf.b.f4 = *h->account;
    buf.b.f0 = p->local_count;
    y = p->skin;
    x = p->team;
    buf.b.f28 = x;
    buf.b.f2A = x;
    buf.b.f2C = y;
    buf.b.f2E = y;
    mp_strcpy_us(buf.b.f30, q);
    if ((u32)mp_strlen_us(q) < 0xA) {
        mp_sprintf_us(buf.b.f40, mp_guest_name_format_us, q, 2);
    } else {
        mp_sprintf_us(buf.b.f40, mp_guest_long_name_format_us, q, 2);
    }
    dme_send_app_us(0x50, ((struct MpNetworkState *)mp_network_state_us)->connection, -1, mp_match_rules_us.join_message, 0x58, &buf);
    net_prepare_world_report_us(request, request->min_players, request->max_players, request->game_level, request->skill, request->rules_set, request->unk_178, request->unk_17C, request->unk_180);
    dme_get_time_us(&handle);
    ok = net_send_world_report_us(handle);
    if (ok == 0) {
        goto fail;
    }
    ent = game->info_valid ? (CreateGameInfo *)(game->unk_E4) : 0;
    i = 0;
    text_to_utf8_n((s32)&buf, (s32)request, mp_strlen_us(request));
    while (ent == 0 || mp_strcmp_us(ent->game_name, &buf) != 0) {
        i++;
        if (game->info_pending == 0) {
            ok = mp_game_request_info_us((u8 *)game);
        } else {
            h->pending = 1;
            h->started_at = (s32)divide_u64_us(timer_ticks_us(), 0x24000);
        }
        while (game->info_pending != 0) {
            h->pumping = 1;
            mp_net_pump_us();
            h->pumping = 0;
            if (net_request_check_timeout_us((u8 *)h) == 0) {
                ok = 0;
                break;
            }
        }
        h->pending = 0;
        ent = game->info_valid ? (CreateGameInfo *)(game->unk_E4) : 0;
        if (ent != 0 && (ent->unk_180 != request->unk_180 || ent->unk_17C != request->unk_17C
                || ent->unk_178 != request->unk_178 || ent->skill != request->skill
                || ent->rules_set != request->rules_set || ent->game_level != request->game_level
                || ent->min_players != request->min_players || ent->max_players != request->max_players)) {
            ent = 0;
        }
        if (i >= 0x15) {
            h->error = 2;
            if (h->first_error == 0) {
                h->first_error = 2;
            }
            ok = 0;
            break;
        }
    }
    if (ok == 0) {
fail:
        ((s32 (*)(CreateState *))mp_game_leave_us)(game);
        return ok;
    }
    net_start_voice_timer_us(6);
    voice_set_team_route_us(1);
    return ok;
}
/* localdecomp:end func_L39_006D12A8 */
