#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/network/mp_player_lookup_send_private.h"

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

/* declared by functions of L39_006D8E90.c, which this file was cut from */
extern MpLobbyContextHead *mp_lobby_context;
s32 mp_strcpy(void *, s32);
void net_set_request_status(void *);
s32 net_get_request_status(void);
extern u16 mp_lookup_message_id[];
void text_to_utf8_n(void *, void *, s32);
extern MpLobbyContextHead *mp_lobby_context __attribute__((section(".data")));

/* localdecomp:start func_L39_006D9E68 */
/* best: 75 diff with file flags (float 0.6f goes via $gp lit; --mode N --as ps2as builds it inline).
   Remaining: retail schedules lw 0x54 before the a3 branch and puts s0=0 / s2=0 in the jal / beqz delay
   slots; ours puts lw 0x54 in the bnez slot and leaves a nop. Tried: init placement, function-scope inits, switch. */
s32 mp_news_check_text(s32, void *, s32);
s32 mp_strcpy(void *, s32);
void text_to_utf8_n(void *, void *, s32);
void *medius_send_chat_line(void *);
void net_set_request_status(void *);
s32 net_get_request_status(void);
extern s32 mp_player_lookup_account_info(void *, void *);
s32 text_get(s32);
void mp_menu_message_box(void *, s32, s32, s32, s32, f32);
extern void *mp_menu_manager;
__asm__(".extern D_L39_0024D760, 16");
extern u16 mp_lookup_message_id[];

/* mp_player_lookup_send_private: (service, accountId, message, skipPresence) Optionally check
 * the recipient's presence, validate the text and send a direct line. Return 0 if blocked or
 * failed, otherwise 1. */
s32 mp_player_lookup_send_private(s32 service, s32 accountId, void *message, s32 skipPresence) {
    MpPrivateMessageRequest request;
    MpLobbyContextHead *lobby;
    s32 success;
    s32 connection;
    s32 news;
    void *players;

    lobby = mp_lobby_context;
    connection = lobby->f50;
    news = lobby->f54;
    players = *(void **)((u8 *)lobby + 0x48);
    if (!skipPresence) {
        u8 *record = (u8 *)mp_player_lookup_account_info(players, (void *)accountId);
        s32 title = 0;
        s32 detail = 0;
        if (record != 0) {
            s32 presence = *(s32 *)(record + 0x40);
            if (presence == 0) {
                title = text_get(0x1855);
            } else if (presence == 3) {
                title = text_get(0x184F);
                detail = text_get(0x1854);
            }
        }
        if (title != 0) {
            mp_menu_message_box(mp_menu_manager, title, detail, 4, 0, 0.6f);
            return 0;
        }
    }
    success = mp_news_check_text(news, message, 0);
    if (success != 0) {
        request.f00 = mp_lookup_message_id[0];
        mp_strcpy((u8 *)&request + 0x15, connection);
        request.f28 = 1;
        request.f2C = accountId;
        text_to_utf8_n(request.f30, message, 0x40);
        net_set_request_status(medius_send_chat_line(&request));
        if (net_get_request_status() != 0) {
            lobby->f10 = 0x3F;
            if (lobby->f14 == 0) {
                lobby->f14 = 0x3F;
            }
            success = 0;
        }
    }
    return success;
}
/* localdecomp:end func_L39_006D9E68 */
