#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006D9A40 (src/levels/39_multiplayer_menu/L39_006D8E90.c) */
typedef struct MpLobbyContextHead {
    u8 pad00[0x10];
    s32 f10;
    s32 f14;
    u8 pad18[0x38];
    s32 f50;
    s32 f54;
} MpLobbyContextHead;
extern MpLobbyContextHead *mp_lobby_context_us;
extern MpLobbyContextHead *mp_lobby_context_us;
s32 func_001206F4(void *, s32);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
void *func_0017ECA8(void *, void *, s32);
void func_001962D8(void *);
s32 func_001962E8(void);
void func_00195500(void);
extern s32 net_request_check_timeout_us(void *);
extern u16 mp_lookup_message_id_us[];
extern u8 net_session_open_callback[];

/* localdecomp:start func_L39_006D6EE8 */
typedef struct {
    s16 f00;
    u8 pad02[0x26];
    s32 f28;
    s32 f2C;
    u8 pad30[0x20];
} FindByNameRequest;
typedef struct {
    u8 pad00[0x14C];
    u8 f14C;
    u8 pad14D[3];
    u8 f150[0x18];
    s32 f168;
} FindByNameState;
typedef struct {
    u8 pad00;
    u8 f1;
    u8 pad02[6];
    s32 f8;
    u8 pad0C[4];
    s32 f10;
    s32 f14;
    u8 pad18[4];
    u8 f1C;
    u8 pad1D[0x33];
    s32 f50;
} FindByNameLobby;
typedef struct {
    u8 pad00[0x2DC];
    s32 f2DC;
} FindByNameNetwork;

s32 func_001206F4(void *, s32);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
void *func_0017ECA8(void *, void *, s32);
void func_001962D8(void *);
s32 func_001962E8(void);
void func_00195500(void);
void text_to_utf8_n(void *, void *, s32);
extern s32 net_request_check_timeout_us(void *);
extern u8 mp_network_state_us[];
__asm__(".extern D_L39_0024D860, 16");
extern u16 mp_lookup_message_id_us[];
extern u8 net_session_open_callback[];

/* Builds a request from the given name, starts it with func_0017ECA8, then loops pumping
 * func_00195500 until the request finishes or an error sets status 0x3E; returns a result pointer. */
void *mp_player_lookup_find_by_name_us(FindByNameState *arg0, void *arg1) {
    FindByNameRequest loc;
    FindByNameLobby *g;
    FindByNameNetwork *p;
    s32 r;
    s32 x;
    void *ret;

    g = (FindByNameLobby *)mp_lobby_context_us;
    x = g->f50;
    loc.f00 = mp_lookup_message_id_us[0];
    func_001206F4((u8 *)&loc + 0x15, x);
    loc.f28 = 1;
    text_to_utf8_n((u8 *)&loc + 0x30, arg1, 0x20);
    arg0->f14C = 1;
    g->f1 = 1;
    r = 1;
    g->f8 = func_00130760(func_0012DCB0(), 0x24000);
    func_001962D8(func_0017ECA8(&loc, net_session_open_callback, 0));
    p = (FindByNameNetwork *)mp_network_state_us;
    while (arg0->f14C != 0) {
        if (func_001962E8() != 0 || p->f2DC != 0) {
            g->f10 = 0x3E;
            if (g->f14 == 0) {
                g->f14 = 0x3E;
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
    arg0->f14C = 0;
    ret = 0;
    if (r != 0) {
        if (arg0->f168 == -0x3DD) {
            g->f10 = 0x3D;
            if (g->f14 == 0) {
                g->f14 = 0x3D;
            }
            r = 0;
        } else if (arg0->f168 != 0) {
            g->f10 = 0x3E;
            if (g->f14 == 0) {
                g->f14 = 0x3E;
            }
            r = 0;
        }
        ret = r ? arg0->f150 : 0;
    }
    return ret;
}
/* localdecomp:end func_L39_006D6EE8 */
