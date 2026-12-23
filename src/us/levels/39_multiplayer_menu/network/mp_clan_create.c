#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006CEEE0 (src/levels/39_multiplayer_menu/L39_006CCE90.c) */
void *func_001206F4(void *, void *);
extern void text_to_utf8_n(s32, s32, s32);
long func_0012DCB0(void);
long func_00130760(long, long);
void func_001962D8(s32);
s32 func_001962E8(void);
void func_00195500(void);
s32 net_request_check_timeout_us(u8 *);
extern u8 mp_network_state_us[];
extern void *mp_lobby_context_us;
extern u8 mp_network_state_us[];
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void *func_001206F4(void *, void *);
extern void func_001962D8(s32);
extern s32 func_001962E8(void);
extern void func_00195500(void);
extern s32 net_request_check_timeout_us(u8 *);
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
extern u8 mp_network_state_us[];
extern void *mp_lobby_context_us;
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void *func_001206F4(void *, void *);
extern void func_001962D8(s32);
extern s32 func_001962E8(void);
extern void func_00195500(void);
extern s32 net_request_check_timeout_us(u8 *);
extern u8 mp_network_state_us[];
extern void *mp_lobby_context_us;
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void *func_001206F4(void *, void *);
extern void func_001962D8(s32);
extern s32 func_001962E8(void);
extern void func_00195500(void);
extern s32 net_request_check_timeout_us(u8 *);
typedef struct {
    s32 f0;
    char _p4[0x30 - 0x4];
    u8 f30[4];
    u8 f34;
    u8 f35;
    char _p36[0x38 - 0x36];
    s32 f38;
    char _p3C[0x5C - 0x3C];
    u8 f5C;
    char _p5D[0x60 - 0x5D];
    u32 f60;
} RefreshMembership;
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

/* localdecomp:start func_L39_006CC758 */
__asm__(".extern D_L39_0024D860, 16");
typedef struct {
    u16 f0;
    u8 pad2[0x13];
    u8 f15[0x13];
    s32 f28;
    u8 f2C[0x20];
} CreateRequest;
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
    u8 pad1D[0x33];
    void *f50;
} CreateLobby;
typedef struct {
    u8 pad0[0x64];
    u8 f64;
    u8 pad65[3];
    s32 f68;
} CreateState;
typedef struct {
    u8 pad0[0x2DC];
    s32 f2DC;
} D_006CEEE0;
extern u16 mp_clan_message_id_us[];
extern u8 net_clan_member_list_callback[];
extern void *func_001206F4(void *, void *);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern s32 func_0017CD78(void *, u8 *, s32);
extern void func_001962D8(s32);
extern s32 func_001962E8(void);
extern void func_00195500(void);
extern void text_to_utf8_n(s32, s32, s32);
extern s32 func_00183CCC(void);

/* Runs a blocking request loop: builds a request block with func_0017CD78 and func_001206F4, then
 * polls with func_001962E8 and func_00195500 until it finishes or fails. Returns 1 on success, else
 * 0; probably network code. */
s32 mp_clan_create_us(CreateState *p, void *a) {
    CreateLobby *g;
    CreateRequest x;
    void *n;
    D_006CEEE0 *d;
    s32 r;

    g = mp_lobby_context_us;
    n = g->f50;
    x.f0 = mp_clan_message_id_us[0];
    func_001206F4(x.f15, n);
    x.f28 = func_00183CCC();
    ((void (*)(void *, void *, s32))text_to_utf8_n)(x.f2C, a, 0x20);
    p->f64 = 1;
    g->f1 = 1;
    r = 1;
    g->f8 = (s32) func_00130760(func_0012DCB0(), 0x24000);
    func_001962D8(func_0017CD78(&x, net_clan_member_list_callback, 0));
    d = (D_006CEEE0 *)mp_network_state_us;
    while (p->f64) {
        if (func_001962E8() != 0 || d->f2DC != 0) {
            g->f10 = 0x15;
            if (g->f14 == 0) {
                g->f14 = 0x15;
            }
            r = 0;
            break;
        }
        g->f1C = 1;
        func_00195500();
        g->f1C = 0;
        if (!net_request_check_timeout_us((u8 *)g)) {
            r = 0;
            break;
        }
    }
    g->f1 = 0;
    p->f64 = 0;
    if (r) {
        if (p->f68 == -0x3CA) {
            g->f10 = 0x18;
            if (g->f14 == 0) {
                g->f14 = 0x18;
            }
            r = 0;
        } else if (p->f68 == -0x3E0) {
            g->f10 = 0x24;
            if (g->f14 == 0) {
                g->f14 = 0x24;
            }
            r = 0;
        } else if (p->f68 != 0) {
            g->f10 = 0x15;
            if (g->f14 == 0) {
                g->f14 = 0x15;
            }
            r = 0;
        }
        if (r) {
            r = mp_clan_refresh_us((RefreshMembership *)p, 0);
        }
    }
    return r;
}
/* localdecomp:end func_L39_006CC758 */
