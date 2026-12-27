#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/network/mp_player_lookup_send_private.h"
#include "structs/globals_network.h"
#include "structs/ui_types.h"
#include "structs/network_types.h"


/* declared by functions of L39_006D8E90.c, which this file was cut from */
extern struct MpLobbyContext *mp_lobby_context;
s32 mp_strcpy(void *, s32);
void net_set_request_status(void *);
s32 net_get_request_status(void);
extern u16 mp_lookup_message_id[];
void text_to_utf8_n(void *, void *, s32);
extern struct MpLobbyContext *mp_lobby_context __attribute__((section(".data")));

/* localdecomp:start func_L39_006D9E68 */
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


/*
 * Optionally check the recipient's presence, validate the text and send a direct line. Return 0 if
 * blocked or failed, otherwise 1. Tried: init placement, function-scope inits, switch.
 */
s32 mp_player_lookup_send_private(s32 service, s32 accountId, void *message, s32 skipPresence) {
    MpPrivateMessageRequest request;
    struct MpLobbyContext *lobby;
    s32 success;
    s32 connection;
    s32 news;
    void *players;

    lobby = mp_lobby_context;
    connection = (s32)lobby->connection;
    news = (s32)lobby->news;
    players = lobby->accounts;
    if (!skipPresence) {
        MpPlayerLookupSendPrivateRecord *record = (u8 *)mp_player_lookup_account_info(players, (void *)accountId);
        s32 title = 0;
        s32 detail = 0;
        if (record != 0) {
            s32 presence = record->presence;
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
        request.unk_00 = mp_lookup_message_id[0];
        mp_strcpy(request.unk_15, connection);
        request.unk_28 = 1;
        request.account_id = accountId;
        text_to_utf8_n(request.unk_30, message, 0x40);
        net_set_request_status(medius_send_chat_line(&request));
        if (net_get_request_status() != 0) {
            lobby->error = 0x3F;
            if (lobby->first_error == 0) {
                lobby->first_error = 0x3F;
            }
            success = 0;
        }
    }
    return success;
}
/* localdecomp:end func_L39_006D9E68 */
