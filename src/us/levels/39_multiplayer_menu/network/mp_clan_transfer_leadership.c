#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006CF238 (src/levels/39_multiplayer_menu/L39_006CCE90.c) */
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
} A_006CEA18;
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
extern void *func_001206F4(void *, void *);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void func_001962D8(s32);
extern s32 func_001962E8(void);
extern void func_00195500(void);
extern void text_to_utf8_n(s32, s32, s32);
extern u16 mp_clan_message_id_us[];
extern u8 mp_network_state_us[];
extern void *mp_lobby_context_us;
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void *func_001206F4(void *, void *);
extern void func_001962D8(s32);
extern s32 func_001962E8(void);
extern void func_00195500(void);
extern s32 net_request_check_timeout_us(u8 *);
extern s32 mp_clan_refresh_us(A_006CEA18 *, s32);

/* localdecomp:start func_L39_006CCAB0 */
typedef struct {
    u8 pad0[0x74];
    u8 f74;
    u8 pad75[3];
    s32 f78;
} TransferLeadershipState;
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
} TransferLeadershipLobby;
typedef struct {
    u16 f0;
    u8 pad2[0x13];
    u8 f15[0x13];
    s32 f28;
    u8 f2C[0x24];
} TransferLeadershipRequest;
typedef struct {
    u8 pad0[0x2DC];
    s32 f2DC;
} TransferLeadershipNetwork;
__asm__(".extern D_L39_0024D860, 16");
extern void *mp_lobby_context_us;
extern u16 mp_clan_message_id_us[];
extern u8 net_clan_invitations_sent_callback[];
extern u8 mp_network_state_us[];
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void *func_001206F4(void *, void *);
extern void text_to_utf8_n(s32, s32, s32);
extern s32 func_0017CF78(void *, u8 *, s32);
extern void func_001962D8(s32);
extern s32 func_001962E8(void);
extern void func_00195500(void);
extern s32 net_request_check_timeout_us(u8 *);
extern s32 mp_clan_refresh_us(A_006CEA18 *, s32);

/* Builds a request buffer from the given value and name, starts it with func_0017CF78, then loops
 * pumping func_00195500 until the request finishes or an error stops it; returns 1 on success, 0 on
 * failure. */
s32 mp_clan_transfer_leadership_us(TransferLeadershipState *a0, s32 a1, void *a2) {
    s32 r;
    TransferLeadershipLobby *g;
    TransferLeadershipRequest buf;
    TransferLeadershipNetwork *p;

    void *n;

    g = (TransferLeadershipLobby *)mp_lobby_context_us;
    n = g->f50;
    buf.f0 = mp_clan_message_id_us[0];
    func_001206F4(buf.f15, n);
    buf.f28 = a1;
    text_to_utf8_n((s32)buf.f2C, (s32)a2, 0x20);
    a0->f74 = 1;
    g->f1 = 1;
    g->f8 = (s32) func_00130760(func_0012DCB0(), 0x24000);
    func_001962D8(func_0017CF78(&buf, net_clan_invitations_sent_callback, 0));
    p = (TransferLeadershipNetwork *)mp_network_state_us;
    r = 1;
    while (a0->f74) {
        if (func_001962E8() != 0 || p->f2DC != 0) {
            g->f10 = 0x16;
            if (g->f14 == 0) {
                g->f14 = 0x16;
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
    a0->f74 = 0;
    if (r) {
        if (a0->f78 == -0x3DE) {
            g->f10 = 0x23;
            if (g->f14 == 0) {
                g->f14 = 0x23;
            }
            r = 0;
        } else if (a0->f78 != 0) {
            g->f10 = 0x17;
            if (g->f14 == 0) {
                g->f14 = 0x17;
            }
            r = 0;
        }
        if (r) {
            r = mp_clan_refresh_us((A_006CEA18 *)a0, 0);
        }
    }
    return r;
}
/* localdecomp:end func_L39_006CCAB0 */
