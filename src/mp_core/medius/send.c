#include "common.h"
#include "structs/mp_dme_item.h"
#include "structs/mp_medius.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void *medius_connection;
extern s32 medius_send_lobby_message(s32, s32, s32, void *);
extern void *medius_reply_contexts[124];
extern LobbyCallback medius_reply_callbacks[124];
extern s16 medius_initialized_0017E480;
extern void medius_restore_filter(void *);
typedef void (*LobbyCallback_0017DE30)(void *, void *);
extern LobbyCallback_0017DE30 medius_reply_callbacks[124];
extern void medius_restore_filter();
/* --- end of declarations from other files --- */

/* localdecomp:start medius_send_presence_update */
/* medius_send_presence_update: Send the presence update in request (1/0x49, 0x18 bytes). Return 0
 * on success, -15 before initialization, -16 offline or -5 on send failure. */
s32 medius_send_presence_update(u8 *request) {
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    request[0x10] = 0;
    return medius_send_lobby_message(1, 0x49, 0x18, request) ? -5 : 0;
}
/* localdecomp:end medius_send_presence_update */

/* localdecomp:start medius_send_session_open */
/* medius_send_session_open: Send the session open in request (1/0x03, 0x1C bytes). Save callback
 * and context in slot 1. Return 0 on success, -15 before initialization, -16 offline or -5 on
 * send failure. */
s32 medius_send_session_open(u8 *request, LobbyCallback callback, void *context) {
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    request[0x14] = 0;
    medius_reply_callbacks[1] = callback;
    medius_reply_contexts[1] = context;
    return medius_send_lobby_message(1, 0x3, 0x1C, request) ? -5 : 0;
}
/* localdecomp:end medius_send_session_open */

/* localdecomp:start medius_send_session_close */
/* medius_send_session_close: Send the session close in request (1/0x05, 0x26 bytes). Save
 * callback and context in slot 2. Return 0 on success, -15 before initialization, -16 offline or
 * -5 on send failure. A missing session key returns -19. */
s32 medius_send_session_close(s8 *request, LobbyCallback callback, void *context) {
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    if (!request || !request[0x15]) {
        return -19;
    }
    request[0x25] = 0;
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    medius_reply_callbacks[2] = callback;
    medius_reply_contexts[2] = context;
    return medius_send_lobby_message(1, 0x5, 0x26, request) ? -5 : 0;
}
/* localdecomp:end medius_send_session_close */

/* Terminate each request field before dispatch. The library checks
 * the lobby state and connection before recording the reply callback. */
extern s16 medius_initialized_0017E480;
extern void *medius_connection;
extern s32 medius_send_lobby_message(s32, s32, s32, void *);
extern void *medius_reply_contexts[124];
extern LobbyCallback medius_reply_callbacks[124];

/* localdecomp:start medius_send_dnas_signature_report */
/* medius_send_dnas_signature_report: Send the DNAS signature report in request (4/0x0A, 0x50
 * bytes). Return 0 on success, -15 before initialization, -16 offline or -5 on send failure. */
s32 medius_send_dnas_signature_report(u8 *request) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    return medius_send_lobby_message(4, 0xA, 0x50, request) ? -5 : 0;
}
/* localdecomp:end medius_send_dnas_signature_report */

/* localdecomp:start medius_send_login */
/* medius_send_login: Send the login in request (1/0x07, 0x66 bytes). Save callback and context in
 * slot 4. Return 0 on success, -15 before initialization, -16 offline or -5 on send failure. */
s32 medius_send_login(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    request[0x45] = 0;
    request[0x65] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[4] = callback;
    medius_reply_contexts[4] = context;
    return medius_send_lobby_message(1, 0x7, 0x66, request) ? -5 : 0;
}
/* localdecomp:end medius_send_login */

/* localdecomp:start medius_send_logout */
/* medius_send_logout: Send the logout in request (1/0x15, 0x26 bytes). Save callback and context
 * in slot 5. Return 0 on success, -15 before initialization, -16 offline or -5 on send failure. */
s32 medius_send_logout(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[5] = callback;
    medius_reply_contexts[5] = context;
    return medius_send_lobby_message(1, 0x15, 0x26, request) ? -5 : 0;
}
/* localdecomp:end medius_send_logout */
LINKER_REMNANT("asm/mp_core/remnants", func_0017E5E8);

/* localdecomp:start medius_send_career_stats_upload */
/* medius_send_career_stats_upload: Send the career stats upload in request (1/0x11, 0x126 bytes).
 * Save callback and context in slot 9. Return 0 on success, -15 before initialization, -16
 * offline or -5 on send failure. */
s32 medius_send_career_stats_upload(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    request[0x125] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[9] = callback;
    medius_reply_contexts[9] = context;
    return medius_send_lobby_message(1, 0x11, 0x126, request) ? -5 : 0;
}
/* localdecomp:end medius_send_career_stats_upload */
LINKER_REMNANT("asm/mp_core/remnants", func_0017E680);

