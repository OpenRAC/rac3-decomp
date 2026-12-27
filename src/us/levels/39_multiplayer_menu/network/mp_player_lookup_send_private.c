#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/ui_types.h"
#include "structs/network_types.h"

extern struct MpLobbyContext *mp_lobby_context_us;
s32 mp_strcpy_us(void *, s32);
void net_set_request_status_us(void *);
s32 net_get_request_status_us(void);
extern u16 mp_lookup_message_id_us[];
void text_to_utf8_n(void *, void *, s32);

/* localdecomp:start func_L39_006D7310 */
s32 mp_news_check_text_us(s32, void *, s32);
s32 mp_strcpy_us(void *, s32);
void text_to_utf8_n(void *, void *, s32);
void *medius_send_chat_line_us(void *);
void net_set_request_status_us(void *);
s32 net_get_request_status_us(void);
extern s32 mp_player_lookup_account_info_us(void *, void *);
s32 text_get_us(s32);
void mp_menu_message_box(void *, s32, s32, s32, s32, f32);
extern void *D_001DC1E4_sda;
__asm__(".extern D_L39_0024D860, 16");


/*
 * Tried: init placement, function-scope inits, switch. Sends a request with a2 as 64 bytes of
 * payload and the id a1: unless a3 is set, first shows a help message (text ids 0x1855 or 0x184F)
 * and returns 0 if the item's state forbids it; sets error code 0x3F on failure, else returns the
 * result.
 */
s32 mp_player_lookup_send_private_us(s32 a0, s32 a1, void *a2, s32 a3) {
    MpPrivateMessageRequest loc;
    struct MpLobbyContext *p;
    s32 r;
    s32 x;
    s32 y;
    void *z;

    p = mp_lobby_context_us;
    x = (s32)p->connection;
    y = (s32)p->news;
    z = p->accounts;
    if (!a3) {
        MpPlayerLookupSendPrivateRecord *q = (u8 *)mp_player_lookup_account_info_us(z, (void *)a1);
        s32 s1 = 0;
        s32 s2 = 0;
        if (q != 0) {
            s32 t = q->presence;
            if (t == 0) {
                s1 = text_get_us(0x1855);
            } else if (t == 3) {
                s1 = text_get_us(0x184F);
                s2 = text_get_us(0x1854);
            }
        }
        if (s1 != 0) {
            mp_menu_message_box(D_001DC1E4_sda, s1, s2, 4, 0, 0.6f);
            return 0;
        }
    }
    r = mp_news_check_text_us(y, a2, 0);
    if (r != 0) {
        loc.unk_00 = mp_lookup_message_id_us[0];
        mp_strcpy_us(loc.unk_15, x);
        loc.unk_28 = 1;
        loc.account_id = a1;
        text_to_utf8_n(loc.unk_30, a2, 0x40);
        net_set_request_status_us(medius_send_chat_line_us(&loc));
        if (net_get_request_status_us() != 0) {
            p->error = 0x3F;
            if (p->first_error == 0) {
                p->first_error = 0x3F;
            }
            r = 0;
        }
    }
    return r;
}
/* localdecomp:end func_L39_006D7310 */
