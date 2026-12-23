#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006D31B8 (src/levels/39_multiplayer_menu/L39_006CCE90.c) */
extern void *mp_lobby_context_us;
extern u8 mp_network_state_us[];
extern void *mp_lobby_context_us;
extern void *mp_lobby_context_us;
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void func_001962D8(s32);
extern s32 func_001962E8(void);
extern void *mp_lobby_context_us;
void *func_001206F4(void *, void *);
long func_0012DCB0(void);
long func_00130760(long, long);
void func_001962D8(s32);
s32 func_001962E8(void);
void func_00195500(void);
s32 net_request_check_timeout_us(u8 *);
extern u16 mp_clan_message_id_us[];
extern u8 mp_network_state_us[];
extern void *mp_lobby_context_us;
extern u8 mp_network_state_us[];
extern void *func_001206F4(void *, void *);
extern u16 mp_clan_message_id_us[];
void func_001962D8(s32);
s32 func_001962E8(void);
extern u16 mp_clan_message_id_us[];
extern void *func_001206F4(void *, void *);
extern u16 mp_clan_message_id_us[];
extern void *func_001206F4(void *, void *);
extern u16 mp_clan_message_id_us[];
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void func_001962D8(s32);
extern s32 func_001962E8(void);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern s32 func_001962E8(void);
extern u16 mp_clan_message_id_us[];
extern u16 mp_clan_message_id_us[];
extern void *mp_lobby_context_us;
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void *func_001206F4(void *, void *);
extern void func_001962D8(s32);
extern s32 func_001962E8(void);

/* localdecomp:start func_L39_006D0A30 */
__asm__(".extern D_L39_0024D860, 16");
typedef struct {
    u16 f0;
    u8 pad2[0x13];
    u8 f15[0x13];
    s32 f28;
    s32 f2C;
} FindByIdRequest;
typedef struct {
    u8 pad0[0x220];
    u8 f220;
    u8 pad221[3];
    u8 f224[0x18];
    s32 f23C;
} FindByIdState;
typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[6];
    s32 f8;
    u8 padC[4];
    s32 f10;
    s32 f14;
    u8 pad18[4];
    u8 f1C;
    u8 pad1D[0x33];
    void *f50;
} FindByIdLobby;
typedef struct {
    u8 pad[0x2DC];
    s32 f2DC;
} FindByIdNetwork;
extern u8 net_clan_by_id_callback_us[];
extern u8 mp_network_state_us[];
extern s32 func_0017CEF8(void *, u8 *, s32);
extern void func_00195500(void);
extern s32 net_request_check_timeout_us(u8 *);

/* follows func_L39_006DCAD0 */
/* Sends a network request built from arg1 and arg2, waits until its done flag clears, records error
 * code 0x27 on abort or failure, and returns a pointer to the reply buffer on success or 0. */
void *mp_clan_find_by_id_us(FindByIdState *arg0, s32 arg1, s32 arg2) {
    FindByIdLobby *g = mp_lobby_context_us;
    FindByIdNetwork *p;
    s32 r;
    FindByIdRequest loc;
    void *t;
    s32 one;

    t = g->f50;
    loc.f0 = mp_clan_message_id_us[0];
    func_001206F4(loc.f15, t);
    loc.f28 = arg1;
    loc.f2C = arg2;
    arg0->f220 = 1;
    g->f1 = 1;
    r = 1;
    g->f8 = (s32) func_00130760(func_0012DCB0(), 0x24000);
    func_001962D8(func_0017CEF8(&loc, net_clan_by_id_callback_us, 0));
    p = (FindByIdNetwork *)mp_network_state_us;
    while (arg0->f220 != 0) {
        if (func_001962E8() != 0 || p->f2DC != 0) {
            g->f10 = 0x27;
            if (g->f14 == 0) {
                g->f14 = 0x27;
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
    arg0->f220 = 0;
    if (r != 0) {
        if (arg0->f23C != 0) {
            g->f10 = 0x27;
            if (g->f14 == 0) {
                g->f14 = 0x27;
            }
            r = 0;
        }
    }
    return r != 0 ? arg0->f224 : 0;
}
/* localdecomp:end func_L39_006D0A30 */