/* localdecomp:start medius_send_game_create */
/* medius_send_game_create: Send the game create in request (1/0xF4, 0xD4 bytes). Save callback
 * and context in slot 15. Return 0 on success, -15 before initialization, -16 offline or -5 on
 * send failure. */
s32 medius_send_game_create(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    request[0x77] = 0;
    request[0x97] = 0;
    request[0xB7] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[15] = callback;
    medius_reply_contexts[15] = context;
    return medius_send_lobby_message(1, 0xF4, 0xD4, request) ? -5 : 0;
}
/* localdecomp:end medius_send_game_create */

/* localdecomp:start medius_send_chat_text_check */
/* medius_send_chat_text_check: Send the chat text check in request (1/0x98, 0x6C bytes). Save
 * callback and context in slot 51. Return 0 on success, -15 before initialization, -16 offline or
 * -5 on send failure. */
s32 medius_send_chat_text_check(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    request[0x6B] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[51] = callback;
    medius_reply_contexts[51] = context;
    return medius_send_lobby_message(1, 0x98, 0x6C, request) ? -5 : 0;
}
/* localdecomp:end medius_send_chat_text_check */

/* localdecomp:start medius_send_channel_create */
/* medius_send_channel_create: Send the channel create in request (4/0x14, 0xA4 bytes). Save
 * callback and context in slot 17. Return 0 on success, -15 before initialization, -16 offline or
 * -5 on send failure. */
s32 medius_send_channel_create(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    request[0x6F] = 0;
    request[0x8F] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[17] = callback;
    medius_reply_contexts[17] = context;
    return medius_send_lobby_message(4, 0x14, 0xA4, request) ? -5 : 0;
}
/* localdecomp:end medius_send_channel_create */

typedef struct {
    u8 pad00[0x14];
    u8 messageIdEnd;
    u8 pad15[0x10];
    u8 sessionKeyEnd;
    u8 pad26[0x29];
    u8 passwordEnd;
    s32 mode;
} LobbySession;
typedef struct {
    u32 version;
    void (*callback)(LobbyReply *);
    u32 data[6];
} LobbyOpen;
typedef struct {
    u32 data[4];
} LobbyOpenResult;
extern s16 medius_initialized_0017E480;
extern void *medius_connection;
extern u32 medius_join_callback;
extern u32 medius_join_context;
extern s32 dme_default_address_options(void *);
extern void medius_copy_login_endpoint(void *);
extern void medius_address_reply(LobbyReply *);
extern void medius_set_address_state(s32);
extern void medius_defer_game_request(s32, const void *);
extern s32 dme_resolve_address(void *, void *);
extern s32 medius_send_lobby_message(s32, s32, s32, void *);

/* localdecomp:start medius_send_game_join */
/* medius_send_game_join: Save callback and context for the game join in session. Mode 2 defers
 * sending until address discovery completes. Return 0 or a negative connection, lookup or send
 * error. */
s32 medius_send_game_join(LobbySession *session, u32 callback, u32 context) {
    LobbyOpen request;
    LobbyOpenResult reply;
    s32 mode;
    s32 result;

    session->messageIdEnd = 0;
    session->sessionKeyEnd = 0;
    session->passwordEnd = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (medius_connection == 0) {
        return -16;
    }

    mode = session->mode;
    medius_join_callback = callback;
    medius_join_context = context;
    if (mode == 2) {
        if (dme_default_address_options(&request)) {
            return -2;
        }
        medius_copy_login_endpoint(request.data);
        request.callback = medius_address_reply;
        medius_set_address_state(3);
        /* Keep the join payload while the address callback runs. */
        medius_defer_game_request(0x2C, session);
        result = dme_resolve_address(&request, &reply);
        if (result) {
            medius_set_address_state(0);
            return -2;
        }
        return result;
    }
    if (medius_send_lobby_message(1, 0xF3, 0xC4, session)) {
        return -5;
    }
    return 0;
}
/* localdecomp:end medius_send_game_join */

/* localdecomp:start medius_send_channel_join */
/* medius_send_channel_join: Send the channel join in request (1/0x25, 0x4C bytes). Save callback
 * and context in slot 19. Return 0 on success, -15 before initialization, -16 offline or -5 on
 * send failure. */
s32 medius_send_channel_join(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    request[0x4B] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[19] = callback;
    medius_reply_contexts[19] = context;
    return medius_send_lobby_message(1, 0x25, 0x4C, request) ? -5 : 0;
}
/* localdecomp:end medius_send_channel_join */
LINKER_REMNANT("asm/mp_core/remnants", func_0017E9A0);

/* localdecomp:start medius_send_game_player_list */
/* medius_send_game_player_list: Send the game player list in request (1/0x2F, 0x2C bytes). Save
 * callback and context in slot 14. Return 0 on success, -15 before initialization, -16 offline or
 * -5 on send failure. */
