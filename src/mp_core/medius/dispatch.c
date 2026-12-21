#include "common.h"
#include "structs/mp_medius.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* The lobby dispatcher gives each reply to the registered callback
 * with its context. The return value advances to the next record. */
extern LobbyCallback medius_reply_callbacks[124];
extern void *medius_reply_contexts[124];

/* localdecomp:start medius_dispatch_server_error_notice */
/* medius_dispatch_server_error_notice: Pass reply for the server error notice (1/0x4A) to
 * callback 0 with its saved context. Return 0x104 bytes consumed. connection, index and client
 * are unused. */
s32 medius_dispatch_server_error_notice(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[0]) {
        medius_reply_callbacks[0](reply, medius_reply_contexts[0]);
    }
    return 0x104;
}
/* localdecomp:end medius_dispatch_server_error_notice */

/* localdecomp:start medius_skip_game_report */
/* medius_skip_game_report: Return 0x180 bytes to advance past the game report (1/0x00). This
 * handler ignores all arguments. */
s32 medius_skip_game_report(void *connection, s32 index, s32 client, void *reply) {
    return 0x180;
}
/* localdecomp:end medius_skip_game_report */

/* localdecomp:start medius_skip_player_stats_report */
/* medius_skip_player_stats_report: Return 0x118 bytes to advance past the player stats report
 * (1/0x01). This handler ignores all arguments. */
s32 medius_skip_player_stats_report(void *connection, s32 index, s32 client, void *reply) {
    return 0x118;
}
/* localdecomp:end medius_skip_player_stats_report */

/* localdecomp:start medius_skip_game_leave_report */
/* medius_skip_game_leave_report: Return 0x7C bytes to advance past the game leave report
 * (1/0x02). This handler ignores all arguments. */
s32 medius_skip_game_leave_report(void *connection, s32 index, s32 client, void *reply) {
    return 0x7C;
}
/* localdecomp:end medius_skip_game_leave_report */

/* localdecomp:start medius_skip_session_open_request */
/* medius_skip_session_open_request: Return 0x1C bytes to advance past the session open request
 * (1/0x03). This handler ignores all arguments. */
s32 medius_skip_session_open_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x1C;
}
/* localdecomp:end medius_skip_session_open_request */

/* localdecomp:start medius_dispatch_session_open_answer */
extern char medius_session_key[17];
extern char *func_00120D28(char *, const char *, u32);

/* medius_dispatch_session_open_answer: Copy the session key on success. Pass data for the session
 * open answer (1/0x04) to callback 1 with its saved context. Return 0x30 bytes consumed.
 * connection, index and client are unused. */
s32 medius_dispatch_session_open_answer(void *connection, s32 index, s32 client, void *data) {
    u8 *reply = data;
    if (*(s32 *)(reply + 0x18) == 0) {
        func_00120D28(medius_session_key, (char *)reply + 0x1C, 17);
    }
    if (medius_reply_callbacks[1]) {
        medius_reply_callbacks[1](reply, medius_reply_contexts[1]);
    }
    return 0x30;
}
/* localdecomp:end medius_dispatch_session_open_answer */

/* localdecomp:start medius_skip_session_close_request */
/* medius_skip_session_close_request: Return 0x26 bytes to advance past the session close request
 * (1/0x05). This handler ignores all arguments. */
s32 medius_skip_session_close_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x26;
}
/* localdecomp:end medius_skip_session_close_request */

/* localdecomp:start medius_dispatch_session_close_answer */

/* medius_dispatch_session_close_answer: Clear the session key on success. Pass data for the
 * session close answer (1/0x06) to callback 2 with its saved context. Return 0x1C bytes consumed.
 * connection, index and client are unused. */
s32 medius_dispatch_session_close_answer(void *connection, s32 index, s32 client, void *data) {
    u8 *reply = data;
    if (*(s32 *)(reply + 0x18) == 0) {
        medius_session_key[0] = 0;
    }
    if (medius_reply_callbacks[2]) {
        medius_reply_callbacks[2](reply, medius_reply_contexts[2]);
    }
    return 0x1C;
}
/* localdecomp:end medius_dispatch_session_close_answer */

/* localdecomp:start medius_skip_record_1_0xcb */
/* medius_skip_record_1_0xcb: Return 0xA6 bytes to advance past message 1/0xCB. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0xcb(void *connection, s32 index, s32 client, void *reply) {
    return 0xA6;
}
/* localdecomp:end medius_skip_record_1_0xcb */

/* localdecomp:start medius_skip_dnas_signature_report */
/* medius_skip_dnas_signature_report: Return 0x50 bytes to advance past the dnas signature report
 * (4/0x0A). This handler ignores all arguments. */
s32 medius_skip_dnas_signature_report(void *connection, s32 index, s32 client, void *reply) {
    return 0x50;
}
/* localdecomp:end medius_skip_dnas_signature_report */

/* localdecomp:start medius_skip_login_request */
/* medius_skip_login_request: Return 0x66 bytes to advance past the login request (1/0x07). This
 * handler ignores all arguments. */
s32 medius_skip_login_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x66;
}
/* localdecomp:end medius_skip_login_request */

/* localdecomp:start medius_dispatch_login_answer */
extern void medius_store_login_endpoint(void *);

/* medius_dispatch_login_answer: Cache the login endpoint on success. Pass data for the login
 * answer (1/0x08) to callback 4 with its saved context. Return 0xC4 bytes consumed. connection,
 * index and client are unused. */
s32 medius_dispatch_login_answer(void *connection, s32 index, s32 client, void *data) {
    u8 *reply = data;
    if (*(s32 *)(reply + 0x18) == 0) {
        medius_store_login_endpoint(reply + 0x44);
    }
    if (medius_reply_callbacks[4]) {
        medius_reply_callbacks[4](reply, medius_reply_contexts[4]);
    }
    return 0xC4;
}
/* localdecomp:end medius_dispatch_login_answer */

/* localdecomp:start medius_skip_logout_request */
/* medius_skip_logout_request: Return 0x26 bytes to advance past the logout request (1/0x15). This
 * handler ignores all arguments. */
s32 medius_skip_logout_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x26;
}
/* localdecomp:end medius_skip_logout_request */

/* localdecomp:start medius_dispatch_logout_answer */
/* medius_dispatch_logout_answer: Pass reply for the logout answer (1/0x16) to callback 5 with its
 * saved context. Return 0x1C bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_logout_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[5]) {
        medius_reply_callbacks[5](reply, medius_reply_contexts[5]);
    }
    return 0x1C;
}
/* localdecomp:end medius_dispatch_logout_answer */

/* localdecomp:start medius_skip_record_1_0x09 */
/* medius_skip_record_1_0x09: Return 0x6C bytes to advance past message 1/0x09. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0x09(void *connection, s32 index, s32 client, void *reply) {
    return 0x6C;
}
/* localdecomp:end medius_skip_record_1_0x09 */

/* localdecomp:start medius_dispatch_slot_6 */
/* medius_dispatch_slot_6: Pass reply for message 1/0x0A to callback 6 with its saved context.
 * Return 0x20 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_6(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[6]) {
        medius_reply_callbacks[6](reply, medius_reply_contexts[6]);
    }
    return 0x20;
}
/* localdecomp:end medius_dispatch_slot_6 */

/* localdecomp:start medius_skip_record_1_0x0b */
/* medius_skip_record_1_0x0b: Return 0x26 bytes to advance past message 1/0x0B. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0x0b(void *connection, s32 index, s32 client, void *reply) {
    return 0x26;
}
/* localdecomp:end medius_skip_record_1_0x0b */

/* localdecomp:start medius_dispatch_slot_10 */
/* medius_dispatch_slot_10: Pass reply for message 1/0x0C to callback 10 with its saved context.
 * Return 0x1CC bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_10(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[10]) {
        medius_reply_callbacks[10](reply, medius_reply_contexts[10]);
    }
    return 0x1CC;
}
/* localdecomp:end medius_dispatch_slot_10 */

/* localdecomp:start medius_skip_record_1_0x0d */
/* medius_skip_record_1_0x0d: Return 0x1B0 bytes to advance past message 1/0x0D. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0x0d(void *connection, s32 index, s32 client, void *reply) {
    return 0x1B0;
}
/* localdecomp:end medius_skip_record_1_0x0d */

/* localdecomp:start medius_dispatch_slot_7 */
/* medius_dispatch_slot_7: Pass reply for message 1/0x0E to callback 7 with its saved context.
 * Return 0x1C bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_7(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[7]) {
        medius_reply_callbacks[7](reply, medius_reply_contexts[7]);
    }
    return 0x1C;
}
/* localdecomp:end medius_dispatch_slot_7 */

/* localdecomp:start medius_skip_record_1_0x0f */
/* medius_skip_record_1_0x0f: Return 0x66 bytes to advance past message 1/0x0F. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0x0f(void *connection, s32 index, s32 client, void *reply) {
    return 0x66;
}
/* localdecomp:end medius_skip_record_1_0x0f */

/* localdecomp:start medius_dispatch_slot_8 */
/* medius_dispatch_slot_8: Pass reply for message 1/0x10 to callback 8 with its saved context.
 * Return 0x1C bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_8(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[8]) {
        medius_reply_callbacks[8](reply, medius_reply_contexts[8]);
    }
    return 0x1C;
}
/* localdecomp:end medius_dispatch_slot_8 */

/* localdecomp:start medius_skip_career_stats_upload_request */
/* medius_skip_career_stats_upload_request: Return 0x126 bytes to advance past the career stats
 * upload request (1/0x11). This handler ignores all arguments. */
s32 medius_skip_career_stats_upload_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x126;
}
/* localdecomp:end medius_skip_career_stats_upload_request */

/* localdecomp:start medius_dispatch_career_stats_upload_answer */
/* medius_dispatch_career_stats_upload_answer: Pass reply for the career stats upload answer
 * (1/0x12) to callback 9 with its saved context. Return 0x1C bytes consumed. connection, index
 * and client are unused. */
s32 medius_dispatch_career_stats_upload_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[9]) {
        medius_reply_callbacks[9](reply, medius_reply_contexts[9]);
    }
    return 0x1C;
}
/* localdecomp:end medius_dispatch_career_stats_upload_answer */

/* localdecomp:start medius_skip_record_1_0x19 */
/* medius_skip_record_1_0x19: Return 0x146 bytes to advance past message 1/0x19. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0x19(void *connection, s32 index, s32 client, void *reply) {
    return 0x146;
}
/* localdecomp:end medius_skip_record_1_0x19 */

/* localdecomp:start medius_dispatch_slot_12 */
/* medius_dispatch_slot_12: Pass reply for message 1/0x1A to callback 12 with its saved context.
 * Return 0xC4 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_12(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[12]) {
        medius_reply_callbacks[12](reply, medius_reply_contexts[12]);
    }
    return 0xC4;
}
/* localdecomp:end medius_dispatch_slot_12 */

/* localdecomp:start medius_skip_record_1_0x1d */
/* medius_skip_record_1_0x1d: Return 0xB0 bytes to advance past message 1/0x1D. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0x1d(void *connection, s32 index, s32 client, void *reply) {
    return 0xB0;
}
/* localdecomp:end medius_skip_record_1_0x1d */

/* localdecomp:start medius_skip_game_create_request */
/* medius_skip_game_create_request: Return 0xD4 bytes to advance past the game create request
 * (1/0xF4). This handler ignores all arguments. */
s32 medius_skip_game_create_request(void *connection, s32 index, s32 client, void *reply) {
    return 0xD4;
}
/* localdecomp:end medius_skip_game_create_request */

/* localdecomp:start medius_dispatch_game_create_answer */
/* medius_dispatch_game_create_answer: Pass reply for the game create answer (1/0x1E) to callback
 * 15 with its saved context. Return 0x20 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_game_create_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[15]) {
        medius_reply_callbacks[15](reply, medius_reply_contexts[15]);
    }
    return 0x20;
}
/* localdecomp:end medius_dispatch_game_create_answer */

/* localdecomp:start medius_skip_self_hosted_game_create_request */
/* medius_skip_self_hosted_game_create_request: Return 0xEC bytes to advance past the self hosted
 * game create request (1/0x1F). This handler ignores all arguments. */
s32 medius_skip_self_hosted_game_create_request(void *connection, s32 index, s32 client, void *reply) {
    return 0xEC;
}
/* localdecomp:end medius_skip_self_hosted_game_create_request */

/* localdecomp:start medius_dispatch_self_hosted_game_create_answer */
/* medius_dispatch_self_hosted_game_create_answer: Pass reply for the self hosted game create
 * answer (1/0x20) to callback 16 with its saved context. Return 0x20 bytes consumed. connection,
 * index and client are unused. */
s32 medius_dispatch_self_hosted_game_create_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[16]) {
        medius_reply_callbacks[16](reply, medius_reply_contexts[16]);
    }
    return 0x20;
}
/* localdecomp:end medius_dispatch_self_hosted_game_create_answer */

/* localdecomp:start medius_skip_record_1_0x21 */
/* medius_skip_record_1_0x21: Return 0x90 bytes to advance past message 1/0x21. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0x21(void *connection, s32 index, s32 client, void *reply) {
    return 0x90;
}
/* localdecomp:end medius_skip_record_1_0x21 */

/* localdecomp:start medius_skip_record_4_0x00 */
/* medius_skip_record_4_0x00: Return 0x94 bytes to advance past message 4/0x00. This handler
 * ignores all arguments. */
s32 medius_skip_record_4_0x00(void *connection, s32 index, s32 client, void *reply) {
    return 0x94;
}
/* localdecomp:end medius_skip_record_4_0x00 */

