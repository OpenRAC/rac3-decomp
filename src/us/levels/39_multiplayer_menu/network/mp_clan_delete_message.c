#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/network_types.h"
#include "structs/globals_network.h"

void *mp_strcpy_us(void *, void *);
long timer_ticks_us(void);
long divide_u64_us(long, long);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);
void mp_net_pump_us(void);
s32 net_request_check_timeout_us(u8 *);
extern u8 mp_network_state_us[];
extern void *mp_lobby_context_us;
extern long timer_ticks_us(void);
extern long divide_u64_us(long, long);
extern void *mp_strcpy_us(void *, void *);
extern void net_set_request_status_us(s32);
extern s32 net_get_request_status_us(void);
extern void mp_net_pump_us(void);
extern s32 net_request_check_timeout_us(u8 *);
void *mp_strcpy_us(void *, void *);
long timer_ticks_us(void);
long divide_u64_us(long, long);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);
void mp_net_pump_us(void);
s32 net_request_check_timeout_us(u8 *);
extern u16 mp_clan_message_id_us[];
s32 mp_clan_request_messages_us(u8 *);
s32 mp_clan_request_messages_us(u8 *);

/* localdecomp:start func_L39_006CCFE8 */
typedef struct {
    u8 pad0[0x8C];
    u8 delete_pending;
    u8 pad8D[3];
    s32 delete_status;
    u8 pad94[0x358];
    u8 messages_active;
    u8 pad3ED[7];
    u8 messages_pending;
} DeleteMessageState;
typedef struct {
    u16 unk_00;
    u8 pad2[0x13];
    u8 unk_15[0x13];
    s32 unk_28;
    u8 pad2C[4];
} DeleteMessageRequest;
__asm__(".extern D_L39_0024D860, 16");
extern u8 mp_game_request_players_callback[];
extern s32 medius_send_clan_message_delete_us(void *, u8 *, s32);
extern s32 mp_clan_request_messages_us(u8 *);

/* Starts an asynchronous file operation (builds a request with the file name and a1) and waits for
 * it in a loop with `mp_net_pump_us`, recording error code 0x1F or 0x23 in the global state on
 * failure. Returns 1 on success, else 0. */
s32 mp_clan_delete_message_us(DeleteMessageState *a0, s32 a1) {
    s32 r;
    LogoutLobby *g;
    DeleteMessageRequest buf;
    struct MpNetworkState *p;
    void *n;

    g = mp_lobby_context_us;
    n = g->connection;
    buf.unk_00 = mp_clan_message_id_us[0];
    mp_strcpy_us(buf.unk_15, n);
    buf.unk_28 = a1;
    a0->delete_pending = 1;
    g->pending = 1;
    g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(medius_send_clan_message_delete_us(&buf, mp_game_request_players_callback, 0));
    p = (struct MpNetworkState *)mp_network_state_us;
    r = 1;
    while (a0->delete_pending) {
        if (net_get_request_status_us() != 0 || p->error != 0) {
            g->error = 0x1F;
            if (g->first_error == 0) {
                g->first_error = 0x1F;
            }
            r = 0;
            break;
        }
        g->pumping = 1;
        mp_net_pump_us();
        g->pumping = 0;
        if (!net_request_check_timeout_us((u8 *)g)) {
            r = 0;
            break;
        }
    }
    g->pending = 0;
    a0->delete_pending = 0;
    if (r) {
        if (a0->delete_status == -0x3DE) {
            g->error = 0x23;
            if (g->first_error == 0) {
                g->first_error = 0x23;
            }
            r = 0;
        } else if (a0->delete_status != 0) {
            g->error = 0x1F;
            if (g->first_error == 0) {
                g->first_error = 0x1F;
            }
            r = 0;
        }
        if (r && a0->messages_active != 0 && a0->messages_pending == 0) {
            r = mp_clan_request_messages_us((u8 *)a0);
        }
    }
    return r;
}
/* localdecomp:end func_L39_006CCFE8 */
