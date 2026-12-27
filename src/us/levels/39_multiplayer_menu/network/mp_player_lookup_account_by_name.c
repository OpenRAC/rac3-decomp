#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/ui_types.h"
#include "structs/network_types.h"


extern struct MpLobbyContext *mp_lobby_context_us;
s32 func_L01_00521C90(s32, s32);
void *func_L39_006CCC58(void *arg0);
void *func_L39_006CD540(void *arg0);
u32 func_L39_006D8F98(u32 arg0);
void *func_L39_006CE930(void *arg0);
u32 func_L39_006D9000(u32 arg0);
s32 func_L01_00521C90(s32, s32);
void *func_L39_006D3440(void *arg0);
u32 func_L39_006D9068(u32 arg0);
s32 func_L01_00521C90(s32, s32);
void *func_L39_006D6520(void *arg0);
u32 func_L39_006D90D0(u32 arg0);
s32 func_L01_00521C90(s32, s32);
void *func_L39_006D5B40(void *arg0);
u32 func_L39_006D9138(u32 arg0);
s32 func_L01_00521C90(s32, s32);
void *func_L39_006D9300(void *);
u32 func_L39_006D91A0(u32 arg0);
s32 func_L01_00521C90(s32, s32);
void *func_L39_006D9FD8_006D91C8(void *);
s32 func_L01_00521C90(s32, s32);
void *func_L39_006DC788(void *arg0);
s32 func_L01_00521C90(s32, s32);
s32 func_L39_006DD400(s32);
s32 mp_strcpy_us(void *, s32);
extern long timer_ticks_us(void);
extern long divide_u64_us(long, long);
void *func_0017EA38(void *, void *, s32);
void net_set_request_status_us(void *);
s32 net_get_request_status_us(void);
void mp_net_pump_us(void);
extern s32 net_request_check_timeout_us(void *);
extern u16 mp_lookup_message_id_us[];
s32 mp_strcpy_us(void *, s32);
void *func_0017EBB8(void *, void *, s32);
void net_set_request_status_us(void *);
s32 net_get_request_status_us(void);
void mp_net_pump_us(void);
s32 mp_strcpy_us(void *, s32);
void *func_0017EBB8(void *, void *, s32);
void net_set_request_status_us(void *);
s32 net_get_request_status_us(void);
void mp_net_pump_us(void);
void text_to_utf8_n(void *, void *, s32);
extern struct MpLobbyContext *mp_lobby_context_us __attribute__((section(".data")));


/* localdecomp:start func_U_L39_006D7138 */
typedef struct {
    u8 pad00[0x1C0];
    u8 name_pending;
    u8 pad1C1[3];
    u8 name_reply[0x1C];
    s32 name_status;
} S_006D9C90;

s32 mp_strcpy_us(void *, s32);
void *medius_send_account_id_us(void *, void *, s32);
void net_set_request_status_us(void *);
s32 net_get_request_status_us(void);
void mp_net_pump_us(void);
void text_to_utf8_n(void *, void *, s32);
extern u8 mp_network_state_us[];
__asm__(".extern D_L39_0024D860, 16");
extern u8 D_00197790[];

/* Resolve an encoded player name to an account. Return the account id reply or null on failure.
   */
void *mp_player_lookup_account_by_name_us(S_006D9C90 *lookup_service, void *name) {
    FindByIdRequest loc;
    struct MpLobbyContext *g;
    struct MpNetworkState *p;
    s32 r;
    s32 x;
    void *ret;

    g = (struct MpLobbyContext *)mp_lobby_context_us;
    x = g->connection;
    loc.unk_00 = mp_lookup_message_id_us[0];
    mp_strcpy_us(loc.unk_15, x);
    text_to_utf8_n(loc.unk_26, name, 0x20);
    lookup_service->name_pending = 1;
    g->pending = 1;
    r = 1;
    g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(medius_send_account_id_us(&loc, D_00197790, 0));
    p = (struct MpNetworkState *)mp_network_state_us;
    while (lookup_service->name_pending != 0) {
        if (net_get_request_status_us() != 0 || p->error != 0) {
            g->error = 0x3E;
            if (g->first_error == 0) {
                g->first_error = 0x3E;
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
    lookup_service->name_pending = 0;
    ret = 0;
    if (r != 0) {
        if (lookup_service->name_status == -0x3DD) {
            g->error = 0x3D;
            if (g->first_error == 0) {
                g->first_error = 0x3D;
            }
            r = 0;
        } else if (lookup_service->name_status != 0) {
            g->error = 0x3E;
            if (g->first_error == 0) {
                g->first_error = 0x3E;
            }
            r = 0;
        }
        ret = r ? lookup_service->name_reply : 0;
    }
    return ret;
}
/* localdecomp:end func_U_L39_006D7138 */