/* localdecomp:start medius_skip_channel_create_request */
/* medius_skip_channel_create_request: Return 0xA4 bytes to advance past the channel create
 * request (4/0x14). This handler ignores all arguments. */
s32 medius_skip_channel_create_request(void *connection, s32 index, s32 client, void *reply) {
    return 0xA4;
}
/* localdecomp:end medius_skip_channel_create_request */

/* localdecomp:start medius_dispatch_channel_create_answer */
/* medius_dispatch_channel_create_answer: Pass reply for the channel create answer (1/0x22) to
 * callback 17 with its saved context. Return 0x20 bytes consumed. connection, index and client
 * are unused. */
s32 medius_dispatch_channel_create_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[17]) {
        medius_reply_callbacks[17](reply, medius_reply_contexts[17]);
    }
    return 0x20;
}
/* localdecomp:end medius_dispatch_channel_create_answer */

/* localdecomp:start medius_skip_record_1_0x23 */
/* medius_skip_record_1_0x23: Return 0x80 bytes to advance past message 1/0x23. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0x23(void *connection, s32 index, s32 client, void *reply) {
    return 0x80;
}
/* localdecomp:end medius_skip_record_1_0x23 */

/* localdecomp:start medius_skip_game_join_request */
/* medius_skip_game_join_request: Return 0xC4 bytes to advance past the game join request
 * (1/0xF3). This handler ignores all arguments. */
s32 medius_skip_game_join_request(void *connection, s32 index, s32 client, void *reply) {
    return 0xC4;
}
/* localdecomp:end medius_skip_game_join_request */

/* localdecomp:start medius_dispatch_game_join_answer */
/* medius_dispatch_game_join_answer: Pass reply for the game join answer (1/0x24) to callback 18
 * with its saved context. Return 0xBC bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_game_join_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[18]) {
        medius_reply_callbacks[18](reply, medius_reply_contexts[18]);
    }
    return 0xBC;
}
/* localdecomp:end medius_dispatch_game_join_answer */

/* localdecomp:start medius_skip_channel_join_request */
/* medius_skip_channel_join_request: Return 0x4C bytes to advance past the channel join request
 * (1/0x25). This handler ignores all arguments. */
s32 medius_skip_channel_join_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x4C;
}
/* localdecomp:end medius_skip_channel_join_request */

/* localdecomp:start medius_dispatch_channel_join_answer */
/* medius_dispatch_channel_join_answer: Pass reply for the channel join answer (1/0x26) to
 * callback 19 with its saved context. Return 0xB8 bytes consumed. connection, index and client
 * are unused. */
s32 medius_dispatch_channel_join_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[19]) {
        medius_reply_callbacks[19](reply, medius_reply_contexts[19]);
    }
    return 0xB8;
}
/* localdecomp:end medius_dispatch_channel_join_answer */

/* localdecomp:start medius_skip_record_1_0x27 */
/* medius_skip_record_1_0x27: Return 0x26 bytes to advance past message 1/0x27. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0x27(void *connection, s32 index, s32 client, void *reply) {
    return 0x26;
}
/* localdecomp:end medius_skip_record_1_0x27 */

/* localdecomp:start medius_skip_record_1_0x28 */
/* medius_skip_record_1_0x28: Return 0x3C bytes to advance past message 1/0x28. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0x28(void *connection, s32 index, s32 client, void *reply) {
    return 0x3C;
}
/* localdecomp:end medius_skip_record_1_0x28 */

/* localdecomp:start medius_skip_record_1_0x29 */
/* medius_skip_record_1_0x29: Return 0x30 bytes to advance past message 1/0x29. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0x29(void *connection, s32 index, s32 client, void *reply) {
    return 0x30;
}
/* localdecomp:end medius_skip_record_1_0x29 */

/* localdecomp:start medius_dispatch_slot_20 */
/* medius_dispatch_slot_20: Pass reply for message 1/0x2A to callback 20 with its saved context.
 * Return 0x70 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_20(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[20]) {
        medius_reply_callbacks[20](reply, medius_reply_contexts[20]);
    }
    return 0x70;
}
/* localdecomp:end medius_dispatch_slot_20 */

/* localdecomp:start medius_skip_record_1_0x2b */
/* medius_skip_record_1_0x2b: Return 0x2A bytes to advance past message 1/0x2B. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0x2b(void *connection, s32 index, s32 client, void *reply) {
    return 0x2A;
}
/* localdecomp:end medius_skip_record_1_0x2b */

/* localdecomp:start medius_dispatch_slot_21 */
/* medius_dispatch_slot_21: Pass reply for message 1/0x2C to callback 21 with its saved context.
 * Return 0x68 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_21(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[21]) {
        medius_reply_callbacks[21](reply, medius_reply_contexts[21]);
    }
    return 0x68;
}
/* localdecomp:end medius_dispatch_slot_21 */

/* localdecomp:start medius_skip_record_1_0x2d */
/* medius_skip_record_1_0x2d: Return 0x2C bytes to advance past message 1/0x2D. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0x2d(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end medius_skip_record_1_0x2d */

/* localdecomp:start medius_dispatch_slot_13 */
/* medius_dispatch_slot_13: Pass reply for message 1/0x2E to callback 13 with its saved context.
 * Return 0x14C bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_13(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[13]) {
        medius_reply_callbacks[13](reply, medius_reply_contexts[13]);
    }
    return 0x14C;
}
/* localdecomp:end medius_dispatch_slot_13 */

/* localdecomp:start medius_skip_game_player_list_request */
/* medius_skip_game_player_list_request: Return 0x2C bytes to advance past the game player list
 * request (1/0x2F). This handler ignores all arguments. */
s32 medius_skip_game_player_list_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end medius_skip_game_player_list_request */

/* localdecomp:start medius_dispatch_game_player_list_entry */
/* medius_dispatch_game_player_list_entry: Pass reply for the game player list entry (1/0x30) to
 * callback 14 with its saved context. Return 0x148 bytes consumed. connection, index and client
 * are unused. */
s32 medius_dispatch_game_player_list_entry(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[14]) {
        medius_reply_callbacks[14](reply, medius_reply_contexts[14]);
    }
    return 0x148;
}
/* localdecomp:end medius_dispatch_game_player_list_entry */

/* localdecomp:start medius_skip_account_info_request */
/* medius_skip_account_info_request: Return 0x2C bytes to advance past the account info request
 * (1/0x31). This handler ignores all arguments. */
s32 medius_skip_account_info_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end medius_skip_account_info_request */

/* localdecomp:start medius_dispatch_account_info_answer */
/* medius_dispatch_account_info_answer: Pass reply for the account info answer (1/0x32) to
 * callback 22 with its saved context. Return 0x148 bytes consumed. connection, index and client
 * are unused. */
s32 medius_dispatch_account_info_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[22]) {
        medius_reply_callbacks[22](reply, medius_reply_contexts[22]);
    }
    return 0x148;
}
/* localdecomp:end medius_dispatch_account_info_answer */

/* localdecomp:start medius_skip_game_info_request */
/* medius_skip_game_info_request: Return 0x2C bytes to advance past the game info request
 * (1/0x33). This handler ignores all arguments. */
s32 medius_skip_game_info_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end medius_skip_game_info_request */

/* localdecomp:start medius_dispatch_game_info_answer */
/* medius_dispatch_game_info_answer: Pass reply for the game info answer (1/0x34) to callback 23
 * with its saved context. Return 0x18C bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_game_info_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[23]) {
        medius_reply_callbacks[23](reply, medius_reply_contexts[23]);
    }
    return 0x18C;
}
/* localdecomp:end medius_dispatch_game_info_answer */

/* localdecomp:start medius_skip_channel_info_request */
/* medius_skip_channel_info_request: Return 0x2C bytes to advance past the channel info request
 * (1/0x35). This handler ignores all arguments. */
s32 medius_skip_channel_info_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end medius_skip_channel_info_request */

/* localdecomp:start medius_dispatch_channel_info_answer */
/* medius_dispatch_channel_info_answer: Pass reply for the channel info answer (1/0x36) to
 * callback 24 with its saved context. Return 0x64 bytes consumed. connection, index and client
 * are unused. */
s32 medius_dispatch_channel_info_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[24]) {
        medius_reply_callbacks[24](reply, medius_reply_contexts[24]);
    }
    return 0x64;
}
/* localdecomp:end medius_dispatch_channel_info_answer */

/* localdecomp:start medius_skip_record_1_0x37 */
/* medius_skip_record_1_0x37: Return 0x6C bytes to advance past message 1/0x37. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0x37(void *connection, s32 index, s32 client, void *reply) {
    return 0x6C;
}
/* localdecomp:end medius_skip_record_1_0x37 */

/* localdecomp:start medius_dispatch_slot_25 */
/* medius_dispatch_slot_25: Pass reply for message 1/0x38 to callback 25 with its saved context.
 * Return 0x90 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_25(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[25]) {
        medius_reply_callbacks[25](reply, medius_reply_contexts[25]);
    }
    return 0x90;
}
/* localdecomp:end medius_dispatch_slot_25 */

/* localdecomp:start medius_skip_player_find_request */
/* medius_skip_player_find_request: Return 0x50 bytes to advance past the player find request
 * (1/0x39). This handler ignores all arguments. */
s32 medius_skip_player_find_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x50;
}
/* localdecomp:end medius_skip_player_find_request */

/* localdecomp:start medius_dispatch_player_find_answer */
/* medius_dispatch_player_find_answer: Pass reply for the player find answer (1/0x3A) to callback
 * 26 with its saved context. Return 0x70 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_player_find_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[26]) {
        medius_reply_callbacks[26](reply, medius_reply_contexts[26]);
    }
    return 0x70;
}
/* localdecomp:end medius_dispatch_player_find_answer */

/* localdecomp:start medius_skip_chat_line */
/* medius_skip_chat_line: Return 0x70 bytes to advance past the chat line (1/0x3B). This handler
 * ignores all arguments. */
s32 medius_skip_chat_line(void *connection, s32 index, s32 client, void *reply) {
    return 0x70;
}
/* localdecomp:end medius_skip_chat_line */

/* localdecomp:start medius_dispatch_chat_line_notice */
/* medius_dispatch_chat_line_notice: Pass reply for the chat line notice (1/0x3C) to callback 27
 * with its saved context. Return 0x80 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_chat_line_notice(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[27]) {
        medius_reply_callbacks[27](reply, medius_reply_contexts[27]);
    }
    return 0x80;
}
/* localdecomp:end medius_dispatch_chat_line_notice */

/* localdecomp:start medius_skip_record_4_0x16 */
/* medius_skip_record_4_0x16: Return 0x1C0 bytes to advance past message 4/0x16. This handler
 * ignores all arguments. */
s32 medius_skip_record_4_0x16(void *connection, s32 index, s32 client, void *reply) {
    return 0x1C0;
}
/* localdecomp:end medius_skip_record_4_0x16 */

/* localdecomp:start medius_dispatch_binary_message_notice */
/* medius_dispatch_binary_message_notice: Pass reply for the binary message notice (4/0x17) to
 * callback 73 with its saved context. Return 0x1B0 bytes consumed. connection, index and client
 * are unused. */
s32 medius_dispatch_binary_message_notice(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[73]) {
        medius_reply_callbacks[73](reply, medius_reply_contexts[73]);
    }
    return 0x1B0;
}
/* localdecomp:end medius_dispatch_binary_message_notice */

/* localdecomp:start medius_skip_record_1_0x3d */
/* medius_skip_record_1_0x3d: Return 0x26 bytes to advance past message 1/0x3D. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0x3d(void *connection, s32 index, s32 client, void *reply) {
    return 0x26;
}
/* localdecomp:end medius_skip_record_1_0x3d */

/* localdecomp:start medius_dispatch_slot_28 */
/* medius_dispatch_slot_28: Pass reply for message 1/0x3E to callback 28 with its saved context.
 * Return 0x48 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_28(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[28]) {
        medius_reply_callbacks[28](reply, medius_reply_contexts[28]);
    }
    return 0x48;
}
/* localdecomp:end medius_dispatch_slot_28 */

/* localdecomp:start medius_skip_buddy_add_request */
/* medius_skip_buddy_add_request: Return 0x2C bytes to advance past the buddy add request
 * (1/0x3F). This handler ignores all arguments. */
s32 medius_skip_buddy_add_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end medius_skip_buddy_add_request */

/* localdecomp:start medius_dispatch_buddy_add_answer */
/* medius_dispatch_buddy_add_answer: Pass reply for the buddy add answer (1/0x40) to callback 29
 * with its saved context. Return 0x1C bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_buddy_add_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[29]) {
        medius_reply_callbacks[29](reply, medius_reply_contexts[29]);
    }
    return 0x1C;
}
/* localdecomp:end medius_dispatch_buddy_add_answer */

/* localdecomp:start medius_skip_buddy_remove_request */
/* medius_skip_buddy_remove_request: Return 0x2C bytes to advance past the buddy remove request
 * (1/0x41). This handler ignores all arguments. */
s32 medius_skip_buddy_remove_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end medius_skip_buddy_remove_request */

/* localdecomp:start medius_dispatch_buddy_remove_answer */
/* medius_dispatch_buddy_remove_answer: Pass reply for the buddy remove answer (1/0x42) to
 * callback 30 with its saved context. Return 0x1C bytes consumed. connection, index and client
 * are unused. */
s32 medius_dispatch_buddy_remove_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[30]) {
        medius_reply_callbacks[30](reply, medius_reply_contexts[30]);
    }
    return 0x1C;
}
/* localdecomp:end medius_dispatch_buddy_remove_answer */

