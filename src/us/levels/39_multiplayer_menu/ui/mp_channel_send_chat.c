#include "common.h"
#include "names/us/levels/level_39.h"

/* NTSC-U counterpart of func_L39_006DA090 (src/levels/39_multiplayer_menu/L39_006D8E90.c) */
typedef struct MpPrivateMessageRequest {
    s16 f00;
    u8 pad02[0x26];
    s32 f28;
    s32 f2C;
    u8 f30[0x40];
} MpPrivateMessageRequest;
typedef struct MpLobbyContextHead {
    u8 pad00[0x10];
    s32 f10;
    s32 f14;
    u8 pad18[0x38];
    s32 f50;
    s32 f54;
} MpLobbyContextHead;
extern MpLobbyContextHead *mp_lobby_context_us;
extern MpLobbyContextHead *mp_lobby_context_us;
s32 func_001206F4(void *, s32);
void func_001962D8(void *);
s32 func_001962E8(void);
s32 func_001206F4(void *, s32);
void func_001962D8(void *);
s32 func_001962E8(void);
void text_to_utf8_n(void *, void *, s32);
s32 func_001206F4(void *, s32);
void func_001962D8(void *);
s32 func_001962E8(void);
void text_to_utf8_n(void *, void *, s32);

/* localdecomp:start func_L39_006D7538 */
s32 mp_news_check_text_us(s32, void *, s32);
s32 func_001206F4(void *, s32);
void text_to_utf8_n(void *, void *, s32);
void *func_0017ED28(void *);
void func_001962D8(void *);
s32 func_001962E8(void);
__asm__(".extern D_L39_0024D860, 16");
extern u16 mp_channel_message_id_us[];

/* Sends a network request built from a name and a string: calls `mp_news_check_text_us` first, then
 * queues it, and sets error code 0x49 and returns 0 if the send fails. */
s32 mp_channel_send_chat_us(s32 a0, void *a1) {
    MpPrivateMessageRequest loc;
    MpLobbyContextHead *p;
    s32 r;
    s32 x;

    p = mp_lobby_context_us;
    x = p->f50;
    r = mp_news_check_text_us(p->f54, a1, 0);
    if (r != 0) {
        loc.f00 = mp_channel_message_id_us[0];
        func_001206F4((u8 *)&loc + 0x15, x);
        loc.f28 = 0;
        loc.f2C = -1;
        text_to_utf8_n(loc.f30, a1, 0x40);
        func_001962D8(func_0017ED28(&loc));
        if (func_001962E8() != 0) {
            p->f10 = 0x49;
            if (p->f14 == 0) {
                p->f14 = 0x49;
            }
            r = 0;
        }
    }
    return r;
}
/* localdecomp:end func_L39_006D7538 */
