#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/gameplay_types.h"
#include "structs/globals_network.h"

void *mp_strcpy_us(void *, void *);
extern void text_to_utf8_n(s32, s32, s32);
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

/* localdecomp:start func_L39_006CCE20 */
typedef struct {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u8 unk_02[0x13];
    /* 0x15 */ u8 unk_15[0x13];
    /* 0x28 */ s32 message_id;
    /* 0x2C */ char _p2C[0xF4 - 0x2C];
} EditMessageRequest;
typedef struct {
    char _p0[0x84];
    u8 edit_pending;
    char _p85[0x88 - 0x85];
    s32 edit_status;
    char _p8C[0x3EC - 0x8C];
    u8 messages_active;
    char _p3ED[0x3F4 - 0x3ED];
    u8 messages_pending;
} EditMessageState;

s32 medius_send_clan_message_edit_us(void *, void *, s32);
s32 mp_clan_request_messages_us(u8 *);
__asm__(".extern D_L39_0024D860, 16");
extern u8 mp_game_request_info_callback[];

/* same shape as `mp_session_close_session` */
/* Starts a request with a local record built from a name and two arguments, then loops calling the
 * pump functions until it finishes or fails, returning 1 on success or 0 on failure (setting the
 * error value 0x1E). */
s32 mp_clan_edit_message_us(EditMessageState *clan, s32 message_id, void *message) {
    EditMessageRequest loc;
    LoginLobby *g;
    struct MpNetworkState *p;
    s32 r;
    s32 code;
    void *name;

    g = mp_lobby_context_us;
    name = (void *)g->connection;
    loc.unk_00 = mp_clan_message_id_us[0];
    mp_strcpy_us(loc.unk_15, name);
    loc.message_id = message_id;
    text_to_utf8_n((s32)(loc._p2C), (s32)message, 0xC8);
    clan->edit_pending = 1;
    g->pending = 1;
    r = 1;
    g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(medius_send_clan_message_edit_us(&loc, mp_game_request_info_callback, 0));
    p = (struct MpNetworkState *)mp_network_state_us;
    while (clan->edit_pending != 0) {
        if (net_get_request_status_us() != 0 || p->error != 0) {
            g->error = 0x1E;
            if (g->first_error == 0) {
                g->first_error = 0x1E;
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
    clan->edit_pending = 0;
    if (r != 0) {
        if (clan->edit_status == -0x3DE) {
            g->error = 0x23;
            if (g->first_error == 0) {
                g->first_error = 0x23;
            }
            r = 0;
        } else if (clan->edit_status != 0) {
            g->error = 0x1E;
            if (g->first_error == 0) {
                g->first_error = 0x1E;
            }
            r = 0;
        }
    }
    if (r != 0 && clan->messages_active != 0 && clan->messages_pending == 0) {
        r = mp_clan_request_messages_us((u8 *)clan);
    }
    return r;
}
/* localdecomp:end func_L39_006CCE20 */