/* localdecomp:start medius_skip_record_4_0x05 */
/* medius_skip_record_4_0x05: Return 0x30 bytes to advance past message 4/0x05. This handler
 * ignores all arguments. */
s32 medius_skip_record_4_0x05(void *connection, s32 index, s32 client, void *reply) {
    return 0x30;
}
/* localdecomp:end medius_skip_record_4_0x05 */

/* localdecomp:start medius_skip_record_1_0x43 */
/* medius_skip_record_1_0x43: Return 0x2C bytes to advance past message 1/0x43. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0x43(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end medius_skip_record_1_0x43 */

/* localdecomp:start medius_dispatch_slot_32 */
/* medius_dispatch_slot_32: Pass reply for message 1/0x44 to callback 32 with its saved context.
 * Return 0x40 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_32(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[32]) {
        medius_reply_callbacks[32](reply, medius_reply_contexts[32]);
    }
    return 0x40;
}
/* localdecomp:end medius_dispatch_slot_32 */

/* localdecomp:start medius_dispatch_buddy_added_notice */
/* medius_dispatch_buddy_added_notice: Pass reply for the buddy added notice (4/0x06) to callback
 * 31 with its saved context. Return 0x40 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_buddy_added_notice(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[31]) {
        medius_reply_callbacks[31](reply, medius_reply_contexts[31]);
    }
    return 0x40;
}
/* localdecomp:end medius_dispatch_buddy_added_notice */

/* localdecomp:start medius_skip_record_1_0x45 */
/* medius_skip_record_1_0x45: Return 0x3C bytes to advance past message 1/0x45. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0x45(void *connection, s32 index, s32 client, void *reply) {
    return 0x3C;
}
/* localdecomp:end medius_skip_record_1_0x45 */

/* localdecomp:start medius_skip_record_4_0x07 */
/* medius_skip_record_4_0x07: Return 0x38 bytes to advance past message 4/0x07. This handler
 * ignores all arguments. */
s32 medius_skip_record_4_0x07(void *connection, s32 index, s32 client, void *reply) {
    return 0x38;
}
/* localdecomp:end medius_skip_record_4_0x07 */

/* localdecomp:start medius_skip_record_1_0x46 */
/* medius_skip_record_1_0x46: Return 0x34 bytes to advance past message 1/0x46. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0x46(void *connection, s32 index, s32 client, void *reply) {
    return 0x34;
}
/* localdecomp:end medius_skip_record_1_0x46 */

/* localdecomp:start medius_skip_ignore_list_request */
/* medius_skip_ignore_list_request: Return 0x26 bytes to advance past the ignore list request
 * (1/0xC0). This handler ignores all arguments. */
s32 medius_skip_ignore_list_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x26;
}
/* localdecomp:end medius_skip_ignore_list_request */

/* localdecomp:start medius_dispatch_ignore_list_entry */
/* medius_dispatch_ignore_list_entry: Pass reply for the ignore list entry (1/0xC1) to callback 33
 * with its saved context. Return 0x48 bytes consumed. */
s32 medius_dispatch_ignore_list_entry(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[33]) {
        medius_reply_callbacks[33](reply, medius_reply_contexts[33]);
    }
    return 0x48;
}
/* localdecomp:end medius_dispatch_ignore_list_entry */

/* localdecomp:start medius_skip_ignore_add_request */
/* medius_skip_ignore_add_request: Return 0x2C bytes to advance past the ignore add request
 * (1/0xC2). This handler ignores all arguments. */
s32 medius_skip_ignore_add_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end medius_skip_ignore_add_request */

/* localdecomp:start medius_dispatch_ignore_add_answer */
/* medius_dispatch_ignore_add_answer: Pass reply for the ignore add answer (1/0xC3) to callback 34
 * with its saved context. Return 0x1C bytes consumed. */
s32 medius_dispatch_ignore_add_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[34]) {
        medius_reply_callbacks[34](reply, medius_reply_contexts[34]);
    }
    return 0x1C;
}
/* localdecomp:end medius_dispatch_ignore_add_answer */

/* localdecomp:start medius_skip_ignore_remove_request */
/* medius_skip_ignore_remove_request: Return 0x2C bytes to advance past the ignore remove request
 * (1/0xC4). This handler ignores all arguments. */
s32 medius_skip_ignore_remove_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end medius_skip_ignore_remove_request */

/* localdecomp:start medius_dispatch_ignore_remove_answer */
/* medius_dispatch_ignore_remove_answer: Pass reply for the ignore remove answer (1/0xC5) to
 * callback 35 with its saved context. Return 0x1C bytes consumed. */
s32 medius_dispatch_ignore_remove_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[35]) {
        medius_reply_callbacks[35](reply, medius_reply_contexts[35]);
    }
    return 0x1C;
}
/* localdecomp:end medius_dispatch_ignore_remove_answer */

/* localdecomp:start medius_skip_licence_text_request */
/* medius_skip_licence_text_request: Return 0x2C bytes to advance past the licence text request
 * (1/0x47). This handler ignores all arguments. */
s32 medius_skip_licence_text_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end medius_skip_licence_text_request */

/* localdecomp:start medius_dispatch_licence_text_part */
/* medius_dispatch_licence_text_part: Pass reply for the licence text part (1/0x48) to callback 36
 * with its saved context. Return 0x120 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_licence_text_part(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[36]) {
        medius_reply_callbacks[36](reply, medius_reply_contexts[36]);
    }
    return 0x120;
}
/* localdecomp:end medius_dispatch_licence_text_part */

/* localdecomp:start medius_skip_presence_update */
/* medius_skip_presence_update: Return 0x18 bytes to advance past the presence update (1/0x49).
 * This handler ignores all arguments. */
s32 medius_skip_presence_update(void *connection, s32 index, s32 client, void *reply) {
    return 0x18;
}
/* localdecomp:end medius_skip_presence_update */

/* localdecomp:start medius_skip_news_request */
/* medius_skip_news_request: Return 0x2C bytes to advance past the news request (1/0x4B). This
 * handler ignores all arguments. */
s32 medius_skip_news_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end medius_skip_news_request */

/* localdecomp:start medius_skip_all_news_request */
/* medius_skip_all_news_request: Return 0x2C bytes to advance past the all news request (1/0x4C).
 * This handler ignores all arguments. */
s32 medius_skip_all_news_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end medius_skip_all_news_request */

/* localdecomp:start medius_dispatch_news_entry */
/* medius_dispatch_news_entry: Pass reply for the news entry (1/0x4D) to callback 37 with its
 * saved context. Return 0x40C bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_news_entry(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[37]) {
        medius_reply_callbacks[37](reply, medius_reply_contexts[37]);
    }
    return 0x40C;
}
/* localdecomp:end medius_dispatch_news_entry */

/* localdecomp:start medius_skip_game_list_filter_add_request */
/* medius_skip_game_list_filter_add_request: Return 0x34 bytes to advance past the game list
 * filter add request (1/0x4E). This handler ignores all arguments. */
s32 medius_skip_game_list_filter_add_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x34;
}
/* localdecomp:end medius_skip_game_list_filter_add_request */

/* localdecomp:start medius_dispatch_game_list_filter_add_answer */
/* medius_dispatch_game_list_filter_add_answer: Pass reply for the game list filter add answer
 * (1/0x4F) to callback 38 with its saved context. Return 0x1C bytes consumed. connection, index
 * and client are unused. */
s32 medius_dispatch_game_list_filter_add_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[38]) {
        medius_reply_callbacks[38](reply, medius_reply_contexts[38]);
    }
    return 0x1C;
}
/* localdecomp:end medius_dispatch_game_list_filter_add_answer */

/* localdecomp:start medius_skip_game_list_filter_remove_request */
/* medius_skip_game_list_filter_remove_request: Return 0x2C bytes to advance past the game list
 * filter remove request (1/0x50). This handler ignores all arguments. */
s32 medius_skip_game_list_filter_remove_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end medius_skip_game_list_filter_remove_request */

/* localdecomp:start medius_dispatch_game_list_filter_remove_answer */
/* medius_dispatch_game_list_filter_remove_answer: Pass reply for the game list filter remove
 * answer (1/0x51) to callback 39 with its saved context. Return 0x1C bytes consumed. connection,
 * index and client are unused. */
s32 medius_dispatch_game_list_filter_remove_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[39]) {
        medius_reply_callbacks[39](reply, medius_reply_contexts[39]);
    }
    return 0x1C;
}
/* localdecomp:end medius_dispatch_game_list_filter_remove_answer */

/* localdecomp:start medius_skip_record_1_0x52 */
/* medius_skip_record_1_0x52: Return 0x26 bytes to advance past message 1/0x52. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0x52(void *connection, s32 index, s32 client, void *reply) {
    return 0x26;
}
/* localdecomp:end medius_skip_record_1_0x52 */

/* localdecomp:start medius_dispatch_slot_40 */
/* medius_dispatch_slot_40: Pass reply for message 1/0x53 to callback 40 with its saved context.
 * Return 0x2C bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_40(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[40]) {
        medius_reply_callbacks[40](reply, medius_reply_contexts[40]);
    }
    return 0x2C;
}
/* localdecomp:end medius_dispatch_slot_40 */

/* localdecomp:start medius_skip_clan_create_request */
/* medius_skip_clan_create_request: Return 0x4C bytes to advance past the clan create request
 * (1/0x54). This handler ignores all arguments. */
s32 medius_skip_clan_create_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x4C;
}
/* localdecomp:end medius_skip_clan_create_request */

/* localdecomp:start medius_dispatch_clan_create_answer */
/* medius_dispatch_clan_create_answer: Pass reply for the clan create answer (1/0x55) to callback
 * 74 with its saved context. Return 0x20 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_clan_create_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[74]) {
        medius_reply_callbacks[74](reply, medius_reply_contexts[74]);
    }
    return 0x20;
}
/* localdecomp:end medius_dispatch_clan_create_answer */

/* localdecomp:start medius_skip_clan_disband_request */
/* medius_skip_clan_disband_request: Return 0x2C bytes to advance past the clan disband request
 * (1/0x56). This handler ignores all arguments. */
s32 medius_skip_clan_disband_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end medius_skip_clan_disband_request */

/* localdecomp:start medius_dispatch_clan_disband_answer */
/* medius_dispatch_clan_disband_answer: Pass reply for the clan disband answer (1/0x57) to
 * callback 75 with its saved context. Return 0x1C bytes consumed. connection, index and client
 * are unused. */
s32 medius_dispatch_clan_disband_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[75]) {
        medius_reply_callbacks[75](reply, medius_reply_contexts[75]);
    }
    return 0x1C;
}
/* localdecomp:end medius_dispatch_clan_disband_answer */

/* localdecomp:start medius_skip_clan_by_id_request */
/* medius_skip_clan_by_id_request: Return 0x30 bytes to advance past the clan by id request
 * (1/0x58). This handler ignores all arguments. */
s32 medius_skip_clan_by_id_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x30;
}
/* localdecomp:end medius_skip_clan_by_id_request */

/* localdecomp:start medius_dispatch_clan_by_id_answer */
/* medius_dispatch_clan_by_id_answer: Pass reply for the clan by id answer (1/0x59) to callback 76
 * with its saved context. Return 0x168 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_clan_by_id_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[76]) {
        medius_reply_callbacks[76](reply, medius_reply_contexts[76]);
    }
    return 0x168;
}
/* localdecomp:end medius_dispatch_clan_by_id_answer */

/* localdecomp:start medius_skip_clan_by_name_request */
/* medius_skip_clan_by_name_request: Return 0x4C bytes to advance past the clan by name request
 * (1/0x5A). This handler ignores all arguments. */
s32 medius_skip_clan_by_name_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x4C;
}
/* localdecomp:end medius_skip_clan_by_name_request */

/* localdecomp:start medius_dispatch_clan_by_name_answer */
/* medius_dispatch_clan_by_name_answer: Pass reply for the clan by name answer (1/0x5B) to
 * callback 77 with its saved context. Return 0x148 bytes consumed. connection, index and client
 * are unused. */
s32 medius_dispatch_clan_by_name_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[77]) {
        medius_reply_callbacks[77](reply, medius_reply_contexts[77]);
    }
    return 0x148;
}
/* localdecomp:end medius_dispatch_clan_by_name_answer */

/* localdecomp:start medius_skip_clan_leader_transfer_request */
/* medius_skip_clan_leader_transfer_request: Return 0x4C bytes to advance past the clan leader
 * transfer request (1/0x5C). This handler ignores all arguments. */
s32 medius_skip_clan_leader_transfer_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x4C;
}
/* localdecomp:end medius_skip_clan_leader_transfer_request */

/* localdecomp:start medius_dispatch_clan_leader_transfer_answer */
/* medius_dispatch_clan_leader_transfer_answer: Pass reply for the clan leader transfer answer
 * (1/0x5D) to callback 78 with its saved context. Return 0x1C bytes consumed. connection, index
 * and client are unused. */
s32 medius_dispatch_clan_leader_transfer_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[78]) {
        medius_reply_callbacks[78](reply, medius_reply_contexts[78]);
    }
    return 0x1C;
}
/* localdecomp:end medius_dispatch_clan_leader_transfer_answer */

/* localdecomp:start medius_skip_record_1_0x5e */
/* medius_skip_record_1_0x5e: Return 0xF4 bytes to advance past message 1/0x5E. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0x5e(void *connection, s32 index, s32 client, void *reply) {
    return 0xF4;
}
/* localdecomp:end medius_skip_record_1_0x5e */

