#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006D5460 (src/levels/39_multiplayer_menu/L39_006D5208.c) */
extern void *mp_lobby_context_us;
extern u16 mp_browser_message_id_us[];
extern u8 mp_network_state_us[];
s32 func_001206F4(void *, s32);
s32 func_0012DCB0(void);
long func_00130760(s32, long);
void func_001962D8(s32);
s32 func_001962E8(void);
void func_00195500(void);
s32 net_request_check_timeout_us(u8 *);
extern void *mp_lobby_context_us;

/* localdecomp:start func_L39_006D2CD0 */
typedef struct {
    u8 pad0[8];
    u8 f8;
    u8 pad9[3];
    s32 fC;
} RemoveFilterState;
typedef struct {
    u8 pad0;
    u8 f1;
    u8 pad2[6];
    s32 f8;
    u8 padC[4];
    s32 f10;
    s32 f14;
    u8 pad18[4];
    u8 f1C;
    u8 pad1D[0x50 - 0x1D];
    s32 f50;
} RemoveFilterLobby;
typedef struct {
    u16 f0;
    u8 pad2[0x26];
    s32 f28;
} RemoveFilterRequest;
__asm__(".extern D_L39_0024D860, 16");
extern void *mp_lobby_context_us;
extern u16 mp_browser_message_id_us[];
extern u8 net_forward_game_list_filter_remove_callback_us[];
extern u8 mp_network_state_us[];
s32 func_001206F4(void *, s32);
s32 func_0012DCB0(void);
long func_00130760(s32, long);
s32 func_0017F348(void *, void *, s32);
void func_001962D8(s32);
s32 func_001962E8(void);
void func_00195500(void);
s32 net_request_check_timeout_us(u8 *);

/* Sends a network request built from arg1, waits until its done flag clears, records error code
 * 0x37 on abort or 0x47 on a reply error (other than -0x3D4), and returns 1 on success or 0. */
s32 mp_game_list_remove_filter_us(RemoveFilterState *arg0, s32 arg1) {
    RemoveFilterRequest loc;
    RemoveFilterLobby *g;
    u8 *p;
    s32 r;

    g = mp_lobby_context_us;
    loc.f0 = mp_browser_message_id_us[0];
    func_001206F4((u8 *)&loc + 0x15, g->f50);
    loc.f28 = arg1;
    arg0->f8 = 1;
    g->f1 = 1;
    r = 1;
    g->f8 = func_00130760(func_0012DCB0(), 0x24000);
    func_001962D8(func_0017F348(&loc, net_forward_game_list_filter_remove_callback_us, 0));
    p = mp_network_state_us;
    while (arg0->f8 != 0) {
        if (func_001962E8() != 0 || *(s32 *)(p + 0x2DC) != 0) {
            g->f10 = 0x37;
            if (g->f14 == 0) {
                g->f14 = 0x37;
            }
            r = 0;
            break;
        }
        g->f1C = 1;
        func_00195500();
        g->f1C = 0;
        if (net_request_check_timeout_us((u8 *)g) == 0) {
            r = 0;
            break;
        }
    }
    g->f1 = 0;
    arg0->f8 = 0;
    if (r != 0) {
        if (arg0->fC != -0x3D4 && arg0->fC != 0) {
            g->f10 = 0x47;
            if (g->f14 == 0) {
                g->f14 = 0x47;
            }
            r = 0;
        }
    }
    return r;
}
/* localdecomp:end func_L39_006D2CD0 */
