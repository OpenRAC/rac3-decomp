#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006DDE00 (src/levels/39_multiplayer_menu/L39_006DC228.c) */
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

/* localdecomp:start func_L39_006DB2A0 */
typedef struct {
    u16 f00;
    char _p02[0x28 - 0x02];
    s32 f28;
    char _p2C[0x30 - 0x2C];
} GetLicenceRequest;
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
} GetLicenceLobby;
typedef struct {
    char _p0[0x60];
    u8 f60;
    char _p61[0x64 - 0x61];
    s32 f64;
    s32 f68;
    u8 f6C[4];
} GetLicenceState;
typedef struct {
    char _p0[0x2DC];
    s32 f2DC;
} GetLicenceNetwork;

__asm__(".extern D_L39_0024D860, 16");
extern void *mp_lobby_context_us;
extern u16 mp_news_message_id_us[];
extern u8 mp_network_state_us[];
s32 func_001206F4(void *, s32);
s32 func_0012DCB0(void);
long func_00130760(s32, long);
s32 func_0017F020(void *, void *, s32);
void func_001962D8(s32);
s32 func_001962E8();
void func_00195500(void);
void func_001980A0(void);
s32 net_request_check_timeout_us(u8 *);

/* Sends a network request with arg1, waits for the reply in a loop, records error 0x54 in the
 * global state on failure, and returns the result. */
void *mp_news_get_licence_us(GetLicenceState *arg0, s32 arg1) {
    GetLicenceRequest loc;
    GetLicenceLobby *g;
    GetLicenceNetwork *p;
    s32 r;
    s32 x;
    void *ret;

    g = (GetLicenceLobby *)mp_lobby_context_us;
    x = g->f50;
    loc.f00 = mp_news_message_id_us[0];
    func_001206F4((u8 *)&loc + 0x15, x);
    loc.f28 = arg1;
    arg0->f60 = 1;
    arg0->f68 = 0;
    g->f1 = 1;
    r = 1;
    g->f8 = func_00130760(func_0012DCB0(), 0x24000);
    func_001962D8(func_0017F020(&loc, func_001980A0, 0));
    p = (GetLicenceNetwork *)mp_network_state_us;
    while (arg0->f60 != 0) {
        if (func_001962E8() != 0 || p->f2DC != 0) {
            g->f10 = 0x54;
            if (g->f14 == 0) {
                g->f14 = 0x54;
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
    arg0->f60 = 0;
    ret = 0;
    if (r != 0) {
        if (arg0->f64 == -0x3DD) {
            g->f10 = 0x55;
            if (g->f14 == 0) {
                g->f14 = 0x55;
            }
            r = 0;
        } else if (arg0->f64 != 0) {
            g->f10 = 0x54;
            if (g->f14 == 0) {
                g->f14 = 0x54;
            }
            r = 0;
        }
        ret = r != 0 ? arg0->f6C : 0;
    }
    return ret;
}
/* localdecomp:end func_L39_006DB2A0 */