/* localdecomp:start medius_dispatch_slot_79 */
/* medius_dispatch_slot_79: Pass reply for message 1/0x5F to callback 79 with its saved context.
 * Return 0x1C bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_79(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[79]) {
        medius_reply_callbacks[79](reply, medius_reply_contexts[79]);
    }
    return 0x1C;
}
/* localdecomp:end medius_dispatch_slot_79 */

/* localdecomp:start medius_skip_clan_member_remove_request */
/* medius_skip_clan_member_remove_request: Return 0x30 bytes to advance past the clan member
 * remove request (1/0x60). This handler ignores all arguments. */
s32 medius_skip_clan_member_remove_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x30;
}
/* localdecomp:end medius_skip_clan_member_remove_request */

/* localdecomp:start medius_dispatch_clan_member_remove_answer */
/* medius_dispatch_clan_member_remove_answer: Pass reply for the clan member remove answer
 * (1/0x61) to callback 80 with its saved context. Return 0x1C bytes consumed. connection, index
 * and client are unused. */
s32 medius_dispatch_clan_member_remove_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[80]) {
        medius_reply_callbacks[80](reply, medius_reply_contexts[80]);
    }
    return 0x1C;
}
/* localdecomp:end medius_dispatch_clan_member_remove_answer */

/* localdecomp:start medius_skip_clan_invite_request */
/* medius_skip_clan_invite_request: Return 0xF4 bytes to advance past the clan invite request
 * (1/0x62). This handler ignores all arguments. */
s32 medius_skip_clan_invite_request(void *connection, s32 index, s32 client, void *reply) {
    return 0xF4;
}
/* localdecomp:end medius_skip_clan_invite_request */

/* localdecomp:start medius_dispatch_clan_invite_answer */
/* medius_dispatch_clan_invite_answer: Pass reply for the clan invite answer (1/0x63) to callback
 * 81 with its saved context. Return 0x1C bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_clan_invite_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[81]) {
        medius_reply_callbacks[81](reply, medius_reply_contexts[81]);
    }
    return 0x1C;
}
/* localdecomp:end medius_dispatch_clan_invite_answer */

/* localdecomp:start medius_skip_clan_invitation_list_request */
/* medius_skip_clan_invitation_list_request: Return 0x30 bytes to advance past the clan invitation
 * list request (1/0x64). This handler ignores all arguments. */
s32 medius_skip_clan_invitation_list_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x30;
}
/* localdecomp:end medius_skip_clan_invitation_list_request */

/* localdecomp:start medius_dispatch_clan_invitation_entry */
/* medius_dispatch_clan_invitation_entry: Pass reply for the clan invitation entry (1/0x65) to
 * callback 82 with its saved context. Return 0x118 bytes consumed. connection, index and client
 * are unused. */
s32 medius_dispatch_clan_invitation_entry(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[82]) {
        medius_reply_callbacks[82](reply, medius_reply_contexts[82]);
    }
    return 0x118;
}
/* localdecomp:end medius_dispatch_clan_invitation_entry */

/* localdecomp:start medius_skip_clan_invitations_sent_request */
/* medius_skip_clan_invitations_sent_request: Return 0x30 bytes to advance past the clan
 * invitations sent request (1/0x7A). This handler ignores all arguments. */
s32 medius_skip_clan_invitations_sent_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x30;
}
/* localdecomp:end medius_skip_clan_invitations_sent_request */

/* localdecomp:start medius_dispatch_clan_invitations_sent_entry */
/* medius_dispatch_clan_invitations_sent_entry: Pass reply for the clan invitations sent entry
 * (1/0x7B) to callback 83 with its saved context. Return 0x114 bytes consumed. connection, index
 * and client are unused. */
s32 medius_dispatch_clan_invitations_sent_entry(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[83]) {
        medius_reply_callbacks[83](reply, medius_reply_contexts[83]);
    }
    return 0x114;
}
/* localdecomp:end medius_dispatch_clan_invitations_sent_entry */

/* localdecomp:start medius_skip_clan_invitation_reply_request */
/* medius_skip_clan_invitation_reply_request: Return 0xF8 bytes to advance past the clan
 * invitation reply request (1/0x66). This handler ignores all arguments. */
s32 medius_skip_clan_invitation_reply_request(void *connection, s32 index, s32 client, void *reply) {
    return 0xF8;
}
/* localdecomp:end medius_skip_clan_invitation_reply_request */

/* localdecomp:start medius_dispatch_clan_invitation_reply_answer */
/* medius_dispatch_clan_invitation_reply_answer: Pass reply for the clan invitation reply answer
 * (1/0x67) to callback 84 with its saved context. Return 0x1C bytes consumed. connection, index
 * and client are unused. */
s32 medius_dispatch_clan_invitation_reply_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[84]) {
        medius_reply_callbacks[84](reply, medius_reply_contexts[84]);
    }
    return 0x1C;
}
/* localdecomp:end medius_dispatch_clan_invitation_reply_answer */

/* localdecomp:start medius_skip_clan_invitation_revoke_request */
/* medius_skip_clan_invitation_revoke_request: Return 0x2C bytes to advance past the clan
 * invitation revoke request (1/0x68). This handler ignores all arguments. */
s32 medius_skip_clan_invitation_revoke_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end medius_skip_clan_invitation_revoke_request */

/* localdecomp:start medius_dispatch_clan_invitation_revoke_answer */
/* medius_dispatch_clan_invitation_revoke_answer: Pass reply for the clan invitation revoke answer
 * (1/0x69) to callback 85 with its saved context. Return 0x1C bytes consumed. connection, index
 * and client are unused. */
s32 medius_dispatch_clan_invitation_revoke_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[85]) {
        medius_reply_callbacks[85](reply, medius_reply_contexts[85]);
    }
    return 0x1C;
}
/* localdecomp:end medius_dispatch_clan_invitation_revoke_answer */

/* localdecomp:start medius_skip_clan_challenge_request */
/* medius_skip_clan_challenge_request: Return 0xF4 bytes to advance past the clan challenge
 * request (1/0x6A). This handler ignores all arguments. */
s32 medius_skip_clan_challenge_request(void *connection, s32 index, s32 client, void *reply) {
    return 0xF4;
}
/* localdecomp:end medius_skip_clan_challenge_request */

/* localdecomp:start medius_dispatch_clan_challenge_answer */
/* medius_dispatch_clan_challenge_answer: Pass reply for the clan challenge answer (1/0x6B) to
 * callback 86 with its saved context. Return 0x1C bytes consumed. connection, index and client
 * are unused. */
s32 medius_dispatch_clan_challenge_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[86]) {
        medius_reply_callbacks[86](reply, medius_reply_contexts[86]);
    }
    return 0x1C;
}
/* localdecomp:end medius_dispatch_clan_challenge_answer */

/* localdecomp:start medius_skip_clan_message_list_request */
/* medius_skip_clan_message_list_request: Return 0x34 bytes to advance past the clan message list
 * request (1/0x6C). This handler ignores all arguments. */
s32 medius_skip_clan_message_list_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x34;
}
/* localdecomp:end medius_skip_clan_message_list_request */

/* localdecomp:start medius_dispatch_clan_message_entry */
/* medius_dispatch_clan_message_entry: Pass reply for the clan message entry (1/0x6D) to callback
 * 87 with its saved context. Return 0xEC bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_clan_message_entry(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[87]) {
        medius_reply_callbacks[87](reply, medius_reply_contexts[87]);
    }
    return 0xEC;
}
/* localdecomp:end medius_dispatch_clan_message_entry */

/* localdecomp:start medius_skip_clan_message_post_request */
/* medius_skip_clan_message_post_request: Return 0xEE bytes to advance past the clan message post
 * request (1/0x6E). This handler ignores all arguments. */
s32 medius_skip_clan_message_post_request(void *connection, s32 index, s32 client, void *reply) {
    return 0xEE;
}
/* localdecomp:end medius_skip_clan_message_post_request */

/* localdecomp:start medius_dispatch_clan_message_post_answer */
/* medius_dispatch_clan_message_post_answer: Pass reply for the clan message post answer (1/0x6F)
 * to callback 88 with its saved context. Return 0x1C bytes consumed. connection, index and client
 * are unused. */
s32 medius_dispatch_clan_message_post_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[88]) {
        medius_reply_callbacks[88](reply, medius_reply_contexts[88]);
    }
    return 0x1C;
}
/* localdecomp:end medius_dispatch_clan_message_post_answer */

/* localdecomp:start medius_skip_clan_message_edit_request */
/* medius_skip_clan_message_edit_request: Return 0xF4 bytes to advance past the clan message edit
 * request (1/0x70). This handler ignores all arguments. */
s32 medius_skip_clan_message_edit_request(void *connection, s32 index, s32 client, void *reply) {
    return 0xF4;
}
/* localdecomp:end medius_skip_clan_message_edit_request */

/* localdecomp:start medius_dispatch_clan_message_edit_answer */
/* medius_dispatch_clan_message_edit_answer: Pass reply for the clan message edit answer (1/0x71)
 * to callback 89 with its saved context. Return 0x1C bytes consumed. connection, index and client
 * are unused. */
s32 medius_dispatch_clan_message_edit_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[89]) {
        medius_reply_callbacks[89](reply, medius_reply_contexts[89]);
    }
    return 0x1C;
}
/* localdecomp:end medius_dispatch_clan_message_edit_answer */

/* localdecomp:start medius_skip_clan_message_delete_request */
/* medius_skip_clan_message_delete_request: Return 0x2C bytes to advance past the clan message
 * delete request (1/0x72). This handler ignores all arguments. */
s32 medius_skip_clan_message_delete_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end medius_skip_clan_message_delete_request */

/* localdecomp:start medius_dispatch_clan_message_delete_answer */
/* medius_dispatch_clan_message_delete_answer: Pass reply for the clan message delete answer
 * (1/0x73) to callback 90 with its saved context. Return 0x1C bytes consumed. connection, index
 * and client are unused. */
s32 medius_dispatch_clan_message_delete_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[90]) {
        medius_reply_callbacks[90](reply, medius_reply_contexts[90]);
    }
    return 0x1C;
}
/* localdecomp:end medius_dispatch_clan_message_delete_answer */

/* localdecomp:start medius_skip_clan_challenge_reply_request */
/* medius_skip_clan_challenge_reply_request: Return 0xF8 bytes to advance past the clan challenge
 * reply request (1/0x74). This handler ignores all arguments. */
s32 medius_skip_clan_challenge_reply_request(void *connection, s32 index, s32 client, void *reply) {
    return 0xF8;
}
/* localdecomp:end medius_skip_clan_challenge_reply_request */

/* localdecomp:start medius_dispatch_clan_challenge_reply_answer */
/* medius_dispatch_clan_challenge_reply_answer: Pass reply for the clan challenge reply answer
 * (1/0x75) to callback 91 with its saved context. Return 0x1C bytes consumed. connection, index
 * and client are unused. */
s32 medius_dispatch_clan_challenge_reply_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[91]) {
        medius_reply_callbacks[91](reply, medius_reply_contexts[91]);
    }
    return 0x1C;
}
/* localdecomp:end medius_dispatch_clan_challenge_reply_answer */

/* localdecomp:start medius_skip_clan_challenge_revoke_request */
/* medius_skip_clan_challenge_revoke_request: Return 0x2C bytes to advance past the clan challenge
 * revoke request (1/0x76). This handler ignores all arguments. */
s32 medius_skip_clan_challenge_revoke_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end medius_skip_clan_challenge_revoke_request */

/* localdecomp:start medius_dispatch_clan_challenge_revoke_answer */
/* medius_dispatch_clan_challenge_revoke_answer: Pass reply for the clan challenge revoke answer
 * (1/0x77) to callback 92 with its saved context. Return 0x1C bytes consumed. connection, index
 * and client are unused. */
s32 medius_dispatch_clan_challenge_revoke_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[92]) {
        medius_reply_callbacks[92](reply, medius_reply_contexts[92]);
    }
    return 0x1C;
}
/* localdecomp:end medius_dispatch_clan_challenge_revoke_answer */

/* localdecomp:start medius_skip_my_clan_request */
/* medius_skip_my_clan_request: Return 0x30 bytes to advance past the my clan request (1/0x7C).
 * This handler ignores all arguments. */
s32 medius_skip_my_clan_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x30;
}
/* localdecomp:end medius_skip_my_clan_request */

/* localdecomp:start medius_dispatch_my_clan_entry */
/* medius_dispatch_my_clan_entry: Pass reply for the my clan entry (1/0x7D) to callback 96 with
 * its saved context. Return 0x170 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_my_clan_entry(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[96]) {
        medius_reply_callbacks[96](reply, medius_reply_contexts[96]);
    }
    return 0x170;
}
/* localdecomp:end medius_dispatch_my_clan_entry */

/* localdecomp:start medius_skip_clan_challenge_list_request */
/* medius_skip_clan_challenge_list_request: Return 0x3C bytes to advance past the clan challenge
 * list request (1/0x82). This handler ignores all arguments. */
s32 medius_skip_clan_challenge_list_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x3C;
}
/* localdecomp:end medius_skip_clan_challenge_list_request */

/* localdecomp:start medius_dispatch_clan_challenge_entry */
/* medius_dispatch_clan_challenge_entry: Pass reply for the clan challenge entry (1/0x83) to
 * callback 97 with its saved context. Return 0x1C4 bytes consumed. connection, index and client
 * are unused. */
s32 medius_dispatch_clan_challenge_entry(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[97]) {
        medius_reply_callbacks[97](reply, medius_reply_contexts[97]);
    }
    return 0x1C4;
}
/* localdecomp:end medius_dispatch_clan_challenge_entry */

