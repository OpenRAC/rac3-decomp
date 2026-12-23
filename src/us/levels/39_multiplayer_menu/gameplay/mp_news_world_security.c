#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006DE380 (src/levels/39_multiplayer_menu/L39_006DC228.c) */
s32 func_001206F4(void *, s32);
s32 func_0012DCB0(void);
long func_00130760(s32, long);
void func_001962D8(s32);
s32 func_001962E8();
void func_00195500(void);
s32 net_request_check_timeout_us(u8 *);
extern u8 mp_network_state_us[];
void func_001962D8(s32);
extern void *mp_lobby_context_us;
void func_001962D8(s32);
s32 func_0012DCB0(void);
long func_00130760(s32, long);
s32 func_001962E8();
void func_00195500(void);
s32 net_request_check_timeout_us(u8 *);
extern void *mp_lobby_context_us;
extern u8 mp_network_state_us[];
extern void *mp_lobby_context_us;
extern void *mp_lobby_context_us;
s32 func_001962E8();
void func_001962D8(s32);
extern void *mp_lobby_context_us;
extern u16 mp_news_message_id_us[];
extern u8 mp_network_state_us[];
s32 func_001206F4(void *, s32);
s32 func_0012DCB0(void);
long func_00130760(s32, long);
void func_001962D8(s32);
s32 func_001962E8();
void func_00195500(void);
s32 net_request_check_timeout_us(u8 *);
extern void *mp_lobby_context_us;
extern u16 mp_news_message_id_us[];
extern u8 mp_network_state_us[];
s32 func_001206F4(void *, s32);
s32 func_0012DCB0(void);
long func_00130760(s32, long);
void func_001962D8(s32);
s32 func_001962E8();
void func_00195500(void);
s32 net_request_check_timeout_us(u8 *);
extern void *mp_lobby_context_us;
extern u16 mp_news_message_id_us[];
extern void *mp_lobby_context_us;
extern u16 mp_news_message_id_us[];
extern void *mp_lobby_context_us;

/* localdecomp:start func_L39_006DB820 */
typedef struct {
    u16 f00;
    char _p02[0x28 - 0x02];
    s32 f28;
    s32 f2C;
} WorldSecurityRequest;
typedef struct {
    char _p0[0x1];
    u8 f1;
    char _p2[0x8 - 0x2];
    s32 f8;
    char _pC[0x10 - 0xC];
    s32 f10;
    s32 f14;
    char _p18[0x1C - 0x18];
    u8 f1C;
    char _p1D[0x50 - 0x1D];
    s32 f50;
} WorldSecurityLobby;
typedef struct {
    char _p0[0x2F5C];
    u8 f2F5C;
    char _p2F5D[0x2F60 - 0x2F5D];
    u8 f2F60[0x18];
    s32 f2F78;
} WorldSecurityState;
typedef struct {
    char _p0[0x2DC];
    s32 f2DC;
} WorldSecurityNetwork;

__asm__(".extern D_L39_0024D860, 16");
extern void *mp_lobby_context_us;
extern u16 mp_news_message_id_us[];
extern u8 mp_network_state_us[];
s32 func_001206F4(void *, s32);
s32 func_0012DCB0(void);
long func_00130760(s32, long);
s32 func_0017F4D0(void *, void *, s32);
void func_001962D8(s32);
s32 func_001962E8();
void func_00195500(void);
void func_00198028(void);
s32 net_request_check_timeout_us(u8 *);

/* Starts an asynchronous file operation with the file name, arg1 and arg2 and waits for it,
 * recording error code 0x59 in the global state on failure. Returns a success flag (1 or 0). */
void *mp_news_world_security_us(WorldSecurityState *arg0, s32 arg1, s32 arg2) {
    WorldSecurityRequest loc;
    WorldSecurityLobby *g;
    WorldSecurityNetwork *p;
    s32 r;
    s32 x;

    g = (WorldSecurityLobby *)mp_lobby_context_us;
    x = g->f50;
    loc.f00 = mp_news_message_id_us[0];
    func_001206F4((u8 *)&loc + 0x15, x);
    loc.f28 = arg2;
    loc.f2C = arg1;
    arg0->f2F5C = 1;
    g->f1 = 1;
    r = 1;
    g->f8 = func_00130760(func_0012DCB0(), 0x24000);
    func_001962D8(func_0017F4D0(&loc, func_00198028, 0));
    p = (WorldSecurityNetwork *)mp_network_state_us;
    while (arg0->f2F5C != 0) {
        if (func_001962E8() != 0 || p->f2DC != 0) {
            g->f10 = 0x59;
            if (g->f14 == 0) {
                g->f14 = 0x59;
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
    arg0->f2F5C = 0;
    if (r != 0) {
        if (arg0->f2F78 != 0) {
            g->f10 = 0x59;
            if (g->f14 == 0) {
                g->f14 = 0x59;
            }
            r = 0;
        }
    }
    return r != 0 ? arg0->f2F60 : 0;
}
/* localdecomp:end func_L39_006DB820 */
