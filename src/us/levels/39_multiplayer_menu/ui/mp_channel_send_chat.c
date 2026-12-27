#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/ui_types.h"

extern struct MpLobbyContext *mp_lobby_context_us;
s32 mp_strcpy_us(void *, s32);
void net_set_request_status_us(void *);
s32 net_get_request_status_us(void);
s32 mp_strcpy_us(void *, s32);
void net_set_request_status_us(void *);
s32 net_get_request_status_us(void);
void text_to_utf8_n(void *, void *, s32);
s32 mp_strcpy_us(void *, s32);
void net_set_request_status_us(void *);
s32 net_get_request_status_us(void);
void text_to_utf8_n(void *, void *, s32);

/* localdecomp:start func_L39_006D7538 */
s32 mp_news_check_text_us(s32, void *, s32);
s32 mp_strcpy_us(void *, s32);
void text_to_utf8_n(void *, void *, s32);
void *medius_send_chat_line_us(void *);
void net_set_request_status_us(void *);
s32 net_get_request_status_us(void);
__asm__(".extern D_L39_0024D860, 16");
extern u16 mp_channel_message_id_us[];

/* Sends a network request built from a name and a string: calls `mp_news_check_text_us` first, then
 * queues it, and sets error code 0x49 and returns 0 if the send fails. */
s32 mp_channel_send_chat_us(s32 a0, void *a1) {
    MpPrivateMessageRequest loc;
    struct MpLobbyContext *p;
    s32 r;
    s32 x;

    p = mp_lobby_context_us;
    x = (s32)p->connection;
    r = mp_news_check_text_us((s32)p->news, a1, 0);
    if (r != 0) {
        loc.unk_00 = mp_channel_message_id_us[0];
        mp_strcpy_us(loc.unk_15, x);
        loc.unk_28 = 0;
        loc.account_id = -1;
        text_to_utf8_n(loc.unk_30, a1, 0x40);
        net_set_request_status_us(medius_send_chat_line_us(&loc));
        if (net_get_request_status_us() != 0) {
            p->error = 0x49;
            if (p->first_error == 0) {
                p->first_error = 0x49;
            }
            r = 0;
        }
    }
    return r;
}
/* localdecomp:end func_L39_006D7538 */
