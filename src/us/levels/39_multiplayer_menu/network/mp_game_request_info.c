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

/* localdecomp:start func_L39_006D1A00 */
__asm__(".extern D_L39_0024D860, 16");
typedef struct {
    u16 unk_00;
    u8 pad2[0x13];
    u8 unk_15[0x13];
    s32 unk_28;
    u8 pad2C[4];
} RequestInfoRequest;
typedef struct {
    u8 pad0;
    u8 pending;
    u8 pad2[6];
    s32 started_at;
    u8 padC[4];
    s32 error;
    s32 first_error;
    u8 pad18[0x38];
    void *connection;
} RequestInfoLobby;
extern u16 mp_game_message_id_us[];
extern u8 mp_game_request_info_callback_us[];
s32 net_get_world_id_us(void);
extern s32 medius_send_game_info_us(void *, u8 *, s32);

/* Starts a storage-device operation: fills a request record, issues it through `medius_send_game_info_us`, and
 * on error stores error code 0x2E in the global state. Returns 1 on success, else 0. */
s32 mp_game_request_info_us(struct MpGameRequestInfoGame *game) {
    RequestInfoLobby *g;
    s32 r = 1;
    RequestInfoRequest x;

    x.unk_00 = mp_game_message_id_us[0];
    g = mp_lobby_context_us;
    mp_strcpy_us(x.unk_15, g->connection);
    x.unk_28 = net_get_world_id_us();
    game->unk_03 = 1;
    game->unk_0C = divide_u64_us(timer_ticks_us(), 0x24000);
    g->pending = 1;
    g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(medius_send_game_info_us(&x, mp_game_request_info_callback_us, 0));
    if (net_get_request_status_us() != 0) {
        g->error = 0x2E;
        if (g->first_error == 0) {
            g->first_error = 0x2E;
        }
        r = 0;
    }
    g->pending = 0;
    return r;
}
/* localdecomp:end func_L39_006D1A00 */
