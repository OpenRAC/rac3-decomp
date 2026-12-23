#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_006CA210 */
typedef struct {
    u16 f00;
    u8 pad02[0x26];
    s32 f28;
    u8 f2C[0x20];
    u8 f4C[0x20];
} Loc_006CA210;
typedef struct {
    u8 pad00;
    u8 f1;
    u8 pad02[6];
    s32 f8;
    u8 padC[4];
    s32 f10;
    s32 f14;
    u8 pad18[4];
    u8 f1C;
    u8 pad1D[0x33];
    s32 f50;
    void *f54;
} MpLobbyContextView;
typedef struct {
    u8 pad00[0x2D];
    u8 f2D;
    u8 pad2E[0x1E];
    s32 f4C;
} S_006CA210;
typedef struct {
    u8 pad00[0x2DC];
    s32 f2DC;
} MpNetworkStateView;

s32 mp_news_check_text_us(void *, void *, s32);
s32 func_001206F4(void *, s32);
void text_to_utf8_n(void *, void *, s32);
extern s32 func_0012DCB0(void);
extern long func_00130760(long, long);
s32 func_0017E5F0(void *, void *, s32);
void func_001962D8(s32);
s32 func_001962E8(void);
void func_00195500(void);
extern s32 net_request_check_timeout_us(void *);
extern u8 mp_network_state_us[];
__asm__(".extern D_L39_0024D860, 16");
extern MpLobbyContextView *mp_lobby_context_us;
extern u16 mp_account_message_id_us[];
extern u8 D_00197740[];

/* Sends a network request with two 32-byte names (arg1, arg2) and waits in a loop for the reply,
 * setting error codes 3, 0xC or 0xE in the global state on failure; returns 1 on success, else 0. */
s32 func_L39_006CA210(S_006CA210 *arg0, void *arg1, void *arg2) {
    Loc_006CA210 loc;
    MpLobbyContextView *g;
    MpNetworkStateView *p;
    void *obj;
    s32 r;
    s32 code;

    g = mp_lobby_context_us;
    obj = g->f54;
    if (mp_news_check_text_us(obj, arg1, 0) == 0 || mp_news_check_text_us(obj, arg2, 0) == 0) {
        g->f10 = 3;
        if (g->f14 == 0) {
            g->f14 = 3;
        }
        return 0;
    }
    loc.f00 = mp_account_message_id_us[0];
    func_001206F4((u8 *)&loc + 0x15, g->f50);
    loc.f28 = 1;
    text_to_utf8_n(loc.f2C, arg1, 0x20);
    text_to_utf8_n(loc.f4C, arg2, 0x20);
    arg0->f2D = 1;
    g->f1 = 1;
    r = 1;
    g->f8 = func_00130760(func_0012DCB0(), 0x24000);
    func_001962D8(func_0017E5F0(&loc, D_00197740, 0));
    p = (MpNetworkStateView *)mp_network_state_us;
    while (arg0->f2D != 0) {
        if (func_001962E8() != 0 || p->f2DC != 0) {
            g->f10 = 0xC;
            if (g->f14 == 0) {
                g->f14 = 0xC;
            }
            r = 0;
            break;
        }
        g->f1C = 1;
        func_00195500();
        g->f1C = 0;
        if (net_request_check_timeout_us(g) == 0) {
            r = 0;
            break;
        }
    }
    g->f1 = 0;
    arg0->f2D = 0;
    if (r != 0) {
        code = arg0->f4C;
        if (code != 0) {
            if (code == -0x3E7) {
                g->f10 = 0xE;
                if (g->f14 == 0) {
                    g->f14 = 0xE;
                }
            } else {
                g->f10 = 0xC;
                if (g->f14 == 0) {
                    g->f14 = 0xC;
                }
            }
            r = 0;
        }
        if (r != 0) {
            g->f10 = 0;
            g->f14 = 0;
        }
    }
    return r;
}
/* localdecomp:end func_L39_006CA210 */
