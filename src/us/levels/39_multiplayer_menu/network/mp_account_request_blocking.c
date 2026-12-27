#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/network_types.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_006CA3F8 */
typedef struct {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ u8 unk_02[0x13];
    /* 0x15 */ u8 unk_15[0x11];
    /* 0x26 */ u8 unk_26[0x2];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 pad30[0x20];
} Loc;
typedef struct {
    u8 pad00[0x2E];
    u8 unk_2E;
    u8 pad2F[0x130 - 0x2F];
    s32 unk_130;
} S_006CA3F8;

s32 mp_strcpy_us(void *, s32);
extern long timer_ticks_us(void);
extern long divide_u64_us(long, long);
void *func_0017E708(void *, void *, s32);
void net_set_request_status_us(void *);
s32 net_get_request_status_us(void);
void mp_net_pump_us(void);
void text_to_utf8_n(void *, void *, s32);
extern s32 net_request_check_timeout_us(void *);
extern s32 mp_account_login_us(void *, void *, void *);
extern s32 mp_account_logout_us(void *, s32);
extern u8 mp_network_state_us[];
extern u8 net_clan_by_id_callback[];
extern u16 mp_account_message_id_us[];
__asm__(".extern D_001E1FD0_sda, 4");
extern struct MpLobbyContext *D_001E1FD0_sda;

/* Runs a blocking network operation: after `mp_account_login_us` succeeds it fills a request, starts it
 * and loops until the flag clears or an error occurs, sets error code 0xD on failure and returns 1
 * on success, 0 on failure. */
s32 mp_account_request_blocking_us(S_006CA3F8 *arg0, void *entry, void *local) {
    Loc loc;
    struct MpLobbyContext *g;
    struct MpNetworkState *p;
    s32 r;

    g = D_001E1FD0_sda;
    if (mp_account_login_us(arg0, entry, local) == 0) {
        return 0;
    }
    loc.unk_00 = mp_account_message_id_us[0];
    mp_strcpy_us(loc.unk_15, *(s32 *)&g->connection);
    text_to_utf8_n(loc.unk_26, local, 0x20);
    arg0->unk_2E = 1;
    g->pending = 1;
    r = 1;
    g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(func_0017E708(&loc, net_clan_by_id_callback, 0));
    p = (struct MpNetworkState *)mp_network_state_us;
    while (arg0->unk_2E != 0) {
        if (net_get_request_status_us() != 0 || p->error != 0) {
            g->error = 0xD;
            if (g->first_error == 0) {
                g->first_error = 0xD;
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
    arg0->unk_2E = 0;
    if (r != 0) {
        if (arg0->unk_130 != 0) {
            g->error = 0xD;
            if (g->first_error == 0) {
                g->first_error = 0xD;
            }
            r = 0;
        }
    }
    if (mp_account_logout_us(arg0, 1) == 0) {
        return 0;
    }
    if (r != 0) {
        g->error = 0;
        g->first_error = 0;
    }
    return r;
}
/* localdecomp:end func_L39_006CA3F8 */
