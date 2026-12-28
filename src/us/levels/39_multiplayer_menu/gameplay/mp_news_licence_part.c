#include "common.h"
#include "version.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"

extern struct MpLobbyContext *mp_lobby_context_us;
s32 mp_strlen_us(void *);

/* localdecomp:start func_L39_006DB418 */
__asm__(".extern D_L39_0024D860, 16");
typedef struct {
    /* 0x00 */ char pad[0x60];
    /* 0x60 */ char a;
    /* 0x61 */ char pad2[3];
    /* 0x64 */ s32 v;
    /* 0x68 */ s32 len;
    /* 0x6C */ char text[1];
} LicencePartState;
typedef struct {
    /* 0x000 */ char pad[0x18];
    /* 0x018 */ s32 v;
    /* 0x01C */ char text[0x100];
    /* 0x11C */ u8 end;
} LicencePartReply;
void text_from_utf8_n(void *, void *, s32); /* Asia only */
s32 mp_strncpy_us(void *, void *, s32);
s32 mp_strlen_us(void *);

/* Appends a received text chunk (up to 0x100 bytes) to the global buffer, or clears it when the
 * value field is nonzero; clears the pending byte once the chunk is the last one. */
void mp_news_licence_part_us(LicencePartReply *arg0) {
    s32 v = arg0->v;
    LicencePartState *t = mp_lobby_context_us->news;
    t->v = v;
    if (v != 0) {
        t->text[0] = 0;
    } else {
        ASIA_OR(text_from_utf8_n, mp_strncpy_us)(&t->text[t->len], arg0->text, 0x100);
        if (arg0->end == 0) {
#ifdef VERSION_KR
            t->len += mp_strlen_us(&t->text[t->len]);
#else
            t->len += mp_strlen_us(arg0->text);
#endif
            return;
        }
    }
    t->a = 0;
}
/* localdecomp:end func_L39_006DB418 */