/* localdecomp:start medius_skip_record_1_0x80 */
/* medius_skip_record_1_0x80: Return 0x2C bytes to advance past message 1/0x80. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0x80(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end medius_skip_record_1_0x80 */

/* localdecomp:start medius_dispatch_slot_93 */
/* medius_dispatch_slot_93: Pass reply for message 1/0x81 to callback 93 with its saved context.
 * Return 0x1C bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_93(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[93]) {
        medius_reply_callbacks[93](reply, medius_reply_contexts[93]);
    }
    return 0x1C;
}
/* localdecomp:end medius_dispatch_slot_93 */

/* localdecomp:start medius_skip_clan_all_messages_request */
/* medius_skip_clan_all_messages_request: Return 0x30 bytes to advance past the clan all messages
 * request (1/0x7E). This handler ignores all arguments. */
s32 medius_skip_clan_all_messages_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x30;
}
/* localdecomp:end medius_skip_clan_all_messages_request */

/* localdecomp:start medius_dispatch_clan_all_messages_entry */
/* medius_dispatch_clan_all_messages_entry: Pass reply for the clan all messages entry (1/0x7F) to
 * callback 94 with its saved context. Return 0xF0 bytes consumed. connection, index and client
 * are unused. */
s32 medius_dispatch_clan_all_messages_entry(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[94]) {
        medius_reply_callbacks[94](reply, medius_reply_contexts[94]);
    }
    return 0xF0;
}
/* localdecomp:end medius_dispatch_clan_all_messages_entry */

/* localdecomp:start medius_skip_clan_challenge_history_request */
/* medius_skip_clan_challenge_history_request: Return 0x38 bytes to advance past the clan
 * challenge history request (1/0x78). This handler ignores all arguments. */
s32 medius_skip_clan_challenge_history_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x38;
}
/* localdecomp:end medius_skip_clan_challenge_history_request */

/* localdecomp:start medius_dispatch_clan_challenge_history_entry */
/* medius_dispatch_clan_challenge_history_entry: Pass reply for the clan challenge history entry
 * (1/0x79) to callback 95 with its saved context. Return 0x28 bytes consumed. connection, index
 * and client are unused. */
s32 medius_dispatch_clan_challenge_history_entry(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[95]) {
        medius_reply_callbacks[95](reply, medius_reply_contexts[95]);
    }
    return 0x28;
}
/* localdecomp:end medius_dispatch_clan_challenge_history_entry */

/* localdecomp:start medius_skip_clan_stats_upload_request */
/* medius_skip_clan_stats_upload_request: Return 0x12C bytes to advance past the clan stats upload
 * request (1/0x84). This handler ignores all arguments. */
s32 medius_skip_clan_stats_upload_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x12C;
}
/* localdecomp:end medius_skip_clan_stats_upload_request */

/* localdecomp:start medius_dispatch_clan_stats_upload_answer */
/* medius_dispatch_clan_stats_upload_answer: Pass reply for the clan stats upload answer (1/0x85)
 * to callback 98 with its saved context. Return 0x1C bytes consumed. connection, index and client
 * are unused. */
s32 medius_dispatch_clan_stats_upload_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[98]) {
        medius_reply_callbacks[98](reply, medius_reply_contexts[98]);
    }
    return 0x1C;
}
/* localdecomp:end medius_dispatch_clan_stats_upload_answer */

/* localdecomp:start medius_skip_keep_alive_request */
/* medius_skip_keep_alive_request: Return 0x26 bytes to advance past the keep alive request
 * (1/0x1B). This handler ignores all arguments. */
s32 medius_skip_keep_alive_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x26;
}
/* localdecomp:end medius_skip_keep_alive_request */

/* localdecomp:start medius_dispatch_keep_alive_answer */
/* medius_dispatch_keep_alive_answer: Pass reply for the keep alive answer (1/0x1C) to callback 42
 * with its saved context. Return 0x30 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_keep_alive_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[42]) {
        medius_reply_callbacks[42](reply, medius_reply_contexts[42]);
    }
    return 0x30;
}
/* localdecomp:end medius_dispatch_keep_alive_answer */

/* localdecomp:start medius_skip_record_1_0x86 */
/* medius_skip_record_1_0x86: Return 0x26 bytes to advance past message 1/0x86. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0x86(void *connection, s32 index, s32 client, void *reply) {
    return 0x26;
}
/* localdecomp:end medius_skip_record_1_0x86 */

/* localdecomp:start medius_dispatch_slot_41 */
/* medius_dispatch_slot_41: Pass reply for message 1/0x87 to callback 41 with its saved context.
 * Return 0x4D bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_41(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[41]) {
        medius_reply_callbacks[41](reply, medius_reply_contexts[41]);
    }
    return 0x4D;
}
/* localdecomp:end medius_dispatch_slot_41 */

/* localdecomp:start medius_skip_world_security_request */
/* medius_skip_world_security_request: Return 0x30 bytes to advance past the world security
 * request (1/0x88). This handler ignores all arguments. */
s32 medius_skip_world_security_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x30;
}
/* localdecomp:end medius_skip_world_security_request */

/* localdecomp:start medius_dispatch_world_security_answer */
/* medius_dispatch_world_security_answer: Pass reply for the world security answer (1/0x89) to
 * callback 43 with its saved context. Return 0x28 bytes consumed. connection, index and client
 * are unused. */
s32 medius_dispatch_world_security_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[43]) {
        medius_reply_callbacks[43](reply, medius_reply_contexts[43]);
    }
    return 0x28;
}
/* localdecomp:end medius_dispatch_world_security_answer */

/* localdecomp:start medius_skip_record_1_0x8a */
/* medius_skip_record_1_0x8a: Return 0x38 bytes to advance past message 1/0x8A. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0x8a(void *connection, s32 index, s32 client, void *reply) {
    return 0x38;
}
/* localdecomp:end medius_skip_record_1_0x8a */

/* localdecomp:start medius_dispatch_slot_44 */
/* medius_dispatch_slot_44: Pass reply for message 1/0x8B to callback 44 with its saved context.
 * Return 0x1C bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_44(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[44]) {
        medius_reply_callbacks[44](reply, medius_reply_contexts[44]);
    }
    return 0x1C;
}
/* localdecomp:end medius_dispatch_slot_44 */

/* localdecomp:start medius_skip_record_1_0x13 */
/* medius_skip_record_1_0x13: Return 0x46 bytes to advance past message 1/0x13. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0x13(void *connection, s32 index, s32 client, void *reply) {
    return 0x46;
}
/* localdecomp:end medius_skip_record_1_0x13 */

/* localdecomp:start medius_dispatch_slot_11 */
/* medius_dispatch_slot_11: Pass reply for message 1/0x14 to callback 11 with its saved context.
 * Return 0x1C bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_11(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[11]) {
        medius_reply_callbacks[11](reply, medius_reply_contexts[11]);
    }
    return 0x1C;
}
/* localdecomp:end medius_dispatch_slot_11 */

/* localdecomp:start medius_skip_account_id_request */
/* medius_skip_account_id_request: Return 0x46 bytes to advance past the account id request
 * (1/0x17). This handler ignores all arguments. */
s32 medius_skip_account_id_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x46;
}
/* localdecomp:end medius_skip_account_id_request */

/* localdecomp:start medius_dispatch_account_id_answer */
/* medius_dispatch_account_id_answer: Pass reply for the account id answer (1/0x18) to callback 3
 * with its saved context. Return 0x20 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_account_id_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[3]) {
        medius_reply_callbacks[3](reply, medius_reply_contexts[3]);
    }
    return 0x20;
}
/* localdecomp:end medius_dispatch_account_id_answer */

/* localdecomp:start medius_skip_city_list_request */
/* medius_skip_city_list_request: Return 0x26 bytes to advance past the city list request
 * (1/0x8C). This handler ignores all arguments. */
s32 medius_skip_city_list_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x26;
}
/* localdecomp:end medius_skip_city_list_request */

/* localdecomp:start medius_dispatch_city_list_entry */
/* medius_dispatch_city_list_entry: Pass reply for the city list entry (1/0x8D) to callback 45
 * with its saved context. Return 0x64 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_city_list_entry(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[45]) {
        medius_reply_callbacks[45](reply, medius_reply_contexts[45]);
    }
    return 0x64;
}
/* localdecomp:end medius_dispatch_city_list_entry */

/* localdecomp:start medius_skip_record_1_0x8e */
/* medius_skip_record_1_0x8e: Return 0x2C bytes to advance past message 1/0x8E. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0x8e(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end medius_skip_record_1_0x8e */

/* localdecomp:start medius_dispatch_slot_46 */
/* medius_dispatch_slot_46: Pass reply for message 1/0x8F to callback 46 with its saved context.
 * Return 0x1C bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_46(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[46]) {
        medius_reply_callbacks[46](reply, medius_reply_contexts[46]);
    }
    return 0x1C;
}
/* localdecomp:end medius_dispatch_slot_46 */

/* localdecomp:start medius_skip_record_1_0x90 */
/* medius_skip_record_1_0x90: Return 0x2C bytes to advance past message 1/0x90. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0x90(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end medius_skip_record_1_0x90 */

/* localdecomp:start medius_dispatch_slot_99 */
/* medius_dispatch_slot_99: Pass reply for message 1/0x91 to callback 99 with its saved context.
 * Return 0x44 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_99(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[99]) {
        medius_reply_callbacks[99](reply, medius_reply_contexts[99]);
    }
    return 0x44;
}
/* localdecomp:end medius_dispatch_slot_99 */

/* localdecomp:start medius_skip_record_1_0x92 */
/* medius_skip_record_1_0x92: Return 0x38 bytes to advance past message 1/0x92. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0x92(void *connection, s32 index, s32 client, void *reply) {
    return 0x38;
}
/* localdecomp:end medius_skip_record_1_0x92 */

/* localdecomp:start medius_dispatch_slot_47 */
/* medius_dispatch_slot_47: Pass reply for message 1/0x93 to callback 47 with its saved context.
 * Return 0x20 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_47(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[47]) {
        medius_reply_callbacks[47](reply, medius_reply_contexts[47]);
    }
    return 0x20;
}
/* localdecomp:end medius_dispatch_slot_47 */

/* localdecomp:start medius_skip_record_1_0xcc */
/* medius_skip_record_1_0xcc: Return 0x30 bytes to advance past message 1/0xCC. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0xcc(void *connection, s32 index, s32 client, void *reply) {
    return 0x30;
}
/* localdecomp:end medius_skip_record_1_0xcc */

/* localdecomp:start medius_dispatch_slot_48 */
/* medius_dispatch_slot_48: Pass reply for message 1/0xCD to callback 48 with its saved context.
 * Return 0x20 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_48(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[48]) {
        medius_reply_callbacks[48](reply, medius_reply_contexts[48]);
    }
    return 0x20;
}
/* localdecomp:end medius_dispatch_slot_48 */

/* localdecomp:start medius_skip_record_1_0x94 */
/* medius_skip_record_1_0x94: Return 0x3C bytes to advance past message 1/0x94. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0x94(void *connection, s32 index, s32 client, void *reply) {
    return 0x3C;
}
/* localdecomp:end medius_skip_record_1_0x94 */

/* localdecomp:start medius_dispatch_slot_49 */
/* medius_dispatch_slot_49: Pass reply for message 1/0x95 to callback 49 with its saved context.
 * Return 0x48 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_49(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[49]) {
        medius_reply_callbacks[49](reply, medius_reply_contexts[49]);
    }
    return 0x48;
}
/* localdecomp:end medius_dispatch_slot_49 */

/* localdecomp:start medius_skip_chat_toggle_request */
/* medius_skip_chat_toggle_request: Return 0x2C bytes to advance past the chat toggle request
 * (1/0x96). This handler ignores all arguments. */
s32 medius_skip_chat_toggle_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end medius_skip_chat_toggle_request */

/* localdecomp:start medius_dispatch_chat_toggle_answer */
/* medius_dispatch_chat_toggle_answer: Pass reply for the chat toggle answer (1/0x97) to callback
 * 50 with its saved context. Return 0x1C bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_chat_toggle_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[50]) {
        medius_reply_callbacks[50](reply, medius_reply_contexts[50]);
    }
    return 0x1C;
}
/* localdecomp:end medius_dispatch_chat_toggle_answer */

/* localdecomp:start medius_skip_chat_text_check_request */
/* medius_skip_chat_text_check_request: Return 0x6C bytes to advance past the chat text check
 * request (1/0x98). This handler ignores all arguments. */
s32 medius_skip_chat_text_check_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x6C;
}
/* localdecomp:end medius_skip_chat_text_check_request */

/* localdecomp:start medius_dispatch_chat_text_check_answer */
/* medius_dispatch_chat_text_check_answer: Pass reply for the chat text check answer (1/0x99) to
 * callback 51 with its saved context. Return 0x5C bytes consumed. connection, index and client
 * are unused. */
s32 medius_dispatch_chat_text_check_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[51]) {
        medius_reply_callbacks[51](reply, medius_reply_contexts[51]);
    }
    return 0x5C;
}
/* localdecomp:end medius_dispatch_chat_text_check_answer */

/* localdecomp:start medius_dispatch_game_world_id_changed_notice */
/* medius_dispatch_game_world_id_changed_notice: Pass reply for the game world id changed notice
 * (1/0x9A) to callback 52 with its saved context. Return 0x8 bytes consumed. connection, index
 * and client are unused. */
s32 medius_dispatch_game_world_id_changed_notice(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[52]) {
        medius_reply_callbacks[52](reply, medius_reply_contexts[52]);
    }
    return 0x8;
}
/* localdecomp:end medius_dispatch_game_world_id_changed_notice */