s32 medius_send_game_player_list(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[14] = callback;
    medius_reply_contexts[14] = context;
    return medius_send_lobby_message(1, 0x2F, 0x2C, request) ? -5 : 0;
}
/* localdecomp:end medius_send_game_player_list */

/* localdecomp:start medius_send_account_info */
/* medius_send_account_info: Send the account info in request (1/0x31, 0x2C bytes). Save callback
 * and context in slot 22. Return 0 on success, -15 before initialization, -16 offline or -5 on
 * send failure. */
s32 medius_send_account_info(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[22] = callback;
    medius_reply_contexts[22] = context;
    return medius_send_lobby_message(1, 0x31, 0x2C, request) ? -5 : 0;
}
/* localdecomp:end medius_send_account_info */

/* localdecomp:start medius_send_game_info */
/* medius_send_game_info: Send the game info in request (1/0x33, 0x2C bytes). Save callback and
 * context in slot 23. Return 0 on success, -15 before initialization, -16 offline or -5 on send
 * failure. */
s32 medius_send_game_info(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[23] = callback;
    medius_reply_contexts[23] = context;
    return medius_send_lobby_message(1, 0x33, 0x2C, request) ? -5 : 0;
}
/* localdecomp:end medius_send_game_info */

/* localdecomp:start medius_send_channel_info */
/* medius_send_channel_info: Send the channel info in request (1/0x35, 0x2C bytes). Save callback
 * and context in slot 24. Return 0 on success, -15 before initialization, -16 offline or -5 on
 * send failure. */
s32 medius_send_channel_info(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[24] = callback;
    medius_reply_contexts[24] = context;
    return medius_send_lobby_message(1, 0x35, 0x2C, request) ? -5 : 0;
}
/* localdecomp:end medius_send_channel_info */

/* localdecomp:start medius_send_player_find */
/* medius_send_player_find: Send the player find in request (1/0x39, 0x50 bytes). Save callback
 * and context in slot 26. Return 0 on success, -15 before initialization, -16 offline or -5 on
 * send failure. */
s32 medius_send_player_find(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    request[0x4F] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[26] = callback;
    medius_reply_contexts[26] = context;
    return medius_send_lobby_message(1, 0x39, 0x50, request) ? -5 : 0;
}
/* localdecomp:end medius_send_player_find */

/* localdecomp:start medius_send_chat_line */
/* medius_send_chat_line: Send the chat line in request (1/0x3B, 0x70 bytes). Return 0 on success,
 * -15 before initialization, -16 offline or -5 on send failure. */
s32 medius_send_chat_line(u8 *request) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    request[0x6F] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    return medius_send_lobby_message(1, 0x3B, 0x70, request) ? -5 : 0;
}
/* localdecomp:end medius_send_chat_line */
LINKER_REMNANT("asm/mp_core/remnants", func_0017ECA0);

/* localdecomp:start medius_send_buddy_add */
/* medius_send_buddy_add: Send the buddy add in request (1/0x3F, 0x2C bytes). Save callback and
 * context in slot 29. Return 0 on success, -15 before initialization, -16 offline or -5 on send
 * failure. */
s32 medius_send_buddy_add(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[29] = callback;
    medius_reply_contexts[29] = context;
    return medius_send_lobby_message(1, 0x3F, 0x2C, request) ? -5 : 0;
}
/* localdecomp:end medius_send_buddy_add */

/* localdecomp:start medius_send_buddy_remove */
/* medius_send_buddy_remove: Send the buddy remove in request (1/0x41, 0x2C bytes). Save callback
 * and context in slot 30. Return 0 on success, -15 before initialization, -16 offline or -5 on
 * send failure. */
s32 medius_send_buddy_remove(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[30] = callback;
    medius_reply_contexts[30] = context;
    return medius_send_lobby_message(1, 0x41, 0x2C, request) ? -5 : 0;
}
/* localdecomp:end medius_send_buddy_remove */
LINKER_REMNANT("asm/mp_core/remnants", func_0017EDA8);

/* localdecomp:start medius_send_ignore_list */
/* medius_send_ignore_list: Send the ignore list in request (1/0xC0, 0x26 bytes). Save callback
 * and context in slot 33. Return 0 on success, -15 before initialization, -16 offline or -5 on
 * send failure. */
s32 medius_send_ignore_list(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[33] = callback;
    medius_reply_contexts[33] = context;
    return medius_send_lobby_message(1, 0xC0, 0x26, request) ? -5 : 0;
}
/* localdecomp:end medius_send_ignore_list */

/* localdecomp:start medius_send_ignore_add */
/* medius_send_ignore_add: Send the ignore add in request (1/0xC2, 0x2C bytes). Save callback and
 * context in slot 34. Return 0 on success, -15 before initialization, -16 offline or -5 on send
 * failure. */
