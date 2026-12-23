#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006D6210 (src/levels/39_multiplayer_menu/L39_006D5208.c) */
extern void *mp_lobby_context_us;
extern u8 mp_network_state_us[];
s32 func_001206F4(void *, s32);
s32 func_0012DCB0(void);
long func_00130760(s32, long);
void func_001962D8(s32);
s32 func_001962E8(void);
void func_00195500(void);
s32 net_request_check_timeout_us(u8 *);
extern void *mp_lobby_context_us;
extern void *mp_lobby_context_us;
extern u8 mp_network_state_us[];
s32 func_001206F4(void *, s32);
s32 func_0012DCB0(void);
long func_00130760(s32, long);
void func_001962D8(s32);
s32 func_001962E8(void);
void func_00195500(void);
s32 net_request_check_timeout_us(u8 *);
s32 func_0012DCB0(void);
long func_00130760(s32, long);
s32 func_0012DCB0(void);
long func_00130760(s32, long);
void func_001962D8(s32);
s32 func_001962E8(void);
s32 func_0012DCB0(void);
long func_00130760(s32, long);
extern u16 mp_ignore_message_id_us[];
s32 func_0012DCB0(void);
long func_00130760(s32, long);
void func_001962D8(s32);
s32 func_001962E8(void);

/* localdecomp:start func_L39_006D3A80 */
typedef struct {
    u8 pad0[0x14];
    u8 f14;
    u8 pad15[3];
    s32 f18;
} AddState;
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
} AddLobby;
typedef struct {
    u16 f0;
    u8 pad2[0x26];
    s32 f28;
} AddRequest;
__asm__(".extern D_L39_0024D860, 16");
extern void *mp_lobby_context_us;
extern u16 mp_ignore_message_id_us[];
extern u8 net_forward_ignore_add_callback_us[];
extern u8 mp_network_state_us[];
s32 func_001206F4(void *, s32);
s32 func_0012DCB0(void);
long func_00130760(s32, long);
s32 func_0017EF20(void *, void *, s32);
void func_001962D8(s32);
s32 func_001962E8(void);
void func_00195500(void);
s32 net_request_check_timeout_us(u8 *);

/* Sends a network request built from arg1, waits until its done flag clears, records error code
 * 0x38 on abort, and returns 0 for reply -0x3DD or after reply -0x3DC records the error; else 1. */
s32 mp_ignore_add_us(AddState *arg0, s32 arg1) {
    AddRequest loc;
    AddLobby *g;
    u8 *p;
    s32 r;
    s32 n;

    g = mp_lobby_context_us;
    n = g->f50;
    loc.f0 = mp_ignore_message_id_us[0];
    func_001206F4((u8 *)&loc + 0x15, n);
    loc.f28 = arg1;
    arg0->f14 = 1;
    g->f1 = 1;
    r = 1;
    g->f8 = func_00130760(func_0012DCB0(), 0x24000);
    func_001962D8(func_0017EF20(&loc, net_forward_ignore_add_callback_us, 0));
    p = mp_network_state_us;
    while (arg0->f14 != 0) {
        if (func_001962E8() != 0 || *(s32 *)(p + 0x2DC) != 0) {
            g->f10 = 0x38;
            if (g->f14 == 0) {
                g->f14 = 0x38;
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
    arg0->f14 = 0;
    if (r != 0) {
        if (arg0->f18 == -0x3DD) {
            r = 0;
        } else if (arg0->f18 == -0x3DC) {
            g->f10 = 0x38;
            if (g->f14 == 0) {
                g->f14 = 0x38;
            }
        }
    }
    return r;
}
/* localdecomp:end func_L39_006D3A80 */