/* localdecomp:start medius_skip_record_1_0x9b */
/* medius_skip_record_1_0x9b: Return 0x2C bytes to advance past message 1/0x9B. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0x9b(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end medius_skip_record_1_0x9b */

/* localdecomp:start medius_dispatch_slot_53 */
/* medius_dispatch_slot_53: Pass reply for message 1/0x9C to callback 53 with its saved context.
 * Return 0x20 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_53(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[53]) {
        medius_reply_callbacks[53](reply, medius_reply_contexts[53]);
    }
    return 0x20;
}
/* localdecomp:end medius_dispatch_slot_53 */

/* localdecomp:start medius_skip_record_1_0x9d */
/* medius_skip_record_1_0x9d: Return 0x2C bytes to advance past message 1/0x9D. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0x9d(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end medius_skip_record_1_0x9d */

/* localdecomp:start medius_dispatch_slot_54 */
/* medius_dispatch_slot_54: Pass reply for message 1/0x9E to callback 54 with its saved context.
 * Return 0x20 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_54(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[54]) {
        medius_reply_callbacks[54](reply, medius_reply_contexts[54]);
    }
    return 0x20;
}
/* localdecomp:end medius_dispatch_slot_54 */

/* localdecomp:start medius_skip_record_1_0x9f */
/* medius_skip_record_1_0x9f: Return 0x2C bytes to advance past message 1/0x9F. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0x9f(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end medius_skip_record_1_0x9f */

/* localdecomp:start medius_dispatch_slot_55 */
/* medius_dispatch_slot_55: Pass reply for message 1/0xA0 to callback 55 with its saved context.
 * Return 0x44 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_55(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[55]) {
        medius_reply_callbacks[55](reply, medius_reply_contexts[55]);
    }
    return 0x44;
}
/* localdecomp:end medius_dispatch_slot_55 */

/* localdecomp:start medius_skip_record_1_0xa1 */
/* medius_skip_record_1_0xa1: Return 0x2C bytes to advance past message 1/0xA1. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0xa1(void *connection, s32 index, s32 client, void *reply) {
    return 0x2C;
}
/* localdecomp:end medius_skip_record_1_0xa1 */

/* localdecomp:start medius_dispatch_slot_56 */
/* medius_dispatch_slot_56: Pass reply for message 1/0xA2 to callback 56 with its saved context.
 * Return 0x24 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_56(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[56]) {
        medius_reply_callbacks[56](reply, medius_reply_contexts[56]);
    }
    return 0x24;
}
/* localdecomp:end medius_dispatch_slot_56 */

/* localdecomp:start medius_skip_locale_set_request */
/* medius_skip_locale_set_request: Return 0x30 bytes to advance past the locale set request
 * (1/0xA3). This handler ignores all arguments. */
s32 medius_skip_locale_set_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x30;
}
/* localdecomp:end medius_skip_locale_set_request */

/* localdecomp:start medius_dispatch_locale_set_answer */
/* medius_dispatch_locale_set_answer: Pass reply for the locale set answer (1/0xA4) to callback 57
 * with its saved context. Return 0x1C bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_locale_set_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[57]) {
        medius_reply_callbacks[57](reply, medius_reply_contexts[57]);
    }
    return 0x1C;
}
/* localdecomp:end medius_dispatch_locale_set_answer */

/* localdecomp:start medius_skip_record_1_0xc6 */
/* medius_skip_record_1_0xc6: Return 0x30 bytes to advance past message 1/0xC6. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0xc6(void *connection, s32 index, s32 client, void *reply) {
    return 0x30;
}
/* localdecomp:end medius_skip_record_1_0xc6 */

/* localdecomp:start medius_dispatch_slot_58 */
/* medius_dispatch_slot_58: Pass reply for message 1/0xC7 to callback 58 with its saved context.
 * Return 0x1C bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_58(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[58]) {
        medius_reply_callbacks[58](reply, medius_reply_contexts[58]);
    }
    return 0x1C;
}
/* localdecomp:end medius_dispatch_slot_58 */

/* localdecomp:start medius_skip_clan_ladder_request */
/* medius_skip_clan_ladder_request: Return 0x28 bytes to advance past the clan ladder request
 * (1/0xD2). This handler ignores all arguments. */
s32 medius_skip_clan_ladder_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x28;
}
/* localdecomp:end medius_skip_clan_ladder_request */

/* localdecomp:start medius_dispatch_clan_ladder_entry */
/* medius_dispatch_clan_ladder_entry: Pass reply for the clan ladder entry (1/0xD3) to callback
 * 100 with its saved context. Return 0x48 bytes consumed. connection, index and client are
 * unused. */
s32 medius_dispatch_clan_ladder_entry(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[100]) {
        medius_reply_callbacks[100](reply, medius_reply_contexts[100]);
    }
    return 0x48;
}
/* localdecomp:end medius_dispatch_clan_ladder_entry */

/* localdecomp:start medius_skip_record_1_0xd4 */
/* medius_skip_record_1_0xd4: Return 0x24 bytes to advance past message 1/0xD4. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0xd4(void *connection, s32 index, s32 client, void *reply) {
    return 0x24;
}
/* localdecomp:end medius_skip_record_1_0xd4 */

/* localdecomp:start medius_dispatch_slot_101 */
/* medius_dispatch_slot_101: Pass reply for message 1/0xD5 to callback 101 with its saved context.
 * Return 0x24 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_101(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[101]) {
        medius_reply_callbacks[101](reply, medius_reply_contexts[101]);
    }
    return 0x24;
}
/* localdecomp:end medius_dispatch_slot_101 */

/* localdecomp:start medius_skip_buddy_list_request */
/* medius_skip_buddy_list_request: Return 0x15 bytes to advance past the buddy list request
 * (1/0xD6). This handler ignores all arguments. */
s32 medius_skip_buddy_list_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x15;
}
/* localdecomp:end medius_skip_buddy_list_request */

/* localdecomp:start medius_dispatch_buddy_list_entry */
/* medius_dispatch_buddy_list_entry: Pass reply for the buddy list entry (1/0xD7) to callback 61
 * with its saved context. Return 0xD0 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_buddy_list_entry(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[61]) {
        medius_reply_callbacks[61](reply, medius_reply_contexts[61]);
    }
    return 0xD0;
}
/* localdecomp:end medius_dispatch_buddy_list_entry */

/* localdecomp:start medius_skip_record_1_0xd8 */
/* medius_skip_record_1_0xd8: Return 0x1C bytes to advance past message 1/0xD8. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0xd8(void *connection, s32 index, s32 client, void *reply) {
    return 0x1C;
}
/* localdecomp:end medius_skip_record_1_0xd8 */

/* localdecomp:start medius_dispatch_slot_62 */
/* medius_dispatch_slot_62: Pass reply for message 1/0xD9 to callback 62 with its saved context.
 * Return 0x20 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_62(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[62]) {
        medius_reply_callbacks[62](reply, medius_reply_contexts[62]);
    }
    return 0x20;
}
/* localdecomp:end medius_dispatch_slot_62 */

/* localdecomp:start medius_skip_channel_player_list_request */
/* medius_skip_channel_player_list_request: Return 0x1C bytes to advance past the channel player
 * list request (1/0xDC). This handler ignores all arguments. */
s32 medius_skip_channel_player_list_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x1C;
}
/* localdecomp:end medius_skip_channel_player_list_request */

/* localdecomp:start medius_dispatch_channel_player_entry */
/* medius_dispatch_channel_player_entry: Pass reply for the channel player entry (1/0xDD) to
 * callback 63 with its saved context. Return 0xD0 bytes consumed. connection, index and client
 * are unused. */
s32 medius_dispatch_channel_player_entry(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[63]) {
        medius_reply_callbacks[63](reply, medius_reply_contexts[63]);
    }
    return 0xD0;
}
/* localdecomp:end medius_dispatch_channel_player_entry */

/* localdecomp:start medius_skip_clan_member_list_request */
/* medius_skip_clan_member_list_request: Return 0x24 bytes to advance past the clan member list
 * request (1/0xDA). This handler ignores all arguments. */
s32 medius_skip_clan_member_list_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x24;
}
/* localdecomp:end medius_skip_clan_member_list_request */

/* localdecomp:start medius_dispatch_clan_member_entry */
/* medius_dispatch_clan_member_entry: Pass reply for the clan member entry (1/0xDB) to callback
 * 102 with its saved context. Return 0x1DC bytes consumed. connection, index and client are
 * unused. */
s32 medius_dispatch_clan_member_entry(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[102]) {
        medius_reply_callbacks[102](reply, medius_reply_contexts[102]);
    }
    return 0x1DC;
}
/* localdecomp:end medius_dispatch_clan_member_entry */

/* localdecomp:start medius_skip_game_list_request */
/* medius_skip_game_list_request: Return 0x1A bytes to advance past the game list request
 * (1/0xEA). This handler ignores all arguments. */
s32 medius_skip_game_list_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x1A;
}
/* localdecomp:end medius_skip_game_list_request */

/* localdecomp:start medius_dispatch_game_list_entry */
/* medius_dispatch_game_list_entry: Pass reply for the game list entry (1/0xEB) to callback 64
 * with its saved context. Return 0x190 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_game_list_entry(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[64]) {
        medius_reply_callbacks[64](reply, medius_reply_contexts[64]);
    }
    return 0x190;
}
/* localdecomp:end medius_dispatch_game_list_entry */

/* localdecomp:start medius_skip_record_1_0xec */
/* medius_skip_record_1_0xec: Return 0x1A bytes to advance past message 1/0xEC. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0xec(void *connection, s32 index, s32 client, void *reply) {
    return 0x1A;
}
/* localdecomp:end medius_skip_record_1_0xec */

/* localdecomp:start medius_skip_channel_list_request */
/* medius_skip_channel_list_request: Return 0x1A bytes to advance past the channel list request
 * (4/0x15). This handler ignores all arguments. */
s32 medius_skip_channel_list_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x1A;
}
/* localdecomp:end medius_skip_channel_list_request */

/* localdecomp:start medius_dispatch_channel_list_entry */
/* medius_dispatch_channel_list_entry: Pass reply for the channel list entry (1/0xED) to callback
 * 65 with its saved context. Return 0x80 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_channel_list_entry(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[65]) {
        medius_reply_callbacks[65](reply, medius_reply_contexts[65]);
    }
    return 0x80;
}
/* localdecomp:end medius_dispatch_channel_list_entry */

/* localdecomp:start medius_skip_record_1_0xef */
/* medius_skip_record_1_0xef: Return 0x28 bytes to advance past message 1/0xEF. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0xef(void *connection, s32 index, s32 client, void *reply) {
    return 0x28;
}
/* localdecomp:end medius_skip_record_1_0xef */

/* localdecomp:start medius_skip_ladder_page_request */
/* medius_skip_ladder_page_request: Return 0x28 bytes to advance past the ladder page request
 * (4/0x0F). This handler ignores all arguments. */
s32 medius_skip_ladder_page_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x28;
}
/* localdecomp:end medius_skip_ladder_page_request */

/* localdecomp:start medius_dispatch_ladder_page_entry */
/* medius_dispatch_ladder_page_entry: Pass reply for the ladder page entry (1/0xF0) to callback 66
 * with its saved context. Return 0x1D8 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_ladder_page_entry(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[66]) {
        medius_reply_callbacks[66](reply, medius_reply_contexts[66]);
    }
    return 0x1D8;
}
/* localdecomp:end medius_dispatch_ladder_page_entry */

/* localdecomp:start medius_skip_record_1_0xee */
/* medius_skip_record_1_0xee: Return 0xFD bytes to advance past message 1/0xEE. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0xee(void *connection, s32 index, s32 client, void *reply) {
    return 0xFD;
}
/* localdecomp:end medius_skip_record_1_0xee */

/* localdecomp:start medius_skip_record_1_0xce */
/* medius_skip_record_1_0xce: Return 0x58 bytes to advance past message 1/0xCE. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0xce(void *connection, s32 index, s32 client, void *reply) {
    return 0x58;
}
/* localdecomp:end medius_skip_record_1_0xce */

/* localdecomp:start medius_skip_ladder_stats_write_request */
/* medius_skip_ladder_stats_write_request: Return 0x1AC bytes to advance past the ladder stats
 * write request (4/0x0B). This handler ignores all arguments. */
s32 medius_skip_ladder_stats_write_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x1AC;
}
/* localdecomp:end medius_skip_ladder_stats_write_request */

/* localdecomp:start medius_dispatch_ladder_stats_write_answer */
/* medius_dispatch_ladder_stats_write_answer: Pass reply for the ladder stats write answer
 * (1/0xCF) to callback 68 with its saved context. Return 0x1C bytes consumed. connection, index
 * and client are unused. */
s32 medius_dispatch_ladder_stats_write_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[68]) {
        medius_reply_callbacks[68](reply, medius_reply_contexts[68]);
    }
    return 0x1C;
}
/* localdecomp:end medius_dispatch_ladder_stats_write_answer */

/* localdecomp:start medius_dispatch_ladder_stats_write_answer_4_0x0c */
/* medius_dispatch_ladder_stats_write_answer_4_0x0c: Pass reply for the ladder stats write answer
 * (4/0x0C) to callback 68 with its saved context. Return 0x1C bytes consumed. connection, index
 * and client are unused. */
s32 medius_dispatch_ladder_stats_write_answer_4_0x0c(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[68]) {
        medius_reply_callbacks[68](reply, medius_reply_contexts[68]);
    }
    return 0x1C;
}
/* localdecomp:end medius_dispatch_ladder_stats_write_answer_4_0x0c */