s32 medius_send_ignore_add(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[34] = callback;
    medius_reply_contexts[34] = context;
    return medius_send_lobby_message(1, 0xC2, 0x2C, request) ? -5 : 0;
}
/* localdecomp:end medius_send_ignore_add */

/* localdecomp:start medius_send_ignore_remove */
/* medius_send_ignore_remove: Send the ignore remove in request (1/0xC4, 0x2C bytes). Save
 * callback and context in slot 35. Return 0 on success, -15 before initialization, -16 offline or
 * -5 on send failure. */
s32 medius_send_ignore_remove(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[35] = callback;
    medius_reply_contexts[35] = context;
    return medius_send_lobby_message(1, 0xC4, 0x2C, request) ? -5 : 0;
}
/* localdecomp:end medius_send_ignore_remove */

/* localdecomp:start medius_send_licence_text */
/* medius_send_licence_text: Send the licence text in request (1/0x47, 0x2C bytes). Save callback
 * and context in slot 36. Return 0 on success, -15 before initialization, -16 offline or -5 on
 * send failure. */
s32 medius_send_licence_text(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[36] = callback;
    medius_reply_contexts[36] = context;
    return medius_send_lobby_message(1, 0x47, 0x2C, request) ? -5 : 0;
}
/* localdecomp:end medius_send_licence_text */

/* localdecomp:start medius_send_player_stats_report */
/* medius_send_player_stats_report: Send the player stats report in request (1/0x01, 0x118 bytes).
 * Return 0 on success, -15 before initialization, -16 offline or -5 on send failure. */
s32 medius_send_player_stats_report(u8 *request) {
    request[0x10] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    return medius_send_lobby_message(1, 0x1, 0x118, request) ? -5 : 0;
}
/* localdecomp:end medius_send_player_stats_report */

extern s16 medius_initialized_0017E480;
extern void *medius_connection;
extern s32 medius_send_lobby_message(s32, s32, s32, void *);

/* localdecomp:start medius_send_game_report */
/* medius_send_game_report: Send the game report in request (1/0x00, 0x180 bytes). Return 0 on
 * success, -15 before initialization, -16 offline or -5 on send failure. */
s32 medius_send_game_report(u8 *request) {
    request[0x10] = 0;
    request[0x5B] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    return medius_send_lobby_message(1, 0, 0x180, request) ? -5 : 0;
}
/* localdecomp:end medius_send_game_report */

/* localdecomp:start medius_send_game_leave_report */
/* medius_send_game_leave_report: Send the game leave report in request (1/0x02, 0x7C bytes).
 * Return 0 on success, -15 before initialization, -16 offline or -5 on send failure. */
s32 medius_send_game_leave_report(u8 *request) {
    request[0x10] = 0;
    request[0x57] = 0;
    request[0x77] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    return medius_send_lobby_message(1, 0x2, 0x7C, request) ? -5 : 0;
}
/* localdecomp:end medius_send_game_leave_report */

/* localdecomp:start medius_send_news */
/* medius_send_news: Send the news in request (1/0x4B, 0x2C bytes). Save callback and context in
 * slot 37. Return 0 on success, -15 before initialization, -16 offline or -5 on send failure. */
s32 medius_send_news(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[37] = callback;
    medius_reply_contexts[37] = context;
    return medius_send_lobby_message(1, 0x4B, 0x2C, request) ? -5 : 0;
}
/* localdecomp:end medius_send_news */

/* localdecomp:start medius_send_all_news */
/* medius_send_all_news: Send the all news in request (1/0x4C, 0x2C bytes). Save callback and
 * context in slot 37. Return 0 on success, -15 before initialization, -16 offline or -5 on send
 * failure. */
s32 medius_send_all_news(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[37] = callback;
    medius_reply_contexts[37] = context;
    return medius_send_lobby_message(1, 0x4C, 0x2C, request) ? -5 : 0;
}
/* localdecomp:end medius_send_all_news */

/* localdecomp:start medius_send_game_list_filter_add */
/* medius_send_game_list_filter_add: Send the game list filter add in request (1/0x4E, 0x34
 * bytes). Save callback and context in slot 38. Return 0 on success, -15 before initialization,
 * -16 offline or -5 on send failure. */
s32 medius_send_game_list_filter_add(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[38] = callback;
    medius_reply_contexts[38] = context;
    return medius_send_lobby_message(1, 0x4E, 0x34, request) ? -5 : 0;
}
/* localdecomp:end medius_send_game_list_filter_add */

/* localdecomp:start medius_send_game_list_filter_remove */
/* medius_send_game_list_filter_remove: Send the game list filter remove in request (1/0x50, 0x2C
 * bytes). Save callback and context in slot 39. Return 0 on success, -15 before initialization,
 * -16 offline or -5 on send failure. */
s32 medius_send_game_list_filter_remove(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[39] = callback;
    medius_reply_contexts[39] = context;
    return medius_send_lobby_message(1, 0x50, 0x2C, request) ? -5 : 0;
}
/* localdecomp:end medius_send_game_list_filter_remove */
LINKER_REMNANT("asm/mp_core/remnants", func_0017F2D8);

