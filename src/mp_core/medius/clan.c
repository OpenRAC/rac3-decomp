#include "common.h"
#include "structs/mp_medius.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* Terminate each request field before dispatch. The library checks
 * the lobby state and connection before recording the reply callback. */
extern s32 medius_initialized;
extern void *medius_connection;
extern s32 medius_send_lobby_message(s32, s32, s32, void *);
extern void *medius_reply_contexts[124];
extern LobbyCallback medius_reply_callbacks[124];

/* localdecomp:start medius_send_clan_create */
/* medius_send_clan_create: Send the clan create in request (1/0x54, 0x4C bytes). Save callback
 * and context in slot 74. Return 0 on success, -15 before initialization, -16 offline or -5 on
 * send failure. */
s32 medius_send_clan_create(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    request[0x4B] = 0;
    if (medius_initialized != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[74] = callback;
    medius_reply_contexts[74] = context;
    return medius_send_lobby_message(1, 0x54, 0x4C, request) ? -5 : 0;
}
/* localdecomp:end medius_send_clan_create */

/* localdecomp:start medius_send_clan_disband */
/* medius_send_clan_disband: Send the clan disband in request (1/0x56, 0x2C bytes). Save callback
 * and context in slot 75. Return 0 on success, -15 before initialization, -16 offline or -5 on
 * send failure. */
s32 medius_send_clan_disband(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    if (medius_initialized != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[75] = callback;
    medius_reply_contexts[75] = context;
    return medius_send_lobby_message(1, 0x56, 0x2C, request) ? -5 : 0;
}
/* localdecomp:end medius_send_clan_disband */

/* localdecomp:start medius_send_clan_by_name */
/* medius_send_clan_by_name: Send the clan by name in request (1/0x5A, 0x4C bytes). Save callback
 * and context in slot 77. Return 0 on success, -15 before initialization, -16 offline or -5 on
 * send failure. */
s32 medius_send_clan_by_name(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    request[0x4B] = 0;
    if (medius_initialized != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[77] = callback;
    medius_reply_contexts[77] = context;
    return medius_send_lobby_message(1, 0x5A, 0x4C, request) ? -5 : 0;
}
/* localdecomp:end medius_send_clan_by_name */

/* localdecomp:start medius_send_clan_by_id */
/* medius_send_clan_by_id: Send the clan by ID in request (1/0x58, 0x30 bytes). Save callback and
 * context in slot 76. Return 0 on success, -15 before initialization, -16 offline or -5 on send
 * failure. */
s32 medius_send_clan_by_id(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    if (medius_initialized != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[76] = callback;
    medius_reply_contexts[76] = context;
    return medius_send_lobby_message(1, 0x58, 0x30, request) ? -5 : 0;
}
/* localdecomp:end medius_send_clan_by_id */

/* localdecomp:start medius_send_clan_leader_transfer */
/* medius_send_clan_leader_transfer: Send the clan leader transfer in request (1/0x5C, 0x4C
 * bytes). Save callback and context in slot 78. Return 0 on success, -15 before initialization,
 * -16 offline or -5 on send failure. */
s32 medius_send_clan_leader_transfer(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    request[0x4B] = 0;
    if (medius_initialized != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[78] = callback;
    medius_reply_contexts[78] = context;
    return medius_send_lobby_message(1, 0x5C, 0x4C, request) ? -5 : 0;
}
/* localdecomp:end medius_send_clan_leader_transfer */

/* localdecomp:start medius_send_clan_member_remove */
/* medius_send_clan_member_remove: Send the clan member remove in request (1/0x60, 0x30 bytes).
 * Save callback and context in slot 80. Return 0 on success, -15 before initialization, -16
 * offline or -5 on send failure. */
s32 medius_send_clan_member_remove(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    if (medius_initialized != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[80] = callback;
    medius_reply_contexts[80] = context;
    return medius_send_lobby_message(1, 0x60, 0x30, request) ? -5 : 0;
}
/* localdecomp:end medius_send_clan_member_remove */

/* localdecomp:start medius_send_clan_invite */
/* medius_send_clan_invite: Send the clan invite in request (1/0x62, 0xF4 bytes). Save callback
 * and context in slot 81. Return 0 on success, -15 before initialization, -16 offline or -5 on
 * send failure. */
s32 medius_send_clan_invite(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    request[0xF3] = 0;
    if (medius_initialized != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[81] = callback;
    medius_reply_contexts[81] = context;
    return medius_send_lobby_message(1, 0x62, 0xF4, request) ? -5 : 0;
}
/* localdecomp:end medius_send_clan_invite */

/* localdecomp:start medius_send_clan_invitation_list */
/* medius_send_clan_invitation_list: Send the clan invitation list in request (1/0x64, 0x30
 * bytes). Save callback and context in slot 82. Return 0 on success, -15 before initialization,
 * -16 offline or -5 on send failure. */
s32 medius_send_clan_invitation_list(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    if (medius_initialized != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[82] = callback;
    medius_reply_contexts[82] = context;
    return medius_send_lobby_message(1, 0x64, 0x30, request) ? -5 : 0;
}
/* localdecomp:end medius_send_clan_invitation_list */

/* localdecomp:start medius_send_clan_invitations_sent */
/* medius_send_clan_invitations_sent: Send the clan invitations sent in request (1/0x7A, 0x30
 * bytes). Save callback and context in slot 83. Return 0 on success, -15 before initialization,
 * -16 offline or -5 on send failure. */
s32 medius_send_clan_invitations_sent(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    if (medius_initialized != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[83] = callback;
    medius_reply_contexts[83] = context;
    return medius_send_lobby_message(1, 0x7A, 0x30, request) ? -5 : 0;
}
/* localdecomp:end medius_send_clan_invitations_sent */

/* Terminate each request field before dispatch. The library checks
 * the lobby state and connection before recording the reply callback. */
extern s32 medius_initialized;
extern s16 medius_initialized_0017E480;
extern void *medius_connection;
extern s32 medius_send_lobby_message(s32, s32, s32, void *);
extern void *medius_reply_contexts[124];
extern LobbyCallback medius_reply_callbacks[124];

/* localdecomp:start medius_send_clan_invitation_reply */
/* medius_send_clan_invitation_reply: Send the clan invitation reply in request (1/0x66, 0xF8
 * bytes). Save callback and context in slot 84. Return 0 on success, -15 before initialization,
 * -16 offline or -5 on send failure. */
s32 medius_send_clan_invitation_reply(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    request[0xF7] = 0;
    if (medius_initialized != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[84] = callback;
    medius_reply_contexts[84] = context;
    return medius_send_lobby_message(1, 0x66, 0xF8, request) ? -5 : 0;
}
/* localdecomp:end medius_send_clan_invitation_reply */

/* localdecomp:start medius_send_clan_invitation_revoke */
/* medius_send_clan_invitation_revoke: Send the clan invitation revoke in request (1/0x68, 0x2C
 * bytes). Save callback and context in slot 85. Return 0 on success, -15 before initialization,
 * -16 offline or -5 on send failure. */
s32 medius_send_clan_invitation_revoke(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    if (medius_initialized != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[85] = callback;
    medius_reply_contexts[85] = context;
    return medius_send_lobby_message(1, 0x68, 0x2C, request) ? -5 : 0;
}
/* localdecomp:end medius_send_clan_invitation_revoke */

/* localdecomp:start medius_send_clan_message_list */
/* medius_send_clan_message_list: Send the clan message list in request (1/0x6C, 0x34 bytes). Save
 * callback and context in slot 87. Return 0 on success, -15 before initialization, -16 offline or
 * -5 on send failure. */
s32 medius_send_clan_message_list(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    if (medius_initialized != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[87] = callback;
    medius_reply_contexts[87] = context;
    return medius_send_lobby_message(1, 0x6C, 0x34, request) ? -5 : 0;
}
/* localdecomp:end medius_send_clan_message_list */

/* localdecomp:start medius_send_clan_message_post */
/* medius_send_clan_message_post: Send the clan message post in request (1/0x6E, 0xEE bytes). Save
 * callback and context in slot 88. Return 0 on success, -15 before initialization, -16 offline or
 * -5 on send failure. */
s32 medius_send_clan_message_post(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    request[0xED] = 0;
    if (medius_initialized != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[88] = callback;
    medius_reply_contexts[88] = context;
    return medius_send_lobby_message(1, 0x6E, 0xEE, request) ? -5 : 0;
}
/* localdecomp:end medius_send_clan_message_post */

/* localdecomp:start medius_send_clan_message_edit */
/* medius_send_clan_message_edit: Send the clan message edit in request (1/0x70, 0xF4 bytes). Save
 * callback and context in slot 89. Return 0 on success, -15 before initialization, -16 offline or
 * -5 on send failure. */
s32 medius_send_clan_message_edit(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    request[0xF3] = 0;
    if (medius_initialized != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[89] = callback;
    medius_reply_contexts[89] = context;
    return medius_send_lobby_message(1, 0x70, 0xF4, request) ? -5 : 0;
}
/* localdecomp:end medius_send_clan_message_edit */

/* localdecomp:start medius_send_clan_message_delete */
/* medius_send_clan_message_delete: Send the clan message delete in request (1/0x72, 0x2C bytes).
 * Save callback and context in slot 90. Return 0 on success, -15 before initialization, -16
 * offline or -5 on send failure. */
s32 medius_send_clan_message_delete(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    if (medius_initialized != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[90] = callback;
    medius_reply_contexts[90] = context;
    return medius_send_lobby_message(1, 0x72, 0x2C, request) ? -5 : 0;
}
/* localdecomp:end medius_send_clan_message_delete */

/* localdecomp:start medius_send_clan_challenge */
/* medius_send_clan_challenge: Send the clan challenge in request (1/0x6A, 0xF4 bytes). Save
 * callback and context in slot 86. Return 0 on success, -15 before initialization, -16 offline or
 * -5 on send failure. */
s32 medius_send_clan_challenge(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    request[0xF3] = 0;
    if (medius_initialized != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[86] = callback;
    medius_reply_contexts[86] = context;
    return medius_send_lobby_message(1, 0x6A, 0xF4, request) ? -5 : 0;
}
/* localdecomp:end medius_send_clan_challenge */

/* localdecomp:start medius_send_clan_challenge_reply */
/* medius_send_clan_challenge_reply: Send the clan challenge reply in request (1/0x74, 0xF8
 * bytes). Save callback and context in slot 91. Return 0 on success, -15 before initialization,
 * -16 offline or -5 on send failure. */
s32 medius_send_clan_challenge_reply(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    request[0xF7] = 0;
    if (medius_initialized != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[91] = callback;
    medius_reply_contexts[91] = context;
    return medius_send_lobby_message(1, 0x74, 0xF8, request) ? -5 : 0;
}
/* localdecomp:end medius_send_clan_challenge_reply */

/* localdecomp:start medius_send_clan_challenge_revoke */
/* medius_send_clan_challenge_revoke: Send the clan challenge revoke in request (1/0x76, 0x2C
 * bytes). Save callback and context in slot 92. Return 0 on success, -15 before initialization,
 * -16 offline or -5 on send failure. */
s32 medius_send_clan_challenge_revoke(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    if (medius_initialized != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[92] = callback;
    medius_reply_contexts[92] = context;
    return medius_send_lobby_message(1, 0x76, 0x2C, request) ? -5 : 0;
}
/* localdecomp:end medius_send_clan_challenge_revoke */

/* localdecomp:start medius_send_clan_challenge_list */
/* medius_send_clan_challenge_list: Send the clan challenge list in request (1/0x82, 0x3C bytes).
 * Save callback and context in slot 97. Return 0 on success, -15 before initialization, -16
 * offline or -5 on send failure. */
s32 medius_send_clan_challenge_list(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    if (medius_initialized != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[97] = callback;
    medius_reply_contexts[97] = context;
    return medius_send_lobby_message(1, 0x82, 0x3C, request) ? -5 : 0;
}
/* localdecomp:end medius_send_clan_challenge_list */

/* localdecomp:start medius_send_my_clan */
/* medius_send_my_clan: Send the my clan in request (1/0x7C, 0x30 bytes). Save callback and
 * context in slot 96. Return 0 on success, -15 before initialization, -16 offline or -5 on send
 * failure. */
s32 medius_send_my_clan(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    if (medius_initialized != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[96] = callback;
    medius_reply_contexts[96] = context;
    return medius_send_lobby_message(1, 0x7C, 0x30, request) ? -5 : 0;
}
/* localdecomp:end medius_send_my_clan */
LINKER_REMNANT("asm/mp_core/remnants", func_0017D778);

/* localdecomp:start medius_send_clan_all_messages */
/* medius_send_clan_all_messages: Send the clan all messages in request (1/0x7E, 0x30 bytes). Save
 * callback and context in slot 94. Return 0 on success, -15 before initialization, -16 offline or
 * -5 on send failure. */
s32 medius_send_clan_all_messages(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    if (medius_initialized != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[94] = callback;
    medius_reply_contexts[94] = context;
    return medius_send_lobby_message(1, 0x7E, 0x30, request) ? -5 : 0;
}
/* localdecomp:end medius_send_clan_all_messages */

/* localdecomp:start medius_send_clan_challenge_history */
/* medius_send_clan_challenge_history: Send the clan challenge history in request (1/0x78, 0x38
 * bytes). Save callback and context in slot 95. Return 0 on success, -15 before initialization,
 * -16 offline or -5 on send failure. */
s32 medius_send_clan_challenge_history(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    if (medius_initialized != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[95] = callback;
    medius_reply_contexts[95] = context;
    return medius_send_lobby_message(1, 0x78, 0x38, request) ? -5 : 0;
}
/* localdecomp:end medius_send_clan_challenge_history */

/* localdecomp:start medius_send_clan_stats_upload */
/* medius_send_clan_stats_upload: Send the clan stats upload in request (1/0x84, 0x12C bytes).
 * Save callback and context in slot 98. Return 0 on success, -15 before initialization, -16
 * offline or -5 on send failure. */
s32 medius_send_clan_stats_upload(u8 *request, LobbyCallback callback, void *context) {
    /* Terminate the 21-byte message ID and 17-byte session key. */
    request[0x14] = 0;
    request[0x25] = 0;
    request[0x12B] = 0;
    if (medius_initialized != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[98] = callback;
    medius_reply_contexts[98] = context;
    return medius_send_lobby_message(1, 0x84, 0x12C, request) ? -5 : 0;
}
/* localdecomp:end medius_send_clan_stats_upload */
LINKER_REMNANT("asm/mp_core/remnants", func_0017D900);

/* localdecomp:start medius_send_clan_ladder */
/* medius_send_clan_ladder: Send the clan ladder in request (1/0xD2, 0x28 bytes). Save callback
 * and context in slot 100. Return 0 on success, -15 before initialization, -16 offline or -5 on
 * send failure. */
s32 medius_send_clan_ladder(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    if (medius_initialized != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[100] = callback;
    medius_reply_contexts[100] = context;
    /* Reset an out-of-range selector to zero. */
    if (*(u32 *)(request + 0x18) >= 100) {
        *(u32 *)(request + 0x18) = 0;
    }
    return medius_send_lobby_message(1, 0xD2, 0x28, request) ? -5 : 0;
}
/* localdecomp:end medius_send_clan_ladder */

LINKER_REMNANT("asm/mp_core/remnants", func_0017D988);

/* localdecomp:start medius_send_clan_member_list */
/* medius_send_clan_member_list: Send the clan member list in request (1/0xDA, 0x24 bytes). Save
 * callback and context in slot 102. Return 0 on success, -15 before initialization, -16 offline
 * or -5 on send failure. */
s32 medius_send_clan_member_list(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    if (medius_initialized != 1) {
        return -15;
    }
    if (!medius_connection) {
        return -16;
    }
    medius_reply_callbacks[102] = callback;
    medius_reply_contexts[102] = context;
    /* Reset an out-of-range selector to zero. */
    if (*(u32 *)(request + 0x1C) >= 100) {
        *(u32 *)(request + 0x1C) = 0;
    }
    return medius_send_lobby_message(1, 0xDA, 0x24, request) ? -5 : 0;
}
/* localdecomp:end medius_send_clan_member_list */

LINKER_REMNANT("asm/mp_core/remnants", func_0017DA10);