/* localdecomp:start medius_skip_record_1_0xd0 */
/* medius_skip_record_1_0xd0: Return 0x1C bytes to advance past message 1/0xD0. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0xd0(void *connection, s32 index, s32 client, void *reply) {
    return 0x1C;
}
/* localdecomp:end medius_skip_record_1_0xd0 */

/* localdecomp:start medius_skip_ladder_stats_read_request */
/* medius_skip_ladder_stats_read_request: Return 0x20 bytes to advance past the ladder stats read
 * request (4/0x0D). This handler ignores all arguments. */
s32 medius_skip_ladder_stats_read_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x20;
}
/* localdecomp:end medius_skip_ladder_stats_read_request */

/* localdecomp:start medius_dispatch_slot_69 */
/* medius_dispatch_slot_69: Pass reply for message 1/0xD1 to callback 69 with its saved context.
 * Return 0x58 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_69(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[69]) {
        medius_reply_callbacks[69](reply, medius_reply_contexts[69]);
    }
    return 0x58;
}
/* localdecomp:end medius_dispatch_slot_69 */

/* localdecomp:start medius_dispatch_ladder_stats_read_answer */
/* medius_dispatch_ladder_stats_read_answer: Pass reply for the ladder stats read answer (4/0x0E)
 * to callback 70 with its saved context. Return 0x1B0 bytes consumed. connection, index and
 * client are unused. */
s32 medius_dispatch_ladder_stats_read_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[70]) {
        medius_reply_callbacks[70](reply, medius_reply_contexts[70]);
    }
    return 0x1B0;
}
/* localdecomp:end medius_dispatch_ladder_stats_read_answer */

/* localdecomp:start medius_skip_ladder_position_request */
/* medius_skip_ladder_position_request: Return 0x24 bytes to advance past the ladder position
 * request (1/0xF1). This handler ignores all arguments. */
s32 medius_skip_ladder_position_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x24;
}
/* localdecomp:end medius_skip_ladder_position_request */

/* localdecomp:start medius_dispatch_ladder_position_answer */
/* medius_dispatch_ladder_position_answer: Pass reply for the ladder position answer (1/0xF2) to
 * callback 67 with its saved context. Return 0x24 bytes consumed. connection, index and client
 * are unused. */
s32 medius_dispatch_ladder_position_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[67]) {
        medius_reply_callbacks[67](reply, medius_reply_contexts[67]);
    }
    return 0x24;
}
/* localdecomp:end medius_dispatch_ladder_position_answer */

/* localdecomp:start medius_skip_file_create_request */
/* medius_skip_file_create_request: Return 0x1D8 bytes to advance past the file create request
 * (1/0xA5). This handler ignores all arguments. */
s32 medius_skip_file_create_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x1D8;
}
/* localdecomp:end medius_skip_file_create_request */

/* localdecomp:start medius_dispatch_file_create_answer */
/* medius_dispatch_file_create_answer: Pass reply for the file create answer (1/0xA6) to callback
 * 103 with its saved context. Return 0xC8 bytes consumed. connection, index and client are
 * unused. */
s32 medius_dispatch_file_create_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[103]) {
        medius_reply_callbacks[103](reply, medius_reply_contexts[103]);
    }
    return 0xC8;
}
/* localdecomp:end medius_dispatch_file_create_answer */

/* localdecomp:start medius_skip_file_upload_request */
/* medius_skip_file_upload_request: Return 0xCC bytes to advance past the file upload request
 * (1/0xA7). This handler ignores all arguments. */
s32 medius_skip_file_upload_request(void *connection, s32 index, s32 client, void *reply) {
    return 0xCC;
}
/* localdecomp:end medius_skip_file_upload_request */

/* localdecomp:start medius_skip_file_chunk */
/* medius_skip_file_chunk: Return 0x1FC bytes to advance past the file chunk (1/0xA8). This
 * handler ignores all arguments. */
s32 medius_skip_file_chunk(void *connection, s32 index, s32 client, void *reply) {
    return 0x1FC;
}
/* localdecomp:end medius_skip_file_chunk */

/* localdecomp:start medius_file_chunk_request */
/* A file chunk request gives the offset in the buffer saved at 0017FDC8,
 * two values, the status and the name. */
/* An enum has its own alias set in this compiler, so the status load is not
 * ordered against the s32 stores. */
typedef enum { VOICE_STATUS_OK } VoiceStatus_001819F8;

typedef struct {
    s32 offset;
    s32 chunkTag;
    s32 more;
    VoiceStatus_001819F8 status;
    char messageId[0x15];
} FileChunkRequest_1819F8;

/* The message given to the callback: up to 0x1D0 bytes of the buffer, then
 * the reply's values. */
typedef struct {
    u8 data[0x1D0];
    s32 offset;
    s32 length;
    s32 chunkTag;
    s32 more;
    s32 status;
    char messageId[0x15];
    u8 pad1F9[3];
} FileChunk_1819F8;

extern s32 medius_initialized;
extern s32 medius_upload_buffer;
extern s32 medius_upload_size;
extern void *func_0011D380(void *, const void *, u32);
extern s32 medius_send_lobby_message(s32, s32, s32, void *);

/* medius_file_chunk_request: Read the requested offset from data and stage up to 464 bytes from
 * the upload buffer. Notify slot 104 and send 1/0xA8. Return 40 bytes consumed. connection, index
 * and client are unused. */
s32 medius_file_chunk_request(void *connection, s32 index, s32 client, void *data) {
    FileChunkRequest_1819F8 *reply = data;
    FileChunk_1819F8 message;
    s32 length;

    message.offset = reply->offset;
    message.length = 0;
    message.chunkTag = reply->chunkTag;
    message.more = reply->more;
    message.status = reply->status;
    func_0011D380(message.messageId, reply->messageId, sizeof(message.messageId));
    if (message.more != 0) {
        length = medius_upload_size - message.offset;
        /* Leave space for the chunk metadata after the payload. */
        if (length > 0x1D0) {
            length = 0x1D0;
        }
        message.length = length;
        func_0011D380(message.data, (void *)(medius_upload_buffer + message.offset), length);
    }
    if (medius_initialized != 1) {
        message.status = -0x3C6;
    }
    if (medius_reply_callbacks[104]) {
        medius_reply_callbacks[104](&message, medius_reply_contexts[104]);
    }
    medius_send_lobby_message(1, 0xA8, sizeof(message), &message);
    return 0x28;
}
/* localdecomp:end medius_file_chunk_request */

/* localdecomp:start medius_skip_file_close_request */
/* medius_skip_file_close_request: Return 0xC4 bytes to advance past the file close request
 * (1/0xAA). This handler ignores all arguments. */
s32 medius_skip_file_close_request(void *connection, s32 index, s32 client, void *reply) {
    return 0xC4;
}
/* localdecomp:end medius_skip_file_close_request */

/* localdecomp:start medius_dispatch_file_close_answer */
/* medius_dispatch_file_close_answer: Pass reply for the file close answer (1/0xAB) to callback
 * 105 with its saved context. Return 0xC8 bytes consumed. connection, index and client are
 * unused. */
s32 medius_dispatch_file_close_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[105]) {
        medius_reply_callbacks[105](reply, medius_reply_contexts[105]);
    }
    return 0xC8;
}
/* localdecomp:end medius_dispatch_file_close_answer */

/* localdecomp:start medius_skip_file_download_request */
/* medius_skip_file_download_request: Return 0xC4 bytes to advance past the file download request
 * (1/0xAC). This handler ignores all arguments. */
s32 medius_skip_file_download_request(void *connection, s32 index, s32 client, void *reply) {
    return 0xC4;
}
/* localdecomp:end medius_skip_file_download_request */

/* localdecomp:start medius_dispatch_file_download_answer */
/* medius_dispatch_file_download_answer: Pass reply for the file download answer (1/0xAD) to
 * callback 106 with its saved context. Return 0x1FC bytes consumed. connection, index and client
 * are unused. */
s32 medius_dispatch_file_download_answer(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[106]) {
        medius_reply_callbacks[106](reply, medius_reply_contexts[106]);
    }
    return 0x1FC;
}
/* localdecomp:end medius_dispatch_file_download_answer */

/* localdecomp:start medius_skip_record_1_0xae */
/* medius_skip_record_1_0xae: Return 0xC4 bytes to advance past message 1/0xAE. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0xae(void *connection, s32 index, s32 client, void *reply) {
    return 0xC4;
}
/* localdecomp:end medius_skip_record_1_0xae */

/* localdecomp:start medius_dispatch_slot_107 */
/* medius_dispatch_slot_107: Pass reply for message 1/0xAF to callback 107 with its saved context.
 * Return 0x1FC bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_107(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[107]) {
        medius_reply_callbacks[107](reply, medius_reply_contexts[107]);
    }
    return 0x1FC;
}
/* localdecomp:end medius_dispatch_slot_107 */

/* localdecomp:start medius_skip_record_1_0xb0 */
/* medius_skip_record_1_0xb0: Return 0xC4 bytes to advance past message 1/0xB0. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0xb0(void *connection, s32 index, s32 client, void *reply) {
    return 0xC4;
}
/* localdecomp:end medius_skip_record_1_0xb0 */

/* localdecomp:start medius_dispatch_slot_108 */
/* medius_dispatch_slot_108: Pass reply for message 1/0xB1 to callback 108 with its saved context.
 * Return 0x1C bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_108(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[108]) {
        medius_reply_callbacks[108](reply, medius_reply_contexts[108]);
    }
    return 0x1C;
}
/* localdecomp:end medius_dispatch_slot_108 */

/* localdecomp:start medius_skip_record_1_0xb2 */
/* medius_skip_record_1_0xb2: Return 0xB0 bytes to advance past message 1/0xB2. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0xb2(void *connection, s32 index, s32 client, void *reply) {
    return 0xB0;
}
/* localdecomp:end medius_skip_record_1_0xb2 */

/* localdecomp:start medius_dispatch_slot_109 */
/* medius_dispatch_slot_109: Pass reply for message 1/0xB3 to callback 109 with its saved context.
 * Return 0xC8 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_109(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[109]) {
        medius_reply_callbacks[109](reply, medius_reply_contexts[109]);
    }
    return 0xC8;
}
/* localdecomp:end medius_dispatch_slot_109 */

/* localdecomp:start medius_skip_record_1_0xb4 */
/* medius_skip_record_1_0xb4: Return 0x1D8 bytes to advance past message 1/0xB4. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0xb4(void *connection, s32 index, s32 client, void *reply) {
    return 0x1D8;
}
/* localdecomp:end medius_skip_record_1_0xb4 */

/* localdecomp:start medius_dispatch_slot_110 */
/* medius_dispatch_slot_110: Pass reply for message 1/0xB5 to callback 110 with its saved context.
 * Return 0xC8 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_110(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[110]) {
        medius_reply_callbacks[110](reply, medius_reply_contexts[110]);
    }
    return 0xC8;
}
/* localdecomp:end medius_dispatch_slot_110 */

/* localdecomp:start medius_skip_record_1_0xb6 */
/* medius_skip_record_1_0xb6: Return 0xC4 bytes to advance past message 1/0xB6. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0xb6(void *connection, s32 index, s32 client, void *reply) {
    return 0xC4;
}
/* localdecomp:end medius_skip_record_1_0xb6 */

/* localdecomp:start medius_dispatch_slot_111 */
/* medius_dispatch_slot_111: Pass reply for message 1/0xB7 to callback 111 with its saved context.
 * Return 0x1DC bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_111(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[111]) {
        medius_reply_callbacks[111](reply, medius_reply_contexts[111]);
    }
    return 0x1DC;
}
/* localdecomp:end medius_dispatch_slot_111 */

/* localdecomp:start medius_skip_record_1_0xb8 */
/* medius_skip_record_1_0xb8: Return 0x1FC bytes to advance past message 1/0xB8. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0xb8(void *connection, s32 index, s32 client, void *reply) {
    return 0x1FC;
}
/* localdecomp:end medius_skip_record_1_0xb8 */

/* localdecomp:start medius_dispatch_slot_112 */
/* medius_dispatch_slot_112: Pass reply for message 1/0xB9 to callback 112 with its saved context.
 * Return 0xC8 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_112(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[112]) {
        medius_reply_callbacks[112](reply, medius_reply_contexts[112]);
    }
    return 0xC8;
}
/* localdecomp:end medius_dispatch_slot_112 */

/* localdecomp:start medius_skip_record_1_0xba */
/* medius_skip_record_1_0xba: Return 0x1FC bytes to advance past message 1/0xBA. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0xba(void *connection, s32 index, s32 client, void *reply) {
    return 0x1FC;
}
/* localdecomp:end medius_skip_record_1_0xba */

/* localdecomp:start medius_dispatch_slot_113 */
/* medius_dispatch_slot_113: Pass reply for message 1/0xBB to callback 113 with its saved context.
 * Return 0x200 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_113(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[113]) {
        medius_reply_callbacks[113](reply, medius_reply_contexts[113]);
    }
    return 0x200;
}
/* localdecomp:end medius_dispatch_slot_113 */

/* localdecomp:start medius_skip_record_1_0xbc */
/* medius_skip_record_1_0xbc: Return 0x14D bytes to advance past message 1/0xBC. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0xbc(void *connection, s32 index, s32 client, void *reply) {
    return 0x14D;
}
/* localdecomp:end medius_skip_record_1_0xbc */

/* localdecomp:start medius_dispatch_slot_114 */
/* medius_dispatch_slot_114: Pass reply for message 1/0xBD to callback 114 with its saved context.
 * Return 0x200 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_114(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[114]) {
        medius_reply_callbacks[114](reply, medius_reply_contexts[114]);
    }
    return 0x200;
}
/* localdecomp:end medius_dispatch_slot_114 */

