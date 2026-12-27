#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/ui_types.h"


/* declared by functions of L39_006D8E90.c, which this file was cut from */
extern struct MpLobbyContext *mp_lobby_context_us;
s32 mp_strcpy_us(void *, s32);
extern long timer_ticks_us(void);
extern long divide_u64_us(long, long);
void net_set_request_status_us(void *);
s32 net_get_request_status_us(void);
void mp_net_pump_us(void);
extern s32 net_request_check_timeout_us(void *);
void text_to_utf8_n(void *, void *, s32);
extern struct MpLobbyContext *mp_lobby_context_us __attribute__((section(".data")));

s32 func_L39_006DD608_006D7B28(s32, void *, s32);
s32 mp_strcpy_us(void *, s32);
void text_to_utf8_n(void *, void *, s32);
void *func_0017EC38(void *);
void net_set_request_status_us(void *);
s32 net_get_request_status_us(void);
extern u16 mp_channel_message_id_us[];
s32 func_L39_006E16A0_006D7B28(void *, s32, s32, s32);
s32 func_L39_006E16A0_006D7B28(void *, s32, s32, s32);
s32 func_L39_006E1648_006D7B28(s32, s32, s32, s32);
void mp_memset_us(s32, s32, s32);
s32 func_L39_006E16A0_006D7B28(void *, s32, s32, s32);
s32 func_L39_006E16A0_006D7B28(void *, s32, s32, s32);
s32 func_L39_006E1648_006D7B28(s32, s32, s32, s32);
void mp_memset_us(s32, s32, s32);
s32 func_00183BDC_006DA3F8(void);
void *func_0017E7A0_006DA3F8(void *, void (*)(void), s32);
void func_00197D80_006DA3F8(void);
void mp_net_pump_us(void);

/* localdecomp:start func_L39_006D7B28 */
typedef struct {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u8 unk_02[0x13];
    /* 0x15 */ u8 unk_15[0x13];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ char unk_2C[0x20];
} Loc_006DA680;
typedef struct {
    s32 world_id;
    u8 join_pending;
    u8 pad5[0x1B];
    s32 join_status;
    u8 connect_info[1];
} S_006DA680;

void *func_0017EA10_006D7B28(void *, void (*)(void), s32);
void func_00197F10_006D7B28(void);
void mp_net_pump_us(void);
s32 mp_session_disconnect_us(void *);
s32 mp_session_connect_world_us(void *, void *);
extern struct MpNetworkState D_001A5E50_006D7B28;

/* Probably sends a network request for a multiplayer room or player, using several packed records,
 * and waits for the reply while checking the error state; reports failure in the global state and
 * returns a result. */
s32 mp_channel_join_us(S_006DA680 *a0, s32 a1, void *a2) {
    Loc_006DA680 loc;
    struct MpLobbyContext *g = (struct MpLobbyContext *)mp_lobby_context_us;
    s32 x = *(s32 *)&g->connection;
    s32 r;

    loc.unk_00 = mp_channel_message_id_us[0];
    mp_strcpy_us(loc.unk_15, x);
    loc.unk_28 = a1;
    if (a2) {
        text_to_utf8_n(loc.unk_2C, a2, 0x20);
    } else {
        loc.unk_2C[0] = 0;
    }
    a0->join_pending = 1;
    g->pending = 1;
    g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(func_0017EA10_006D7B28(&loc, func_00197F10_006D7B28, 0));
    r = 1;
    while (a0->join_pending != 0) {
        if (net_get_request_status_us() != 0 || D_001A5E50_006D7B28.error != 0) {
            g->error = 0x42;
            if (g->first_error == 0) {
                g->first_error = 0x42;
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
    a0->join_pending = 0;
    if (r != 0) {
        if (a0->join_status == -0x3DD || a0->join_status == -0x3D9) {
            g->error = 0x43;
            if (g->first_error == 0) {
                g->first_error = 0x43;
            }
            r = 0;
        } else if (a0->join_status != 0) {
            g->error = 0x42;
            if (g->first_error == 0) {
                g->first_error = 0x42;
            }
            r = 0;
        }
    }
    if (r != 0 && (r = mp_session_disconnect_us((void *)x)) != 0
        && (r = mp_session_connect_world_us((void *)x, a0->connect_info)) != 0) {
        a0->world_id = a1;
    } else {
        a0->world_id = -1;
    }
    D_001A5E50_006D7B28.channel_id = a0->world_id;
    return r;
}
/* localdecomp:end func_L39_006D7B28 */
