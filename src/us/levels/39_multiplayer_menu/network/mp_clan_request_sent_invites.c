#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006D1658 (src/levels/39_multiplayer_menu/L39_006CCE90.c) */
extern void *mp_lobby_context_us;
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
extern u16 mp_clan_message_id_us[];
extern void *mp_lobby_context_us;
extern void *func_001206F4(void *, void *);
extern u16 mp_clan_message_id_us[];
void func_0014B008(void *);
void func_001962D8(s32);
s32 func_001962E8(void);

/* localdecomp:start func_L39_006CEED0 */
__asm__(".extern D_L39_0024D860, 16");
typedef struct {
    u16 f0;
    u8 pad2[0x13];
    u8 f15[0x13];
    s32 f28;
    s32 f2C;
    u8 f30[0x10];
} RequestSentInvitesRequest;
typedef struct {
    u8 pad0[0x424];
    u8 f424;
    u8 pad425[7];
    u8 f42C;
    u8 pad42D[3];
    s32 f430;
    u8 pad434[4];
    s32 f438;
} RequestSentInvitesState;
extern u16 mp_clan_message_id_us[];
extern u8 net_clan_invitations_sent_callback_us[];
extern void *func_001206F4(void *, void *);
extern void func_0014B008(void *);
extern s32 func_0017D178(void *, u8 *, s32);

/* When p->f424 is set, builds a request block (func_0017D178) and starts it with func_001962D8,
 * sets f42C = 1 and returns 0 if func_001962E8 reports an error; otherwise returns 1. */
s32 mp_clan_request_sent_invites_us(u8 *arg0) {
    RequestSentInvitesState *p = (RequestSentInvitesState *)arg0;
    s32 r = 1;
    RequestSentInvitesRequest x;

    if (p->f424 != 0) {
        void *n = *(void **)((u8 *)mp_lobby_context_us + 0x50);
        x.f0 = mp_clan_message_id_us[0];
        func_001206F4(x.f15, n);
        p->f42C = 1;
        x.f28 = 1;
        x.f2C = p->f438;
        p->f430 = (s32) func_00130760(func_0012DCB0(), 0x24000);
        func_0014B008(x.f30);
        func_001962D8(func_0017D178(&x, net_clan_invitations_sent_callback_us, 0));
        if (func_001962E8() != 0) {
            r = 0;
        }
    }
    return r;
}
/* localdecomp:end func_L39_006CEED0 */