extern s32 medius_message_counter;
extern s32 medius_format_message_id(char *, s32, s32, char *);

/* localdecomp:start medius_make_message_id */
/* medius_make_message_id: Format key and a rolling counter into messageId for requestType. Wrap
 * after 999 and return 0. */
s32 medius_make_message_id(char *key, s32 requestType, char *messageId) {
    key[0x10] = 0;
    messageId[0x14] = 0;
    medius_format_message_id(key, medius_message_counter, requestType, messageId);
    if (medius_message_counter >= 999) {
        medius_message_counter = 0;
    } else {
        medius_message_counter++;
    }
    return 0;
}
/* localdecomp:end medius_make_message_id */
TEXT_PADDING(8);

/* localdecomp:start medius_send_keep_alive */
/* medius_send_keep_alive: Send the keep alive in request (1/0x1B, 0x26 bytes). Save callback and
 * context in slot 42. Return 0 on success, -15 before initialization, -16 offline or -5 on send
 * failure. */
s32 medius_send_keep_alive(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[42] = callback;
    medius_reply_contexts[42] = context;
    return medius_send_lobby_message(1, 0x1B, 0x26, request) ? -5 : 0;
}
/* localdecomp:end medius_send_keep_alive */

/* localdecomp:start medius_send_world_security */
/* medius_send_world_security: Send the world security in request (1/0x88, 0x30 bytes). Save
 * callback and context in slot 43. Return 0 on success, -15 before initialization, -16 offline or
 * -5 on send failure. */
s32 medius_send_world_security(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[43] = callback;
    medius_reply_contexts[43] = context;
    return medius_send_lobby_message(1, 0x88, 0x30, request) ? -5 : 0;
}
/* localdecomp:end medius_send_world_security */
LINKER_REMNANT("asm/mp_core/remnants", func_0017F460);

/* localdecomp:start medius_send_account_id */
/* medius_send_account_id: Send the account ID in request (1/0x17, 0x46 bytes). Save callback and
 * context in slot 3. Return 0 on success, -15 before initialization, -16 offline or -5 on send
 * failure. */
s32 medius_send_account_id(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[3] = callback;
    medius_reply_contexts[3] = context;
    return medius_send_lobby_message(1, 0x17, 0x46, request) ? -5 : 0;
}
/* localdecomp:end medius_send_account_id */

/* localdecomp:start medius_send_city_list */
/* medius_send_city_list: Send the city list in request (1/0x8C, 0x26 bytes). Save callback and
 * context in slot 45. Return 0 on success, -15 before initialization, -16 offline or -5 on send
 * failure. */
s32 medius_send_city_list(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[45] = callback;
    medius_reply_contexts[45] = context;
    return medius_send_lobby_message(1, 0x8C, 0x26, request) ? -5 : 0;
}
/* localdecomp:end medius_send_city_list */
LINKER_REMNANT("asm/mp_core/remnants", func_0017F568);

/* localdecomp:start medius_send_chat_toggle */
/* medius_send_chat_toggle: Send the chat toggle in request (1/0x96, 0x2C bytes). Save callback
 * and context in slot 50. Return 0 on success, -15 before initialization, -16 offline or -5 on
 * send failure. */
s32 medius_send_chat_toggle(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[50] = callback;
    medius_reply_contexts[50] = context;
    return medius_send_lobby_message(1, 0x96, 0x2C, request) ? -5 : 0;
}
/* localdecomp:end medius_send_chat_toggle */

LINKER_REMNANT("asm/mp_core/remnants", func_0017F610);
/* localdecomp:start medius_init_connect_config */
typedef struct {
    u8 head[0xCC];
    u8 voice[0x54];
    u8 tail[0x10];
} DmeDefaultConnectInfo;

typedef struct {
    s32 connectionType;
    s32 addressType;
    char address[0x10];
    s32 port;
    s32 alternateType;
    u8 alternateAddress;
    u8 pad21[0xF];
    s32 alternatePort;
    s32 slotId;
    u8 sessionKey[0x40];
    char sessionText[0x11];
    u8 sessionTerminator;
    u8 pad8A[0x12];
    u8 voice[0x54];
    s32 capacity;
    s32 onEvent;
    s32 onConnect;
    s32 onDisconnect;
} MediusConnectSettings;

extern void *func_0011D534(void *, s32, u32);
extern void *func_0011D380(void *, const void *, u32);
extern void dme_default_connect_info(DmeDefaultConnectInfo *);
extern s32 func_00120884();
extern char *func_00120D28(char *, const char *, u32);

/* medius_init_connect_config: Initialize entry with the server address, port and slotId, optional
 * session text and default voice settings. Allow 256 clients. */
