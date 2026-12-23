#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of `mp_clan_answer_invite` (src/levels/39_multiplayer_menu/L39_006CCE90.c) */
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
extern u16 mp_buddy_message_id_us[];
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void func_001962D8(s32);
extern s32 func_001962E8(void);
extern void *mp_lobby_context_us;

/* localdecomp:start func_L39_006CB4A8 */
typedef struct {
    u8 pad0[0x14];
    u8 f14;
    u8 pad15[3];
    s32 f18;
} S_006CDC30;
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
} S_006CDC30_G;
extern u16 mp_buddy_message_id_us[];
extern u8 net_clan_all_messages_callback[];
typedef struct { u8 pad[0x2DC]; s32 f2DC; } S_006CDC30_D;
extern u8 mp_network_state_us[];
__asm__(".extern D_L39_0024D860, 16");
extern void *mp_lobby_context_us;
extern long func_0012DCB0(void);
extern long func_00130760(long, long);
extern void *func_001206F4(void *, void *);
extern s32 func_0017ED98(void *, u8 *, s32);
extern void func_001962D8(s32);
extern s32 func_001962E8(void);
extern void func_00195500(void);
extern s32 net_request_check_timeout_us(u8 *);

/* Sends a request built from the session name and arg1, then waits while it is pending, polling for
 * errors; returns 1 on success and 0 on failure or on specific error codes (also recording error
 * 0x12 in some cases). */
s32 mp_buddies_add_us(S_006CDC30 *arg0, s32 arg1) {
    S_006CDC30_G *g = (S_006CDC30_G *)mp_lobby_context_us;
    s32 r;
    struct { u16 x[1]; u8 pad2[0x13]; u8 buf[0x13]; s32 a; u8 pad3[0x4]; } l;

    void *name = g->f50;
    l.x[0] = mp_buddy_message_id_us[0];
    func_001206F4(l.buf, name);
    l.a = arg1;
    g->f1 = arg0->f14 = 1;
    g->f8 = (s32) func_00130760(func_0012DCB0(), 0x24000);
    func_001962D8(func_0017ED98(&l, net_clan_all_messages_callback, 0));
    r = 1;
    while (arg0->f14 != 0) {
        if (func_001962E8() != 0 || ((S_006CDC30_D *)mp_network_state_us)->f2DC != 0) {
            g->f10 = 0x12;
            if (g->f14 == 0) {
                g->f14 = 0x12;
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
            g->f10 = 0x12;
            if (g->f14 == 0) {
                g->f14 = 0x12;
            }
            r = 0;
        }
    }
    return r;
}
/* localdecomp:end func_L39_006CB4A8 */