/* localdecomp:start medius_skip_record_1_0xbe */
/* medius_skip_record_1_0xbe: Return 0xC4 bytes to advance past message 1/0xBE. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0xbe(void *connection, s32 index, s32 client, void *reply) {
    return 0xC4;
}
/* localdecomp:end medius_skip_record_1_0xbe */

/* localdecomp:start medius_dispatch_slot_115 */
/* medius_dispatch_slot_115: Pass reply for message 1/0xBF to callback 115 with its saved context.
 * Return 0x1C bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_115(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[115]) {
        medius_reply_callbacks[115](reply, medius_reply_contexts[115]);
    }
    return 0x1C;
}
/* localdecomp:end medius_dispatch_slot_115 */

/* localdecomp:start medius_skip_record_1_0xc8 */
/* medius_skip_record_1_0xc8: Return 0x24 bytes to advance past message 1/0xC8. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0xc8(void *connection, s32 index, s32 client, void *reply) {
    return 0x24;
}
/* localdecomp:end medius_skip_record_1_0xc8 */

/* localdecomp:start medius_dispatch_slot_59 */
extern s32 medius_received_fields;

/* medius_dispatch_slot_59: Mark field 2 complete on the last part. Pass data for message 1/0xC9
 * to callback 59 with its saved context. Return 0x120 bytes consumed. connection, index and
 * client are unused. */
s32 medius_dispatch_slot_59(void *connection, s32 index, s32 client, void *data) {
    u8 *reply = data;
    if ((s8)reply[0x11C] == 1) {
        medius_received_fields |= 2;
    }
    if (medius_reply_callbacks[59]) {
        medius_reply_callbacks[59](reply, medius_reply_contexts[59]);
    }
    return 0x120;
}
/* localdecomp:end medius_dispatch_slot_59 */

/* localdecomp:start medius_skip_record_1_0xca */
/* medius_skip_record_1_0xca: Return 0x230 bytes to advance past message 1/0xCA. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0xca(void *connection, s32 index, s32 client, void *reply) {
    return 0x230;
}
/* localdecomp:end medius_skip_record_1_0xca */

/* localdecomp:start medius_skip_record_4_0x03 */
/* medius_skip_record_4_0x03: Return 0x24 bytes to advance past message 4/0x03. This handler
 * ignores all arguments. */
s32 medius_skip_record_4_0x03(void *connection, s32 index, s32 client, void *reply) {
    return 0x24;
}
/* localdecomp:end medius_skip_record_4_0x03 */

/* localdecomp:start medius_skip_record_4_0x04 */
/* medius_skip_record_4_0x04: Return 0x338 bytes to advance past message 4/0x04. This handler
 * ignores all arguments. */
s32 medius_skip_record_4_0x04(void *connection, s32 index, s32 client, void *reply) {
    return 0x338;
}
/* localdecomp:end medius_skip_record_4_0x04 */

/* localdecomp:start medius_unpack_options */
typedef struct {
    char messageId[21];
    s32 status;
    u32 fields;
    s32 option4;
    u8 option8[128];
    u8 option16[128];
    s32 option16Value;
    u8 option32[256];
    s32 option64[3];
    u8 option128Header[8];
    u8 option128[128];
    u8 option256[128];
    s8 last;
} LobbyOptions;
extern void *func_0011D534(void *, s32, u32);
extern s32 medius_expected_fields;
extern s32 medius_received_fields;

/* medius_unpack_options: Decode the field mask and optional blocks in data for 4/0x11. Update
 * completion on the last part and notify slot 60. Return the actual bytes consumed. connection,
 * index and client are unused. */
s32 medius_unpack_options(void *connection, s32 index, s32 client, void *data) {
    LobbyOptions out;
    u8 *cursor = data;

    func_0011D534(&out, 0, sizeof(out));
    __builtin_memcpy(out.messageId, cursor, 21);
    cursor += 21;
    __builtin_memcpy(&out.status, cursor, 4);
    cursor += 4;
    __builtin_memcpy(&out.fields, cursor, 4);
    cursor += 4;
    /* Only fields selected by the mask occupy space on the wire. */
    if (out.fields & 4) {
        __builtin_memcpy(&out.option4, cursor, 4);
        cursor += 4;
    }
    if (out.fields & 8) {
        __builtin_memcpy(out.option8, cursor, 128);
        cursor += 128;
    }
    if (out.fields & 0x10) {
        __builtin_memcpy(out.option16, cursor, 128);
        cursor += 128;
        __builtin_memcpy(&out.option16Value, cursor, 4);
        cursor += 4;
    }
    if (out.fields & 0x20) {
        __builtin_memcpy(out.option32, cursor, 256);
        cursor += 256;
    }
    if (out.fields & 0x40) {
        __builtin_memcpy(&out.option64[0], cursor, 4);
        cursor += 4;
        __builtin_memcpy(&out.option64[1], cursor, 4);
        cursor += 4;
        __builtin_memcpy(&out.option64[2], cursor, 4);
        cursor += 4;
    }
    if (out.fields & 0x80) {
        __builtin_memcpy(out.option128Header, cursor, 8);
        cursor += 8;
        __builtin_memcpy(out.option128, cursor, 128);
        cursor += 128;
    }
    if (out.fields & 0x100) {
        __builtin_memcpy(out.option256, cursor, 128);
        cursor += 128;
    }
    __builtin_memcpy(&out.last, cursor, 1);
    cursor++;
    if (out.last == 1) {
        if ((u32)out.status < 2) {
            medius_received_fields |= out.fields;
        } else {
            medius_received_fields = medius_expected_fields;
        }
    }
    if (medius_reply_callbacks[60]) {
        medius_reply_callbacks[60](&out, medius_reply_contexts[60]);
    }
    return cursor - (u8 *)data;
}
/* localdecomp:end medius_unpack_options */

/* The lobby dispatcher gives each reply to the registered callback
 * with its context. The return value advances to the next record. */
extern LobbyCallback medius_reply_callbacks[124];
extern void *medius_reply_contexts[124];

/* localdecomp:start medius_skip_record_4_0x01 */
/* medius_skip_record_4_0x01: Return 0x15 bytes to advance past message 4/0x01. This handler
 * ignores all arguments. */
s32 medius_skip_record_4_0x01(void *connection, s32 index, s32 client, void *reply) {
    return 0x15;
}
/* localdecomp:end medius_skip_record_4_0x01 */

/* localdecomp:start medius_dispatch_slot_116 */
/* medius_dispatch_slot_116: Pass reply for message 4/0x02 to callback 116 with its saved context.
 * Return 0x18 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_116(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[116]) {
        medius_reply_callbacks[116](reply, medius_reply_contexts[116]);
    }
    return 0x18;
}
/* localdecomp:end medius_dispatch_slot_116 */

/* localdecomp:start medius_skip_record_1_0xf5 */
/* medius_skip_record_1_0xf5: Return 0x98 bytes to advance past message 1/0xF5. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0xf5(void *connection, s32 index, s32 client, void *reply) {
    return 0x98;
}
/* localdecomp:end medius_skip_record_1_0xf5 */

/* localdecomp:start medius_dispatch_slot_117 */
/* medius_dispatch_slot_117: Pass reply for message 1/0xF6 to callback 117 with its saved context.
 * Return 0x20 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_117(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[117]) {
        medius_reply_callbacks[117](reply, medius_reply_contexts[117]);
    }
    return 0x20;
}
/* localdecomp:end medius_dispatch_slot_117 */

/* localdecomp:start medius_skip_record_1_0xf7 */
/* medius_skip_record_1_0xf7: Return 0x1C8 bytes to advance past message 1/0xF7. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0xf7(void *connection, s32 index, s32 client, void *reply) {
    return 0x1C8;
}
/* localdecomp:end medius_skip_record_1_0xf7 */

/* localdecomp:start medius_dispatch_slot_118 */
/* medius_dispatch_slot_118: Pass reply for message 1/0xF8 to callback 118 with its saved context.
 * Return 0x20 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_118(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[118]) {
        medius_reply_callbacks[118](reply, medius_reply_contexts[118]);
    }
    return 0x20;
}
/* localdecomp:end medius_dispatch_slot_118 */

/* localdecomp:start medius_skip_record_1_0xf9 */
/* medius_skip_record_1_0xf9: Return 0x20 bytes to advance past message 1/0xF9. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0xf9(void *connection, s32 index, s32 client, void *reply) {
    return 0x20;
}
/* localdecomp:end medius_skip_record_1_0xf9 */

/* localdecomp:start medius_dispatch_slot_119 */
/* medius_dispatch_slot_119: Pass reply for message 1/0xFA to callback 119 with its saved context.
 * Return 0x1C bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_119(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[119]) {
        medius_reply_callbacks[119](reply, medius_reply_contexts[119]);
    }
    return 0x1C;
}
/* localdecomp:end medius_dispatch_slot_119 */

/* localdecomp:start medius_skip_record_1_0xfb */
/* medius_skip_record_1_0xfb: Return 0x20 bytes to advance past message 1/0xFB. This handler
 * ignores all arguments. */
s32 medius_skip_record_1_0xfb(void *connection, s32 index, s32 client, void *reply) {
    return 0x20;
}
/* localdecomp:end medius_skip_record_1_0xfb */

/* localdecomp:start medius_dispatch_slot_120 */
/* medius_dispatch_slot_120: Pass reply for message 1/0xFC to callback 120 with its saved context.
 * Return 0x1C bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_120(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[120]) {
        medius_reply_callbacks[120](reply, medius_reply_contexts[120]);
    }
    return 0x1C;
}
/* localdecomp:end medius_dispatch_slot_120 */

/* localdecomp:start medius_dispatch_slot_121 */
/* medius_dispatch_slot_121: Pass reply for message 4/0x10 to callback 121 with its saved context.
 * Return 0x10 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_121(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[121]) {
        medius_reply_callbacks[121](reply, medius_reply_contexts[121]);
    }
    return 0x10;
}
/* localdecomp:end medius_dispatch_slot_121 */

/* localdecomp:start medius_skip_record_4_0x08 */
/* medius_skip_record_4_0x08: Return 0x15 bytes to advance past message 4/0x08. This handler
 * ignores all arguments. */
s32 medius_skip_record_4_0x08(void *connection, s32 index, s32 client, void *reply) {
    return 0x15;
}
/* localdecomp:end medius_skip_record_4_0x08 */

/* localdecomp:start medius_dispatch_slot_71 */
/* medius_dispatch_slot_71: Pass reply for message 4/0x09 to callback 71 with its saved context.
 * Return 0x48 bytes consumed. connection, index and client are unused. */
s32 medius_dispatch_slot_71(void *connection, s32 index, s32 client, void *reply) {
    if (medius_reply_callbacks[71]) {
        medius_reply_callbacks[71](reply, medius_reply_contexts[71]);
    }
    return 0x48;
}
/* localdecomp:end medius_dispatch_slot_71 */

/* localdecomp:start medius_skip_channel_filter_set_request */
/* medius_skip_channel_filter_set_request: Return 0x30 bytes to advance past the channel filter
 * set request (4/0x12). This handler ignores all arguments. */
s32 medius_skip_channel_filter_set_request(void *connection, s32 index, s32 client, void *reply) {
    return 0x30;
}
/* localdecomp:end medius_skip_channel_filter_set_request */

/* localdecomp:start medius_channel_filter_reply */
typedef struct {
    u8 pad00[0x10];
    s32 active;
    s32 filterOptions;
    s32 pending;
} LobbyState;
extern LobbyState medius_channel_filter;
extern s16 medius_restore_channel_filter;

/* medius_channel_filter_reply: Remember an accepted filter from data. Suppress the callback on
 * replay and otherwise notify slot 72. Return 52 bytes consumed. connection, index and client are
 * unused. */
s32 medius_channel_filter_reply(void *connection, s32 index, s32 client, void *data) {
    u8 *reply = data;
    if (*(s32 *)(reply + 0x18) == 0 && medius_channel_filter.active) {
        medius_restore_channel_filter = 1;
    }
    if (medius_channel_filter.pending == 1) {
        medius_channel_filter.pending = 0;
    } else if (medius_reply_callbacks[72]) {
        medius_reply_callbacks[72](reply, medius_reply_contexts[72]);
    }
    return 0x34;
}
/* localdecomp:end medius_channel_filter_reply */

/* localdecomp:start medius_skip_record_4_0x18 */
/* medius_skip_record_4_0x18: Return 0xDD bytes to advance past message 4/0x18. This handler
 * ignores all arguments. */
s32 medius_skip_record_4_0x18(void *connection, s32 index, s32 client, void *reply) {
    return 0xDD;
}
/* localdecomp:end medius_skip_record_4_0x18 */

/* localdecomp:start medius_dispatch_slot_122 */
extern s32 medius_slot_122_status;

/* medius_dispatch_slot_122: Clear the status flag on error -950. Pass data for message 4/0x19 to
 * callback 122 with its saved context. Return 0x1C bytes consumed. connection, index and client
 * are unused. */
s32 medius_dispatch_slot_122(void *connection, s32 index, s32 client, void *data) {
    u8 *reply = data;
    if (*(s32 *)(reply + 0x18) == -950) {
        medius_slot_122_status = 0;
    }
    if (medius_reply_callbacks[122]) {
        medius_reply_callbacks[122](reply, medius_reply_contexts[122]);
    }
    return 0x1C;
}
/* localdecomp:end medius_dispatch_slot_122 */
