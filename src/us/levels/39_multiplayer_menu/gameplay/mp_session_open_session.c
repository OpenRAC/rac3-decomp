#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/gameplay_types.h"
#include "structs/globals_network.h"

/*
 * NTSC-U version of `mp_session_open_session` in
 * src/levels/39_multiplayer_menu/gameplay/mp_channel_join_challenge.c. Constants changed from PAL
 * to NTSC-U: 2 -> 1.
 */
/* localdecomp:start func_L39_006D9C68 */
typedef struct {
    u16 unk_00;
    char _p02[0x18 - 0x02];
    s32 unk_18;
    char _p1C[0x20 - 0x1C];
} OpenSessionRequest;
typedef struct {
    char _p0[0x11];
    u8 address[0x94 - 0x11];
    s32 port;
    u8 online;
    u8 open_pending;
    char _p9A[0x9C - 0x9A];
    u8 locale_pending;
    char _p9D[0xB8 - 0x9D];
    s32 open_status;
} OpenSessionState;
__asm__(".extern D_L39_0024D860, 16");
extern void *mp_lobby_context_us;
extern u16 mp_session_message_id_us[];
extern u8 mp_session_port_format_us[];
extern struct MpNetworkState mp_network_state_us[];
extern u8 mp_menu_language_index_us[];
extern u8 net_session_open_callback_us[];
extern u8 net_locale_set_callback_us[];
s32 mp_strcpy_us(void *, s32);
s32 func_L39_006DA258_006D9C68(OpenSessionState *);
s32 timer_ticks_us(void);
long divide_u64_us(s32, long);
s32 medius_send_session_open_us(void *, void *, s32);
s32 medius_send_locale_set_us(void *, void *, s32);
void net_set_request_status_us(s32);
s32 net_get_request_status_us();
void mp_net_pump_us(void);
s32 net_request_check_timeout_us(u8 *);
s32 mp_session_prepare_us(void);
s32 mp_sprintf_us(u8 *, u8 *, ...);
s32 medius_get_application_id_us(void);
s32 net_mark_session_open_us(void *, void *, s32);
void mp_memset_us(void *, s32, s32);

/* Runs two blocking requests in a row (`medius_send_session_open_us` then `medius_send_locale_set_us`), polling `mp_net_pump_us`
 * until each finishes or an error code (0x4B, 0x51, 6) is set; in between it builds a file name and
 * checks it. Returns 1 on success, else 0. */
s32 mp_session_open_session_us(u8 *a0, s32 online, char *a2, s32 port) {
    OpenSessionState *arg0 = (OpenSessionState *)a0;
    s32 arg2 = (s32)a2;
    OpenSessionRequest loc;
    u8 buf[0x800];
    SetFilterState *g;
    struct MpNetworkState *p;
    s32 r;

    arg0->online = online;
    if (arg2 != 0) {
        mp_strcpy_us(arg0->address, arg2);
    }
    if (port != -1) {
        arg0->port = port;
    }
    g = mp_lobby_context_us;
    if (func_L39_006DA258_006D9C68(arg0) == 0) {
        return 0;
    }
    loc.unk_00 = mp_session_message_id_us[0];
    loc.unk_18 = 1;
    arg0->open_pending = 1;
    g->pending = 1;
    r = 1;
    g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
    net_set_request_status_us(medius_send_session_open_us(&loc, net_session_open_callback_us, 0));
    p = (struct MpNetworkState *)mp_network_state_us;
    while (arg0->open_pending != 0) {
        if (net_get_request_status_us() != 0 || p->error != 0) {
            g->error = 0x4B;
            if (g->first_error == 0) {
                g->first_error = 0x4B;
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
    if (r != 0) {
        if (arg0->open_status != 0) {
            g->error = 0x4B;
            if (g->first_error == 0) {
                g->first_error = 0x4B;
            }
            r = 0;
        }
    }
    if (r != 0) {
        r = ((s32 (*)(OpenSessionState *))mp_session_prepare_us)(arg0);
        if (r != 0) {
            mp_sprintf_us(buf, mp_session_port_format_us, arg0->port);
            if (net_mark_session_open_us(arg0->address, buf, medius_get_application_id_us()) != 0) {
                g->error = 6;
                if (g->first_error == 0) {
                    g->first_error = 6;
                }
                r = 0;
            }
            if (r != 0) {
                ((void *(*)(void *, s32, s32))mp_memset_us)(buf, 0, 0x30);
                ((struct MpSessionOpenSessionBuf *)buf)->unk_28 = 2;
#ifdef VERSION_KR
                ((struct MpSessionOpenSessionBuf *)buf)->unk_2C = 4;
#else
                switch (mp_menu_language_index_us[0]) {
                case 0:
                    ((struct MpSessionOpenSessionBuf *)buf)->unk_2C = 1;
                    break;
                case 2:
                    ((struct MpSessionOpenSessionBuf *)buf)->unk_2C = 8;
                    break;
                case 3:
                    ((struct MpSessionOpenSessionBuf *)buf)->unk_2C = 7;
                    break;
                case 4:
                    ((struct MpSessionOpenSessionBuf *)buf)->unk_2C = 6;
                    break;
                case 5:
                    ((struct MpSessionOpenSessionBuf *)buf)->unk_2C = 5;
                    break;
                }
#endif
                arg0->locale_pending = 1;
                g->pending = 1;
                g->started_at = divide_u64_us(timer_ticks_us(), 0x24000);
                net_set_request_status_us(medius_send_locale_set_us(buf, net_locale_set_callback_us, 0));
                while (arg0->locale_pending != 0) {
                    if (net_get_request_status_us() != 0 || mp_network_state_us->error != 0) {
                        g->error = 0x51;
                        if (g->first_error == 0) {
                            g->first_error = 0x51;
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
                arg0->locale_pending = 0;
            }
        }
    }
    return r;
}
/* localdecomp:end func_L39_006D9C68 */
