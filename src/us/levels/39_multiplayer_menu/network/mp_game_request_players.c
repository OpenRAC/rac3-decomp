#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"

extern void *mp_lobby_context_us;
extern long timer_ticks_us(void);
extern long divide_u64_us(long, long);
extern void net_set_request_status_us(s32);
extern s32 net_get_request_status_us(void);
void *mp_strcpy_us(void *, void *);
long timer_ticks_us(void);
long divide_u64_us(long, long);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);
extern void *mp_strcpy_us(void *, void *);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);
extern u16 mp_game_message_id_us[];
s32 net_get_world_id_us(void);

/* localdecomp:start func_L39_006D1E30 */
typedef struct RequestPlayersState {
    u8 pad0[0x12];
    u8 players_pending;
    u8 pad13[5];
    s32 player_time;
} RequestPlayersState;
typedef struct S_6D45B8_G {
    u8 pad0[0x10];
    s32 error;
    s32 first_error;
    u8 pad18[0x38];
    s32 connection;
} S_6D45B8_G;
extern u8 mp_game_request_players_callback_us[];
__asm__(".extern D_L39_0024D860, 16");
extern s32 net_get_world_id_us(void);
extern s32 medius_send_game_player_list_us(u16 *, u8 *, s32);

/* Starts an asynchronous file request with the file name and a value from `net_get_world_id_us`, and
 * returns 1, or 0 with error code 0x2F recorded when `net_get_request_status_us` reports an error. */
s32 mp_game_request_players_us(struct MpGameRecord *game) {
    RequestPlayersState *p = (RequestPlayersState *)game;
    S_6D45B8_G *g = mp_lobby_context_us;
    s32 r = 1;
    struct { u16 x[1]; u8 pad2[0x13]; u8 buf[0x13]; s32 v; } l;

    game->unk_D20 = 0;
    l.x[0] = mp_game_message_id_us[0];
    mp_strcpy_us(l.buf, (void *)g->connection);
    l.v = net_get_world_id_us();
    p->players_pending = 1;
    p->player_time = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(medius_send_game_player_list_us(l.x, mp_game_request_players_callback_us, 0));
    if (net_get_request_status_us() != 0) {
        g->error = 0x2F;
        if (g->first_error == 0) {
            g->first_error = 0x2F;
        }
        r = 0;
    }
    return r;
}
/* localdecomp:end func_L39_006D1E30 */
