#include "common.h"
#include "names/us/levels/level_39.h"

/* NTSC-U counterpart of func_L39_006DDF78 (src/levels/39_multiplayer_menu/L39_006DC228.c) */
extern void *mp_lobby_context_us;
extern void *mp_lobby_context_us;
extern void *mp_lobby_context_us;
extern void *mp_lobby_context_us;
extern void *mp_lobby_context_us;
s32 func_00120884(void *);
extern void *mp_lobby_context_us;

/* localdecomp:start func_L39_006DB418 */
__asm__(".extern D_L39_0024D860, 16");
typedef struct { char pad[0x60]; char a; char pad2[3]; s32 v; s32 len; char text[1]; } LicencePartState;
typedef struct { char pad[0x54]; LicencePartState *p; } LicencePartLobby;
typedef struct { char pad[0x18]; s32 v; char text[0x100]; u8 end; } LicencePartReply;
extern void *mp_lobby_context_us;
s32 func_00120D28(void *, void *, s32);
s32 func_00120884(void *);

/* Appends a received text chunk (up to 0x100 bytes) to the global buffer, or clears it when the
 * value field is nonzero; clears the pending byte once the chunk is the last one. */
void mp_news_licence_part_us(LicencePartReply *arg0) {
    s32 v = arg0->v;
    LicencePartState *t = ((LicencePartLobby *)mp_lobby_context_us)->p;
    t->v = v;
    if (v != 0) {
        t->text[0] = 0;
    } else {
        func_00120D28(&t->text[t->len], arg0->text, 0x100);
        if (arg0->end == 0) {
            t->len += func_00120884(arg0->text);
            return;
        }
    }
    t->a = 0;
}
/* localdecomp:end func_L39_006DB418 */
