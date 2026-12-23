#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006D52D0 (src/levels/39_multiplayer_menu/L39_006D5208.c) */
/* localdecomp:start func_L39_006D2B40 */
typedef struct {
    u8 f0;
    u8 pad1[3];
    s32 f4;
} AddFilterState;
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
} AddFilterLobby;
typedef struct {
    u16 f0;
    u8 pad2[0x26];
    s32 f28;
    s32 f2C;
    s32 f30;
} AddFilterRequest;
__asm__(".extern D_L39_0024D860, 16");
extern void *mp_lobby_context_us;
extern u16 mp_browser_message_id_us[];
extern u8 net_forward_game_list_filter_add_callback_us[];
extern u8 mp_network_state_us[];
s32 func_001206F4(void *, s32);
s32 func_0012DCB0(void);
long func_00130760(s32, long);
s32 func_0017F2C8(void *, void *, s32);
void func_001962D8(s32);
s32 func_001962E8(void);
void func_00195500(void);
s32 net_request_check_timeout_us(u8 *);

/* Sends a request message with three values over the network (func_0017F2C8) and polls until it
 * completes or fails, setting error code 0x36 or 0x46 on failure; returns 1 on success. */
s32 mp_game_list_add_filter_us(AddFilterState *arg0, s32 arg1, s32 arg2, s32 arg3) {
    AddFilterRequest loc;
    AddFilterLobby *g;
    u8 *p;
    s32 r;

    g = mp_lobby_context_us;
    loc.f0 = mp_browser_message_id_us[0];
    func_001206F4((u8 *)&loc + 0x15, g->f50);
    loc.f28 = arg1;
    loc.f2C = arg2;
    loc.f30 = arg3;
    arg0->f0 = 1;
    g->f1 = 1;
    r = 1;
    g->f8 = func_00130760(func_0012DCB0(), 0x24000);
    func_001962D8(func_0017F2C8(&loc, net_forward_game_list_filter_add_callback_us, 0));
    p = mp_network_state_us;
    while (arg0->f0 != 0) {
        if (func_001962E8() != 0 || *(s32 *)(p + 0x2DC) != 0) {
            g->f10 = 0x36;
            if (g->f14 == 0) {
                g->f14 = 0x36;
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
    arg0->f0 = 0;
    if (r != 0) {
        if (arg0->f4 != 0) {
            g->f10 = 0x46;
            if (g->f14 == 0) {
                g->f14 = 0x46;
            }
            r = 0;
        }
    }
    return r;
}
/* localdecomp:end func_L39_006D2B40 */
