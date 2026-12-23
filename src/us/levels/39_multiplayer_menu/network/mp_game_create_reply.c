#include "common.h"
#include "names/us/levels/level_39.h"

/* NTSC-U counterpart of func_L39_006D4030 (src/levels/39_multiplayer_menu/L39_006CCE90.c) */
extern void *mp_lobby_context_us;
extern void *mp_lobby_context_us;
extern void *mp_lobby_context_us;
extern void *mp_lobby_context_us;
extern void *mp_lobby_context_us;
extern void *mp_lobby_context_us;
extern void *mp_lobby_context_us;

/* localdecomp:start func_L39_006D18A8 */
__asm__(".extern D_L39_0024D860, 16");
typedef struct {
    char _p0[0x10];
    s32 f10;
    s32 f14;
    char _p18[0x24];
    s8 *f3C;
} CreateReplyLobby;
typedef struct {
    char _p0[0x18];
    s32 f18;
    s32 f1C;
} CreateReply;
void func_0019B6F8(s32);
void func_0019B8D8(s32);

/* Sets an error code in the global menu block from a result value: -0x3CF gives 0x2B, -0x3C7 gives
 * 3, other nonzero gives 0x2A (only if no code is already set); zero calls func_0019B6F8 and
 * func_0019B8D8(1). Then clears a byte flag. */
void mp_game_create_reply_us(CreateReply *arg) {
    CreateReplyLobby *g = (CreateReplyLobby *)mp_lobby_context_us;
    s8 *p = g->f3C;
    s32 k = arg->f18;

    if (k != 0) {
        switch (k) {
        case -0x3CF:
            g->f10 = 0x2B;
            if (g->f14 == 0) {
                g->f14 = 0x2B;
            }
            break;
        case -0x3C7:
            g->f10 = 3;
            if (g->f14 == 0) {
                g->f14 = 3;
            }
            break;
        default:
            g->f10 = 0x2A;
            if (g->f14 == 0) {
                g->f14 = 0x2A;
            }
            break;
        }
    } else {
        func_0019B6F8(arg->f1C);
        func_0019B8D8(1);
    }
    p[1] = 0;
}
/* localdecomp:end func_L39_006D18A8 */
