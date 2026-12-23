#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006CF770 (src/levels/39_multiplayer_menu/L39_006CCE90.c) */
void *func_001206F4(void *, void *);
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
extern void *mp_lobby_context_us;
extern u16 mp_clan_message_id_us[];
extern u8 mp_network_state_us[];
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void *func_001206F4(void *, void *);
extern void func_001962D8(s32);
extern s32 func_001962E8(void);
extern void func_00195500(void);
extern s32 net_request_check_timeout_us(u8 *);
extern u16 mp_clan_message_id_us[];
extern void *func_001206F4(void *, void *);
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void func_001962D8(s32);
extern s32 func_001962E8(void);
extern void func_00195500(void);
s32 mp_clan_request_messages_us(u8 *);
s32 mp_clan_request_messages_us(u8 *);

/* localdecomp:start func_L39_006CCFE8 */
typedef struct {
    u8 pad0[0x8C];
    u8 f8C;
    u8 pad8D[3];
    s32 f90;
    u8 pad94[0x358];
    u8 f3EC;
    u8 pad3ED[7];
    u8 f3F4;
} DeleteMessageState;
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
} DeleteMessageLobby;
typedef struct {
    u16 f0;
    u8 pad2[0x13];
    u8 f15[0x13];
    s32 f28;
    u8 pad2C[4];
} DeleteMessageRequest;
typedef struct {
    u8 pad0[0x2DC];
    s32 f2DC;
} DeleteMessageNetwork;
__asm__(".extern D_L39_0024D860, 16");
extern void *mp_lobby_context_us;
extern u16 mp_clan_message_id_us[];
extern u8 mp_game_request_players_callback[];
extern u8 mp_network_state_us[];
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void *func_001206F4(void *, void *);
extern s32 func_0017D478(void *, u8 *, s32);
extern void func_001962D8(s32);
extern s32 func_001962E8(void);
extern void func_00195500(void);
extern s32 net_request_check_timeout_us(u8 *);
extern s32 mp_clan_request_messages_us(u8 *);

/* Starts an asynchronous file operation (builds a request with the file name and a1) and waits for
 * it in a loop with func_00195500, recording error code 0x1F or 0x23 in the global state on
 * failure. Returns 1 on success, else 0. */
s32 mp_clan_delete_message_us(DeleteMessageState *a0, s32 a1) {
    s32 r;
    DeleteMessageLobby *g;
    DeleteMessageRequest buf;
    DeleteMessageNetwork *p;
    void *n;

    g = (DeleteMessageLobby *)mp_lobby_context_us;
    n = g->f50;
    buf.f0 = mp_clan_message_id_us[0];
    func_001206F4(buf.f15, n);
    buf.f28 = a1;
    a0->f8C = 1;
    g->f1 = 1;
    g->f8 = (s32) func_00130760(func_0012DCB0(), 0x24000);
    func_001962D8(func_0017D478(&buf, mp_game_request_players_callback, 0));
    p = (DeleteMessageNetwork *)mp_network_state_us;
    r = 1;
    while (a0->f8C) {
        if (func_001962E8() != 0 || p->f2DC != 0) {
            g->f10 = 0x1F;
            if (g->f14 == 0) {
                g->f14 = 0x1F;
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
    a0->f8C = 0;
    if (r) {
        if (a0->f90 == -0x3DE) {
            g->f10 = 0x23;
            if (g->f14 == 0) {
                g->f14 = 0x23;
            }
            r = 0;
        } else if (a0->f90 != 0) {
            g->f10 = 0x1F;
            if (g->f14 == 0) {
                g->f14 = 0x1F;
            }
            r = 0;
        }
        if (r && a0->f3EC != 0 && a0->f3F4 == 0) {
            r = mp_clan_request_messages_us((u8 *)a0);
        }
    }
    return r;
}
/* localdecomp:end func_L39_006CCFE8 */