void medius_init_connect_config(MediusConnectSettings *entry, const char *sessionText, const char *address, s32 port, s32 slotId) {
    DmeDefaultConnectInfo info; /* filled by func_0014DD58; only its voice settings are kept */

    func_0011D534(entry, 0, sizeof(*entry));
    dme_default_connect_info(&info);
    func_0011D380(entry->voice, info.voice, sizeof(entry->voice));
    entry->connectionType = 1;
    entry->slotId = slotId;
    if (sessionText != 0) {
        func_00120D28(entry->sessionText, sessionText, func_00120884(sessionText) + 1);
    } else {
        entry->sessionText[0] = 0;
    }
    entry->capacity = 0x100;
    func_0011D534(entry->sessionKey, 0, sizeof(entry->sessionKey));
    entry->sessionTerminator = 0;
    entry->addressType = 1;
    func_00120D28(entry->address, address, func_00120884(address) + 1);
    entry->port = port;
    entry->alternateType = 0;
    entry->alternateAddress = 0;
    entry->alternatePort = 0;
    entry->onEvent = 0;
    entry->onConnect = 0;
    entry->onDisconnect = 0;
}
/* localdecomp:end medius_init_connect_config */
LINKER_REMNANT("asm/mp_core/remnants", func_0017F728);

/* localdecomp:start medius_send_locale_set */
/* medius_send_locale_set: Send the locale set in request (1/0xA3, 0x30 bytes). Save callback and
 * context in slot 57. Return 0 on success, -15 before initialization, -16 offline or -5 on send
 * failure. */
s32 medius_send_locale_set(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[57] = callback;
    medius_reply_contexts[57] = context;
    return medius_send_lobby_message(1, 0xA3, 0x30, request) ? -5 : 0;
}
/* localdecomp:end medius_send_locale_set */

LINKER_REMNANT("asm/mp_core/remnants", func_0017F7C8);

/* localdecomp:start medius_send_buddy_list */
/* medius_send_buddy_list: Send the buddy list in request (1/0xD6, 0x15 bytes). Save callback and
 * context in slot 61. Return 0 on success, -15 before initialization, -16 offline or -5 on send
 * failure. */
s32 medius_send_buddy_list(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[61] = callback;
    medius_reply_contexts[61] = context;
    return medius_send_lobby_message(1, 0xD6, 0x15, request) ? -5 : 0;
}
/* localdecomp:end medius_send_buddy_list */

LINKER_REMNANT("asm/mp_core/remnants", func_0017F850);

/* localdecomp:start medius_send_channel_player_list */
/* medius_send_channel_player_list: Send the channel player list in request (1/0xDC, 0x1C bytes).
 * Save callback and context in slot 63. Return 0 on success, -15 before initialization, -16
 * offline or -5 on send failure. */
s32 medius_send_channel_player_list(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[63] = callback;
    medius_reply_contexts[63] = context;
    return medius_send_lobby_message(1, 0xDC, 0x1C, request) ? -5 : 0;
}
/* localdecomp:end medius_send_channel_player_list */

/* localdecomp:start medius_send_game_list */
/* medius_send_game_list: Send the game list in request (1/0xEA, 0x1A bytes). Save callback and
 * context in slot 64. Return 0 on success, -15 before initialization, -16 offline or -5 on send
 * failure. */
s32 medius_send_game_list(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[64] = callback;
    medius_reply_contexts[64] = context;
    return medius_send_lobby_message(1, 0xEA, 0x1A, request) ? -5 : 0;
}
/* localdecomp:end medius_send_game_list */

/* localdecomp:start medius_send_channel_list */
/* medius_send_channel_list: Send the channel list in request (4/0x15, 0x1A bytes). Save callback
 * and context in slot 65. Return 0 on success, -15 before initialization, -16 offline or -5 on
 * send failure. */
s32 medius_send_channel_list(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[65] = callback;
    medius_reply_contexts[65] = context;
    return medius_send_lobby_message(4, 0x15, 0x1A, request) ? -5 : 0;
}
/* localdecomp:end medius_send_channel_list */

/* localdecomp:start medius_send_ladder_page */
/* medius_send_ladder_page: Send the ladder page in request (4/0x0F, 0x28 bytes). Save callback
 * and context in slot 66. Return 0 on success, -15 before initialization, -16 offline or -5 on
 * send failure. */
s32 medius_send_ladder_page(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[66] = callback;
    medius_reply_contexts[66] = context;
    /* Reset an out-of-range selector to zero. */
    if (*(u32 *)(request + 0x18) >= 100) {
        *(u32 *)(request + 0x18) = 0;
    }
    return medius_send_lobby_message(4, 0xF, 0x28, request) ? -5 : 0;
}
/* localdecomp:end medius_send_ladder_page */

/* Terminate each request field before dispatch. The library checks
 * the lobby state and connection before recording the reply callback. */
extern s16 medius_initialized_0017E480;
extern void *medius_connection;
extern s32 medius_send_lobby_message(s32, s32, s32, void *);
extern void *medius_reply_contexts[124];
extern LobbyCallback medius_reply_callbacks[124];

