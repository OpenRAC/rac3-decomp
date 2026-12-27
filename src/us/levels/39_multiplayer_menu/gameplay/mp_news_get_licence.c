#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/gameplay_types.h"
#include "structs/globals_network.h"

s32 mp_strcpy_us(void *, s32);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
void net_set_request_status_us(s32);
s32 net_get_request_status_us();
void mp_net_pump_us(void);
s32 net_request_check_timeout_us(u8 *);
extern u8 mp_network_state_us[];
void net_set_request_status_us(s32);
extern void *mp_lobby_context_us;
void net_set_request_status_us(s32);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
s32 net_get_request_status_us();
void mp_net_pump_us(void);
s32 net_request_check_timeout_us(u8 *);
s32 net_get_request_status_us();
void net_set_request_status_us(s32);
extern u16 mp_news_message_id_us[];
s32 mp_strcpy_us(void *, s32);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
void net_set_request_status_us(s32);
s32 net_get_request_status_us();
void mp_net_pump_us(void);
s32 net_request_check_timeout_us(u8 *);

/* localdecomp:start func_L39_006DB2A0 */
typedef struct {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u8 unk_02[0x13];
    /* 0x15 */ u8 unk_15[0x13];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ char _p2C[0x30 - 0x2C];
} GetLicenceRequest;
typedef struct {
    char _p0[0x60];
    u8 unk_60;
    char _p61[0x64 - 0x61];
    s32 unk_64;
    s32 unk_68;
    u8 unk_6C[4];
} GetLicenceState;

__asm__(".extern D_L39_0024D860, 16");
s32 mp_strcpy_us(void *, s32);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
s32 medius_send_licence_text_us(void *, void *, s32);
void net_set_request_status_us(s32);
s32 net_get_request_status_us();
void mp_net_pump_us(void);
void net_forward_licence_text_us(void);
s32 net_request_check_timeout_us(u8 *);

/* Sends a network request with arg1, waits for the reply in a loop, records error 0x54 in the
 * global state on failure, and returns the result. */
void *mp_news_get_licence_us(GetLicenceState *news, s32 arg1) {
    GetLicenceRequest loc;
    LoginLobby *g;
    struct MpNetworkState *p;
    s32 r;
    s32 x;
    void *ret;

    g = mp_lobby_context_us;
    x = g->unk_50;
    loc.unk_00 = mp_news_message_id_us[0];
    mp_strcpy_us(loc.unk_15, x);
    loc.unk_28 = arg1;
    news->unk_60 = 1;
    news->unk_68 = 0;
    g->unk_01 = 1;
    r = 1;
    g->unk_08 = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(medius_send_licence_text_us(&loc, net_forward_licence_text_us, 0));
    p = (struct MpNetworkState *)mp_network_state_us;
    while (news->unk_60 != 0) {
        if (net_get_request_status_us() != 0 || p->error != 0) {
            g->unk_10 = 0x54;
            if (g->unk_14 == 0) {
                g->unk_14 = 0x54;
            }
            r = 0;
            break;
        }
        g->unk_1C = 1;
        mp_net_pump_us();
        g->unk_1C = 0;
        if (net_request_check_timeout_us((u8 *)g) == 0) {
            r = 0;
            break;
        }
    }
    g->unk_01 = 0;
    news->unk_60 = 0;
    ret = 0;
    if (r != 0) {
        if (news->unk_64 == -0x3DD) {
            g->unk_10 = 0x55;
            if (g->unk_14 == 0) {
                g->unk_14 = 0x55;
            }
            r = 0;
        } else if (news->unk_64 != 0) {
            g->unk_10 = 0x54;
            if (g->unk_14 == 0) {
                g->unk_14 = 0x54;
            }
            r = 0;
        }
        ret = r != 0 ? news->unk_6C : 0;
    }
    return ret;
}
/* localdecomp:end func_L39_006DB2A0 */
