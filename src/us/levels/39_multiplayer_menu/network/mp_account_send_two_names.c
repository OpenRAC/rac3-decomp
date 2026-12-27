#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_006CA210 */
typedef struct {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u8 unk_02[0x13];
    /* 0x15 */ u8 unk_15[0x13];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 unk_2C[0x20];
    /* 0x4C */ u8 unk_4C[0x20];
} Loc;
typedef struct {
    u8 pad00[0x2D];
    u8 unk_2D;
    u8 pad2E[0x1E];
    s32 code;
} S_006CA210;

s32 mp_news_check_text_us(void *, void *, s32);
s32 mp_strcpy_us(void *, s32);
void text_to_utf8_n(void *, void *, s32);
extern s32 timer_ticks_us(void);
extern long divide_u64_us(long, long);
s32 func_0017E5F0(void *, void *, s32);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);
void mp_net_pump_us(void);
extern s32 net_request_check_timeout_us(void *);
extern u8 mp_network_state_us[];
__asm__(".extern D_L39_0024D860, 16");
extern struct MpLobbyContext *mp_lobby_context_us;
extern u16 mp_account_message_id_us[];
extern u8 D_00197740[];

/* Sends a network request with two 32-byte names (arg1, arg2) and waits in a loop for the reply,
 * setting error codes 3, 0xC or 0xE in the global state on failure; returns 1 on success, else 0. */
s32 mp_account_send_two_names_us(S_006CA210 *connection, void *entry, void *name) {
    Loc loc;
    struct MpLobbyContext *g;
    struct MpNetworkState *p;
    void *obj;
    s32 r;
    s32 code;

    g = mp_lobby_context_us;
    obj = g->news;
    if (mp_news_check_text_us(obj, entry, 0) == 0 || mp_news_check_text_us(obj, name, 0) == 0) {
        g->error = 3;
        if (g->first_error == 0) {
            g->first_error = 3;
        }
        return 0;
    }
    loc.unk_00 = mp_account_message_id_us[0];
    mp_strcpy_us(loc.unk_15, (s32)g->connection);
    loc.unk_28 = 1;
    text_to_utf8_n(loc.unk_2C, entry, 0x20);
    text_to_utf8_n(loc.unk_4C, name, 0x20);
    connection->unk_2D = 1;
    g->pending = 1;
    r = 1;
    g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(func_0017E5F0(&loc, D_00197740, 0));
    p = (struct MpNetworkState *)mp_network_state_us;
    while (connection->unk_2D != 0) {
        if (net_get_request_status_us() != 0 || p->error != 0) {
            g->error = 0xC;
            if (g->first_error == 0) {
                g->first_error = 0xC;
            }
            r = 0;
            break;
        }
        g->pumping = 1;
        mp_net_pump_us();
        g->pumping = 0;
        if (net_request_check_timeout_us(g) == 0) {
            r = 0;
            break;
        }
    }
    g->pending = 0;
    connection->unk_2D = 0;
    if (r != 0) {
        code = connection->code;
        if (code != 0) {
            if (code == -0x3E7) {
                g->error = 0xE;
                if (g->first_error == 0) {
                    g->first_error = 0xE;
                }
            } else {
                g->error = 0xC;
                if (g->first_error == 0) {
                    g->first_error = 0xC;
                }
            }
            r = 0;
        }
        if (r != 0) {
            g->error = 0;
            g->first_error = 0;
        }
    }
    return r;
}
/* localdecomp:end func_L39_006CA210 */