/* localdecomp:start medius_send_ladder_position */
/* medius_send_ladder_position: Send the ladder position in request (1/0xF1, 0x24 bytes). Save
 * callback and context in slot 67. Return 0 on success, -15 before initialization, -16 offline or
 * -5 on send failure. */
s32 medius_send_ladder_position(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[67] = callback;
    medius_reply_contexts[67] = context;
    /* Reset an out-of-range selector to zero. */
    if (*(u32 *)(request + 0x1C) >= 100) {
        *(u32 *)(request + 0x1C) = 0;
    }
    return medius_send_lobby_message(1, 0xF1, 0x24, request) ? -5 : 0;
}
/* localdecomp:end medius_send_ladder_position */

LINKER_REMNANT("asm/mp_core/remnants", func_0017FAC0);

/* localdecomp:start medius_send_ladder_stats_write */
/* medius_send_ladder_stats_write: Send the ladder stats write in request (4/0x0B, 0x1AC bytes).
 * Save callback and context in slot 68. Return 0 on success, -15 before initialization, -16
 * offline or -5 on send failure. */
s32 medius_send_ladder_stats_write(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[68] = callback;
    medius_reply_contexts[68] = context;
    return medius_send_lobby_message(4, 0xB, 0x1AC, request) ? -5 : 0;
}
/* localdecomp:end medius_send_ladder_stats_write */
LINKER_REMNANT("asm/mp_core/remnants", func_0017FB40);

/* localdecomp:start medius_send_ladder_stats_read */
/* medius_send_ladder_stats_read: Send the ladder stats read in request (4/0x0D, 0x20 bytes). Save
 * callback and context in slot 70. Return 0 on success, -15 before initialization, -16 offline or
 * -5 on send failure. */
s32 medius_send_ladder_stats_read(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[70] = callback;
    medius_reply_contexts[70] = context;
    return medius_send_lobby_message(4, 0xD, 0x20, request) ? -5 : 0;
}
/* localdecomp:end medius_send_ladder_stats_read */
LINKER_REMNANT("asm/mp_core/remnants", func_0017FBC0);
/* localdecomp:start medius_send_channel_filter */
/* The four values 0017FCB0 sends back, copied as one block. */
typedef struct {
    s32 filterWord0;
    s32 filterWord1;
    s32 filterWord2;
    s32 filterWord3;
} MediusChannelFilterWords;

/* The lobby update 0017FCB0 builds: the request header, terminated at 0x14,
 * then the values kept in D_00240000. */
typedef struct {
    u8 header[0x14];
    u8 messageIdEnd;
    u8 pad15[3];
    MediusChannelFilterWords values;
    void *filterOptions; /* a pointer here: its load need not wait for the s32 stores */
    s32 active;
} MediusChannelFilterRequest;

typedef struct {
    MediusChannelFilterWords values;
    s32 active;
    s32 filterOptions;
    s32 pending;
} MediusChannelFilterState;

extern MediusChannelFilterState medius_channel_filter;
extern s16 medius_restore_channel_filter;
extern void *func_0011D534(void *, s32, u32);

/* medius_send_channel_filter: Cache the filter in request, save callback and context at slot 72
 * and send 4/0x12. Return 0 or a negative initialization, connection or send error. */
