#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006CF920 (src/levels/39_multiplayer_menu/L39_006CCE90.c) */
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
extern void *mp_lobby_context_us;
extern u16 mp_clan_message_id_us[];
extern u8 mp_network_state_us[];
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void *func_001206F4(void *, void *);
extern void text_to_utf8_n(s32, s32, s32);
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
extern void text_to_utf8_n(s32, s32, s32);
extern void text_to_utf8_n(s32, s32, s32);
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

/* localdecomp:start func_L39_006CD198 */
typedef struct {
    u16 f0;
    u8 pad2[0x13];
    u8 f15[0x13];
    s32 f28;
    u8 f2C[0xD0];
} ChallengeRequest;
typedef struct {
    u8 pad0[0x94];
    u8 f94;
    u8 pad95[3];
    s32 f98;
    u8 pad9C[0x438];
    u8 f4D4;
    u8 pad4D5[3];
    s32 f4D8;
    u8 f4DC;
    u8 pad4DD[7];
    u8 f4E4;
} ChallengeState;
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
} ChallengeLobby;
typedef struct { u8 pad[0x2DC]; s32 f2DC; } D_006CF920;
extern u16 mp_clan_message_id_us[];
extern u8 net_forward_game_list_filter_remove_callback[];
__asm__(".extern D_L39_0024D860, 16");
extern void *mp_lobby_context_us;
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void *func_001206F4(void *, void *);
extern void text_to_utf8_n(s32, s32, s32);
extern s32 func_0017D4F8(void *, u8 *, s32);
extern void func_001962D8(s32);
extern s32 func_001962E8(void);
extern void func_00195500(void);
extern s32 net_request_check_timeout_us(u8 *);
extern s32 mp_clan_request_challenges_us(void *, s32, s32);

/* Sends a network request built from arg1 and arg2, then loops waiting until its done flag clears,
 * recording an error code (0x20 or 0x23) on abort or failure; returns 1 on success, and finishes
 * with a follow-up call when the reply asks for it. */
s32 mp_clan_challenge_us(ChallengeState *arg0, s32 arg1, s32 arg2) {
    ChallengeLobby *g = (ChallengeLobby *)mp_lobby_context_us;
    s32 r;
    ChallengeRequest l;

    void *n = g->f50;

    l.f0 = mp_clan_message_id_us[0];
    func_001206F4(l.f15, n);
    l.f28 = arg1;
    text_to_utf8_n((s32)l.f2C, arg2, 200);
    g->f1 = arg0->f94 = 1;
    g->f8 = (s32) func_00130760(func_0012DCB0(), 0x24000);
    func_001962D8(func_0017D4F8(&l, net_forward_game_list_filter_remove_callback, 0));
    r = 1;
    while (arg0->f94 != 0) {
        if (func_001962E8() != 0 || ((D_006CF920 *)mp_network_state_us)->f2DC != 0) {
            g->f10 = 0x20;
            if (g->f14 == 0) {
                g->f14 = 0x20;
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
    arg0->f94 = 0;
    if (r != 0) {
        if (arg0->f98 == -0x3DE) {
            g->f10 = 0x23;
            if (g->f14 == 0) {
                g->f14 = 0x23;
            }
            r = 0;
        } else if (arg0->f98 != 0) {
            g->f10 = 0x20;
            if (g->f14 == 0) {
                g->f14 = 0x20;
            }
            r = 0;
        }
    }
    if (r != 0 && arg0->f4DC != 0 && arg0->f4E4 == 0) {
        r = mp_clan_request_challenges_us(arg0, arg0->f4D4, arg0->f4D8);
    }
    return r;
}
/* localdecomp:end func_L39_006CD198 */
