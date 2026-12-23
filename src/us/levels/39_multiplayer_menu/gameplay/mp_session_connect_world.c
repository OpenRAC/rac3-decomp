#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006DD060 (src/levels/39_multiplayer_menu/L39_006DC228.c) */
typedef struct {
    char _p0[0x2DC];
    s32 f2DC;
} CloseSessionNetwork;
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
void func_0011D534(void *, s32, s32);
s32 func_0017DFE0(void *, void *, s32);
void func_001962D8(s32);
s32 func_0012DCB0(void);
long func_00130760(s32, long);
s32 func_001962E8();
void func_00195500(void);
s32 net_request_check_timeout_us(u8 *);
void func_L39_006D6328(void *);
void mp_session_connected_us(s32 arg0);
extern void *mp_lobby_context_us;
extern u8 mp_network_state_us[];
extern void *mp_lobby_context_us;

/* localdecomp:start func_L39_006DA500 */
typedef struct { s32 words[39]; } ConnectWorldBlock;
typedef struct {
    ConnectWorldBlock data;
    char _p9C[0xF0 - 0x9C];
    s32 fF0;
    void (*fF4)(s32);
    void (*fF8)(void);
    void (*fFC)(void);
} ConnectWorldOptions;
typedef struct {
    char _p0[0x14];
    s32 f14;
    char _p18[0x20 - 0x18];
} ConnectWorldRecord;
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
} ConnectWorldLobby;
typedef struct {
    char _p0[0x9B];
    u8 f9B;
    char _p9C[0x9D - 0x9C];
    u8 f9D;
} ConnectWorldRecord31;
__asm__(".extern D_L39_0024D860, 16");
extern void *mp_lobby_context_us;
void func_0011D534(void *, s32, s32);
s32 func_0017DFE0(void *, void *, s32);
s32 func_0017E310(void *);
void func_L39_006D6328(void *);
void mp_session_connected_us(s32);
void mp_session_callback_1(void);
void mp_session_callback_2(void);

/* Runs a blocking request loop: clears a 0x100-byte local block, copies arg1 into it, installs
 * three callbacks, and retries while arg0->f9D is 0; probably network code. */
s32 mp_session_connect_world_us(ConnectWorldRecord31 *arg0, ConnectWorldBlock *arg1) {
    ConnectWorldLobby *g = (ConnectWorldLobby *)mp_lobby_context_us;
    ConnectWorldOptions loc;
    char locA[0x10];
    ConnectWorldRecord locB;
    CloseSessionNetwork *p;
    s32 r;
    s32 tries;

    g->f1C = 1;
    func_00195500();
    g->f1C = 0;
    func_0011D534(&loc, 0, 0x100);
    loc.data = *arg1;
    loc.fF0 = 0xFF;
    loc.fF4 = mp_session_connected_us;
    loc.fF8 = mp_session_callback_1;
    loc.fFC = mp_session_callback_2;
    r = 1;
    tries = 1;
    while (arg0->f9D == 0) {
        arg0->f9B = 1;
        p = (CloseSessionNetwork *)mp_network_state_us;
        g->f1 = 1;
        g->f8 = func_00130760(func_0012DCB0(), 0x24000);
        func_001962D8(func_0017DFE0(&loc, locA, 0));
        while (arg0->f9B != 0) {
            if (func_001962E8() != 0 || p->f2DC != 0) {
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
        arg0->f9B = 0;
        if (tries++ >= 4) {
            break;
        }
    }
    if (r != 0) {
        if (arg0->f9D == 0) {
            g->f10 = 0x4F;
            if (g->f14 == 0) {
                g->f14 = 0x4F;
            }
            r = 0;
        } else {
            g->f10 = 0;
            g->f14 = 0;
            func_L39_006D6328(g);
        }
        if (r != 0) {
            func_001206F4(&locB, (s32)arg0);
            locB.f14 = 1;
            func_001962D8(func_0017E310(&locB));
            if (func_001962E8() != 0) {
                g->f10 = 4;
                if (g->f14 == 0) {
                    g->f14 = 4;
                }
                r = 0;
            }
        }
    }
    return r;
}
/* localdecomp:end func_L39_006DA500 */
