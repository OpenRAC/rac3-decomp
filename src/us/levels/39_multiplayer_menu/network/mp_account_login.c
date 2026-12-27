#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/gameplay_types.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_006CA708 */
typedef struct {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u8 unk_02[0x13];
    /* 0x15 */ u8 unk_15[0x11];
    /* 0x26 */ u8 unk_26[0x20];
    /* 0x46 */ u8 unk_46[0x20];
} LoginRequest;
typedef struct {
    char _p0[0x4];
    char name[0x20];
    u8 name_end;
    char _p25[0x30 - 0x25];
    u8 login_pending;
    char _p31[0x6C - 0x31];
    s32 login_status;
} LoginAccount;

void mp_strncpy_us(s32, s32, s32);
void *mp_strcpy_us(void *, void *);
s32 mp_strlen_us(void *);
extern void text_to_utf8_n(s32, s32, s32);
long timer_ticks_us(void);
long divide_u64_us(long, long);
s32 medius_send_login_us(void *, void *, s32);
void net_set_request_status_us(s32);
s32 net_get_request_status_us(void);
void mp_net_pump_us(void);
s32 net_request_check_timeout_us(u8 *);
extern u8 D_001977B8[];
extern void *D_001E1FD0_sda;
extern u16 mp_account_message_id_us[];
extern u8 mp_network_state_us[];

/* same shape as `mp_session_close_session` */
/* Sends a request message built from a name and two strings over the network (`medius_send_login_us`) and
 * polls until it completes or fails, setting error code 9 on failure; returns 1 on success. */
s32 mp_account_login_us(LoginAccount *account, void *account_name, void *password) {
    LoginRequest loc;
    LoginLobby *g;
    struct MpNetworkState *p;
    s32 r;

    g = D_001E1FD0_sda;
    mp_strncpy_us((s32)account->name, (s32)account_name, 0x20);
    account->name_end = 0;
    loc.unk_00 = mp_account_message_id_us[0];
    mp_strcpy_us(loc.unk_15, (void *)g->connection);
    text_to_utf8_n((s32)(loc.unk_26), (s32)account->name, mp_strlen_us(account->name));
    text_to_utf8_n((s32)(loc.unk_46), (s32)password, 0x20);
    account->login_pending = 1;
    g->pending = 1;
    r = 1;
    g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(medius_send_login_us(&loc, D_001977B8, 0));
    p = (struct MpNetworkState *)mp_network_state_us;
    while (account->login_pending != 0) {
        if (net_get_request_status_us() != 0 || p->error != 0) {
            g->error = 9;
            if (g->first_error == 0) {
                g->first_error = 9;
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
    account->login_pending = 0;
    if (r != 0) {
        if (account->login_status != 0) {
            g->error = 9;
            if (g->first_error == 0) {
                g->first_error = 9;
            }
            r = 0;
        }
    }
    if (r != 0) {
        g->error = 0;
        g->first_error = 0;
    }
    return r;
}
/* localdecomp:end func_L39_006CA708 */