s32 medius_send_channel_filter(void *request, s32 callback, s32 context) {
    MediusChannelFilterRequest *update = request;

    update->messageIdEnd = 0;
    if (medius_initialized_0017E480 != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[72] = (LobbyCallback)callback;
    medius_reply_contexts[72] = (void *)context;
    medius_restore_channel_filter = 0;
    func_0011D534(&medius_channel_filter, 0, sizeof(medius_channel_filter));
    medius_channel_filter.active = update->active;
    medius_channel_filter.filterOptions = (s32)update->filterOptions;
    medius_channel_filter.values.filterWord0 = update->values.filterWord0;
    medius_channel_filter.values.filterWord1 = update->values.filterWord1;
    medius_channel_filter.values.filterWord2 = update->values.filterWord2;
    medius_channel_filter.values.filterWord3 = update->values.filterWord3;
    medius_channel_filter.pending = 0;
    return medius_send_lobby_message(4, 0x12, 0x30, update) ? -5 : 0;
}
/* localdecomp:end medius_send_channel_filter */
LINKER_REMNANT("asm/mp_core/remnants", func_0017FCA8);

typedef struct {
    s32 filterWord0;
    s32 filterWord1;
    s32 filterWord2;
    s32 filterWord3;
    s32 active;
    s32 filterOptions;
    s32 pending;
} LobbyUpdateState;
typedef struct {
    u8 header[0x18];
    s32 filterWord0;
    s32 filterWord1;
    s32 filterWord2;
    s32 filterWord3;
    s32 filterOptions;
    s32 active;
} LobbyUpdate;
extern LobbyUpdateState medius_channel_filter_0017FCB0;
extern char medius_session_key[17];
extern s32 medius_filter_callback;
extern s32 medius_filter_context;
extern void *func_0011D534(void *, s32, u32);
extern s32 medius_make_message_id(char *, s32, char *);
extern s32 medius_send_channel_filter(void *, s32, s32);

/* localdecomp:start medius_restore_filter */
/* medius_restore_filter: Rebuild the saved channel filter after reconnecting. Reuse the callback
 * and context for slot 72. connection is unused. */
void medius_restore_filter(void *connection) {
    LobbyUpdate message;
    LobbyUpdateState *state = &medius_channel_filter_0017FCB0;

    if (!state->active) {
        return;
    }

    func_0011D534(&message, 0, sizeof(message));
    medius_make_message_id(medius_session_key, 0x8D, (char *)&message);
    message.active = state->active;
    message.filterWord0 = state->filterWord0;
    message.filterWord1 = state->filterWord1;
    message.filterWord2 = state->filterWord2;
    message.filterWord3 = state->filterWord3;
    message.filterOptions = state->filterOptions;
    state->pending = 1;
    medius_send_channel_filter(&message, medius_filter_callback, medius_filter_context);
}
/* localdecomp:end medius_restore_filter */

/* Terminate each request field before dispatch. The library checks
 * the lobby state and connection before recording the reply callback. */
extern s32 medius_initialized;
extern void *medius_connection;
extern s32 medius_send_lobby_message(s32, s32, s32, void *);
extern void *medius_reply_contexts[124];
extern LobbyCallback medius_reply_callbacks[124];
extern s32 medius_upload_buffer;
extern s32 medius_upload_size;

/* localdecomp:start medius_send_file_create */
/* medius_send_file_create: Send the file create in request (1/0xA5, 0x1D8 bytes). Save callback
 * and context in slot 103. Return 0 on success, -15 before initialization, -16 offline or -5 on
 * send failure. */
s32 medius_send_file_create(u8 *request, LobbyCallback callback, void *context) {
    request[0x1D4] = 0;
    if (medius_initialized != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[103] = callback;
    medius_reply_contexts[103] = context;
    return medius_send_lobby_message(1, 0xA5, 0x1D8, request) ? -5 : 0;
}
/* localdecomp:end medius_send_file_create */
/* localdecomp:start medius_send_file_upload */
/* medius_send_file_upload: Send the file upload in request (1/0xA7, 0xCC bytes). Save callback
 * and context in slot 104. Return 0 on success, -15 before initialization, -16 offline or -5 on
 * send failure. */
s32 medius_send_file_upload(u8 *request, LobbyCallback callback, void *context) {
    request[0xC8] = 0;
    if (medius_initialized != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    /* Retain the buffer address and length for later chunk requests. */
    medius_upload_buffer = *(s32 *)(request + 0xAC);
    medius_reply_callbacks[104] = callback;
    medius_reply_contexts[104] = context;
    medius_upload_size = *(s32 *)(request + 0xB0);
    return medius_send_lobby_message(1, 0xA7, 0xCC, request) ? -5 : 0;
}
/* localdecomp:end medius_send_file_upload */

/* localdecomp:start medius_send_file_close */
/* medius_send_file_close: Send the file close in request (1/0xAA, 0xC4 bytes). Save callback and
 * context in slot 105. Return 0 on success, -15 before initialization, -16 offline or -5 on send
 * failure. */
s32 medius_send_file_close(u8 *request, LobbyCallback callback, void *context) {
    request[0xC0] = 0;
    if (medius_initialized != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[105] = callback;
    medius_reply_contexts[105] = context;
    return medius_send_lobby_message(1, 0xAA, 0xC4, request) ? -5 : 0;
}
/* localdecomp:end medius_send_file_close */

/* localdecomp:start medius_send_file_download */
/* medius_send_file_download: Send the file download in request (1/0xAC, 0xC4 bytes). Save
 * callback and context in slot 106. Return 0 on success, -15 before initialization, -16 offline
 * or -5 on send failure. */
s32 medius_send_file_download(u8 *request, LobbyCallback callback, void *context) {
    request[0xC0] = 0;
    if (medius_initialized != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[106] = callback;
    medius_reply_contexts[106] = context;
    return medius_send_lobby_message(1, 0xAC, 0xC4, request) ? -5 : 0;
}
/* localdecomp:end medius_send_file_download */
LINKER_REMNANT("asm/mp_core/remnants", func_0017FF48);

extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start medius_clear_record */
/* medius_clear_record: Zero the 276-byte record at data and return 0. */
s32 medius_clear_record(void *data) {
    func_0011D534(data, 0, 0x114);
    return 0;
}
/* localdecomp:end medius_clear_record */

LINKER_REMNANT("asm/mp_core/remnants", func_0017FF90);
