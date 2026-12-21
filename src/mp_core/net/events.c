#include "structs/mp_dme.h"
#include "structs/mp_net.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void net_keep_alive_reply(void *, void *);
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad0[0x85D];
    u8 ready;
    u8 pad85E[2];
    IncomingMessage message;
    u8 buffer[1024];
} MessageSession;

extern MessageSession mp_network_state;
extern void *func_0011D380(void *, const void *, u32);

/* localdecomp:start net_save_incoming_message */
/* net_save_incoming_message: Copy message and up to 1024 payload bytes to the network state for
 * later processing. Redirect the stored data pointer and mark the message ready. */
void net_save_incoming_message(IncomingMessage *message)
{
    s32 copySize = message->size > 0x400 ? 0x400 : message->size;

    IncomingMessage *savedMessage = &mp_network_state.message;
    *savedMessage = *message;
    func_0011D380(savedMessage + 1, message->data, copySize);
    mp_network_state.message.data = savedMessage + 1;
    mp_network_state.ready = 1;
    /* Always terminate the last byte of the local buffer. */
    mp_network_state.buffer[0x3FF] = 0;
}
/* localdecomp:end net_save_incoming_message */

extern MpNetworkState mp_network_state_00197638;

/* Callbacks installed by the multiplayer menu. */
typedef void (*MenuCallback)(void *reply, void *context);
extern MenuCallback net_menu_callbacks[84];

/* localdecomp:start net_keep_alive_reply */
extern u8 net_keep_alive_pending;

/* net_keep_alive_reply: Clear the outstanding keep-alive and refresh the last host time. The
 * reply and context are ignored. */
void net_keep_alive_reply(void *reply, void *context) {
    net_keep_alive_pending = 0;
    mp_network_state_00197638.lastHost = mp_network_state_00197638.time;
}
/* localdecomp:end net_keep_alive_reply */

/* localdecomp:start net_forward_account_id */
/* net_forward_account_id: Pass the account id reply to menu slot 7 (func_L39_006D9E10) when
 * installed. Replace context with null. */
void net_forward_account_id(void *reply, void *context) {
    if (net_menu_callbacks[7]) {
        net_menu_callbacks[7](reply, 0);
    }
}
/* localdecomp:end net_forward_account_id */

/* localdecomp:start net_forward_login */
/* net_forward_login: Pass the login reply to menu slot 8 (func_L39_006CD2C8) when installed.
 * Replace context with null. */
void net_forward_login(void *reply, void *context) {
    if (net_menu_callbacks[8]) {
        net_menu_callbacks[8](reply, 0);
    }
}
/* localdecomp:end net_forward_login */

/* localdecomp:start net_forward_logout */
/* net_forward_logout: Pass the logout reply to menu slot 9 (func_L39_006CD488) when installed.
 * Replace context with null. */
void net_forward_logout(void *reply, void *context) {
    if (net_menu_callbacks[9]) {
        net_menu_callbacks[9](reply, 0);
    }
}
/* localdecomp:end net_forward_logout */

/* localdecomp:start net_forward_buddy_add */
/* net_forward_buddy_add: Pass the buddy add reply to menu slot 10 (func_L39_006CDD90) when
 * installed. Replace context with null. */
void net_forward_buddy_add(void *reply, void *context) {
    if (net_menu_callbacks[10]) {
        net_menu_callbacks[10](reply, 0);
    }
}
/* localdecomp:end net_forward_buddy_add */

/* localdecomp:start net_forward_buddy_list */
/* net_forward_buddy_list: Pass the buddy list reply to menu slot 11 (func_L39_006CD808) when
 * installed. Replace context with null. */
void net_forward_buddy_list(void *reply, void *context) {
    if (net_menu_callbacks[11]) {
        net_menu_callbacks[11](reply, 0);
    }
}
/* localdecomp:end net_forward_buddy_list */

/* localdecomp:start net_forward_buddy_remove */
/* net_forward_buddy_remove: Pass the buddy remove reply to menu slot 12 (func_L39_006CDF18) when
 * installed. Replace context with null. */
void net_forward_buddy_remove(void *reply, void *context) {
    if (net_menu_callbacks[12]) {
        net_menu_callbacks[12](reply, 0);
    }
}
/* localdecomp:end net_forward_buddy_remove */

/* localdecomp:start net_forward_clan_by_name */
/* net_forward_clan_by_name: Pass the clan by name reply to menu slot 14 (func_L39_006D30F8) when
 * installed. Replace context with null. */
void net_forward_clan_by_name(void *reply, void *context) {
    if (net_menu_callbacks[14]) {
        net_menu_callbacks[14](reply, 0);
    }
}
/* localdecomp:end net_forward_clan_by_name */

/* localdecomp:start net_forward_clan_by_id */
/* net_forward_clan_by_id: Pass the clan by id reply to menu slot 15 (func_L39_006D3318) when
 * installed. Replace context with null. */
void net_forward_clan_by_id(void *reply, void *context) {
    if (net_menu_callbacks[15]) {
        net_menu_callbacks[15](reply, 0);
    }
}
/* localdecomp:end net_forward_clan_by_id */

/* localdecomp:start net_forward_clan_create */
/* net_forward_clan_create: Pass the clan create reply to menu slot 16 (func_L39_006CF080) when
 * installed. Replace context with null. */
void net_forward_clan_create(void *reply, void *context) {
    if (net_menu_callbacks[16]) {
        net_menu_callbacks[16](reply, 0);
    }
}
/* localdecomp:end net_forward_clan_create */

/* localdecomp:start net_forward_clan_disband */
/* net_forward_clan_disband: Pass the clan disband reply to menu slot 17 (func_L39_006CF218) when
 * installed. Replace context with null. */
void net_forward_clan_disband(void *reply, void *context) {
    if (net_menu_callbacks[17]) {
        net_menu_callbacks[17](reply, 0);
    }
}
/* localdecomp:end net_forward_clan_disband */

/* localdecomp:start net_forward_clan_leader_transfer */
/* net_forward_clan_leader_transfer: Pass the clan leader transfer reply to menu slot 18
 * (func_L39_006CF3C8) when installed. Replace context with null. */
void net_forward_clan_leader_transfer(void *reply, void *context) {
    if (net_menu_callbacks[18]) {
        net_menu_callbacks[18](reply, 0);
    }
}
/* localdecomp:end net_forward_clan_leader_transfer */

/* localdecomp:start net_forward_clan_all_messages */
/* net_forward_clan_all_messages: Pass the clan all messages reply to menu slot 19
 * (func_L39_006D0F08) when installed. Replace context with null. */
void net_forward_clan_all_messages(void *reply, void *context) {
    if (net_menu_callbacks[19]) {
        net_menu_callbacks[19](reply, 0);
    }
}
/* localdecomp:end net_forward_clan_all_messages */

/* localdecomp:start net_forward_my_clan */
/* net_forward_my_clan: Pass the my clan reply to menu slot 22 (func_L39_006CED88) when installed.
 * Replace context with null. */
void net_forward_my_clan(void *reply, void *context) {
    if (net_menu_callbacks[22]) {
        net_menu_callbacks[22](reply, 0);
    }
}
/* localdecomp:end net_forward_my_clan */

/* localdecomp:start net_forward_clan_challenge_list */
/* net_forward_clan_challenge_list: Pass the clan challenge list reply to menu slot 20
 * (func_L39_006D25E0) when installed. Replace context with null. */
void net_forward_clan_challenge_list(void *reply, void *context) {
    if (net_menu_callbacks[20]) {
        net_menu_callbacks[20](reply, 0);
    }
}
/* localdecomp:end net_forward_clan_challenge_list */

/* localdecomp:start net_forward_clan_challenge_history */
/* net_forward_clan_challenge_history: Pass the clan challenge history reply to menu slot 21
 * (func_L39_006D2AC0) when installed. Replace context with null. */
void net_forward_clan_challenge_history(void *reply, void *context) {
    if (net_menu_callbacks[21]) {
        net_menu_callbacks[21](reply, 0);
    }
}
/* localdecomp:end net_forward_clan_challenge_history */

/* localdecomp:start net_forward_clan_invitation_list */
/* net_forward_clan_invitation_list: Pass the clan invitation list reply to menu slot 23
 * (func_L39_006D1BF8) when installed. Replace context with null. */
void net_forward_clan_invitation_list(void *reply, void *context) {
    if (net_menu_callbacks[23]) {
        net_menu_callbacks[23](reply, 0);
    }
}
/* localdecomp:end net_forward_clan_invitation_list */

/* localdecomp:start net_forward_clan_member_list */
/* net_forward_clan_member_list: Pass the clan member list reply to menu slot 24
 * (func_L39_006D0990) when installed. Replace context with null. */
void net_forward_clan_member_list(void *reply, void *context) {
    if (net_menu_callbacks[24]) {
        net_menu_callbacks[24](reply, 0);
    }
}
/* localdecomp:end net_forward_clan_member_list */

/* localdecomp:start net_forward_clan_message_list */
/* net_forward_clan_message_list: Pass the clan message list reply to menu slot 25
 * (func_L39_006D12C8) when installed. Replace context with null. */
void net_forward_clan_message_list(void *reply, void *context) {
    if (net_menu_callbacks[25]) {
        net_menu_callbacks[25](reply, 0);
    }
}
/* localdecomp:end net_forward_clan_message_list */

/* localdecomp:start net_forward_clan_invitations_sent */
/* net_forward_clan_invitations_sent: Pass the clan invitations sent reply to menu slot 26
 * (func_L39_006D1710) when installed. Replace context with null. */
void net_forward_clan_invitations_sent(void *reply, void *context) {
    if (net_menu_callbacks[26]) {
        net_menu_callbacks[26](reply, 0);
    }
}
/* localdecomp:end net_forward_clan_invitations_sent */

/* localdecomp:start net_forward_clan_ladder */
/* net_forward_clan_ladder: Pass the clan ladder reply to menu slot 27 (func_L39_006D20E8) when
 * installed. Replace context with null. */
void net_forward_clan_ladder(void *reply, void *context) {
    if (net_menu_callbacks[27]) {
        net_menu_callbacks[27](reply, 0);
    }
}
/* localdecomp:end net_forward_clan_ladder */

/* localdecomp:start net_forward_clan_invite */
/* net_forward_clan_invite: Pass the clan invite reply to menu slot 28 (func_L39_006D0058) when
 * installed. Replace context with null. */
void net_forward_clan_invite(void *reply, void *context) {
    if (net_menu_callbacks[28]) {
        net_menu_callbacks[28](reply, 0);
    }
}
/* localdecomp:end net_forward_clan_invite */

/* localdecomp:start net_forward_clan_invitation_reply */
/* net_forward_clan_invitation_reply: Pass the clan invitation reply reply to menu slot 29
 * (func_L39_006D0550) when installed. Replace context with null. */
void net_forward_clan_invitation_reply(void *reply, void *context) {
    if (net_menu_callbacks[29]) {
        net_menu_callbacks[29](reply, 0);
    }
}
/* localdecomp:end net_forward_clan_invitation_reply */

/* localdecomp:start net_forward_clan_invitation_revoke */
/* net_forward_clan_invitation_revoke: Pass the clan invitation revoke reply to menu slot 30
 * (func_L39_006D0208) when installed. Replace context with null. */
void net_forward_clan_invitation_revoke(void *reply, void *context) {
    if (net_menu_callbacks[30]) {
        net_menu_callbacks[30](reply, 0);
    }
}
/* localdecomp:end net_forward_clan_invitation_revoke */

/* localdecomp:start net_forward_clan_member_remove */
/* net_forward_clan_member_remove: Pass the clan member remove reply to menu slot 32
 * (func_L39_006D0398) when installed. Replace context with null. */
void net_forward_clan_member_remove(void *reply, void *context) {
    if (net_menu_callbacks[32]) {
        net_menu_callbacks[32](reply, 0);
    }
}
/* localdecomp:end net_forward_clan_member_remove */

/* localdecomp:start net_forward_clan_message_post */
/* net_forward_clan_message_post: Pass the clan message post reply to menu slot 33
 * (func_L39_006CF588) when installed. Replace context with null. */
void net_forward_clan_message_post(void *reply, void *context) {
    if (net_menu_callbacks[33]) {
        net_menu_callbacks[33](reply, 0);
    }
}
/* localdecomp:end net_forward_clan_message_post */

/* localdecomp:start net_forward_clan_challenge */
/* net_forward_clan_challenge: Pass the clan challenge reply to menu slot 34 (func_L39_006CFAD0)
 * when installed. Replace context with null. */
void net_forward_clan_challenge(void *reply, void *context) {
    if (net_menu_callbacks[34]) {
        net_menu_callbacks[34](reply, 0);
    }
}
/* localdecomp:end net_forward_clan_challenge */

/* localdecomp:start net_forward_clan_challenge_revoke */
/* net_forward_clan_challenge_revoke: Pass the clan challenge revoke reply to menu slot 35
 * (func_L39_006CFE68) when installed. Replace context with null. */
void net_forward_clan_challenge_revoke(void *reply, void *context) {
    if (net_menu_callbacks[35]) {
        net_menu_callbacks[35](reply, 0);
    }
}
/* localdecomp:end net_forward_clan_challenge_revoke */

/* localdecomp:start net_forward_clan_challenge_reply */
/* net_forward_clan_challenge_reply: Pass the clan challenge reply reply to menu slot 36
 * (func_L39_006CFCB0) when installed. Replace context with null. */
void net_forward_clan_challenge_reply(void *reply, void *context) {
    if (net_menu_callbacks[36]) {
        net_menu_callbacks[36](reply, 0);
    }
}
/* localdecomp:end net_forward_clan_challenge_reply */

/* localdecomp:start net_forward_clan_message_edit */
/* net_forward_clan_message_edit: Pass the clan message edit reply to menu slot 38
 * (func_L39_006CF750) when installed. Replace context with null. */
void net_forward_clan_message_edit(void *reply, void *context) {
    if (net_menu_callbacks[38]) {
        net_menu_callbacks[38](reply, 0);
    }
}
/* localdecomp:end net_forward_clan_message_edit */

/* localdecomp:start net_forward_clan_message_delete */
/* net_forward_clan_message_delete: Pass the clan message delete reply to menu slot 39
 * (func_L39_006CF900) when installed. Replace context with null. */
void net_forward_clan_message_delete(void *reply, void *context) {
    if (net_menu_callbacks[39]) {
        net_menu_callbacks[39](reply, 0);
    }
}
/* localdecomp:end net_forward_clan_message_delete */

/* localdecomp:start net_forward_game_info_41 */
/* net_forward_game_info_41: Pass the game info reply to menu slot 41 (func_L39_006D44F0) when
 * installed. Replace context with null. */
void net_forward_game_info_41(void *reply, void *context) {
    if (net_menu_callbacks[41]) {
        net_menu_callbacks[41](reply, 0);
    }
}
/* localdecomp:end net_forward_game_info_41 */

/* localdecomp:start net_forward_game_player_list_42 */
/* net_forward_game_player_list_42: Pass the game player list reply to menu slot 42
 * (func_L39_006D4A68) when installed. Replace context with null. */
void net_forward_game_player_list_42(void *reply, void *context) {
    if (net_menu_callbacks[42]) {
        net_menu_callbacks[42](reply, 0);
    }
}
/* localdecomp:end net_forward_game_player_list_42 */

/* localdecomp:start net_forward_game_join */
/* net_forward_game_join: Pass the game join reply to menu slot 43 (func_L39_006D3950) when
 * installed. Replace context with null. */
void net_forward_game_join(void *reply, void *context) {
    if (net_menu_callbacks[43]) {
        net_menu_callbacks[43](reply, 0);
    }
}
/* localdecomp:end net_forward_game_join */

/* localdecomp:start net_forward_game_list_filter_remove */
/* net_forward_game_list_filter_remove: Pass the game list filter remove reply to menu slot 44
 * (func_L39_006D55C0) when installed. Replace context with null. */
void net_forward_game_list_filter_remove(void *reply, void *context) {
    if (net_menu_callbacks[44]) {
        net_menu_callbacks[44](reply, 0);
    }
}
/* localdecomp:end net_forward_game_list_filter_remove */

/* localdecomp:start net_forward_game_list */
/* net_forward_game_list: Pass the game list reply to menu slot 45 (func_L39_006D55E0) when
 * installed. Replace context with null. */
void net_forward_game_list(void *reply, void *context) {
    if (net_menu_callbacks[45]) {
        net_menu_callbacks[45](reply, 0);
    }
}
/* localdecomp:end net_forward_game_list */

/* localdecomp:start net_forward_game_list_filter_add */
/* net_forward_game_list_filter_add: Pass the game list filter add reply to menu slot 46
 * (func_L39_006D5440) when installed. Replace context with null. */
void net_forward_game_list_filter_add(void *reply, void *context) {
    if (net_menu_callbacks[46]) {
        net_menu_callbacks[46](reply, 0);
    }
}
/* localdecomp:end net_forward_game_list_filter_add */

/* localdecomp:start net_forward_game_info_47 */
/* net_forward_game_info_47: Pass the game info reply to menu slot 47 (func_L39_006D4278) when
 * installed. Replace context with null. */
void net_forward_game_info_47(void *reply, void *context) {
    if (net_menu_callbacks[47]) {
        net_menu_callbacks[47](reply, 0);
    }
}
/* localdecomp:end net_forward_game_info_47 */

/* localdecomp:start net_forward_game_player_list_48 */
/* net_forward_game_player_list_48: Pass the game player list reply to menu slot 48
 * (func_L39_006D4688) when installed. Replace context with null. */
void net_forward_game_player_list_48(void *reply, void *context) {
    if (net_menu_callbacks[48]) {
        net_menu_callbacks[48](reply, 0);
    }
}
/* localdecomp:end net_forward_game_player_list_48 */

/* localdecomp:start net_forward_ignore_add */
/* net_forward_ignore_add: Pass the ignore add reply to menu slot 49 (func_L39_006D6378) when
 * installed. Replace context with null. */
void net_forward_ignore_add(void *reply, void *context) {
    if (net_menu_callbacks[49]) {
        net_menu_callbacks[49](reply, 0);
    }
}
/* localdecomp:end net_forward_ignore_add */

/* localdecomp:start net_forward_ignore_list */
/* net_forward_ignore_list: Pass the ignore list reply to menu slot 50 (func_L39_006D5DF8) when
 * installed. Replace context with null. */
void net_forward_ignore_list(void *reply, void *context) {
    if (net_menu_callbacks[50]) {
        net_menu_callbacks[50](reply, 0);
    }
}
/* localdecomp:end net_forward_ignore_list */

/* localdecomp:start net_forward_ignore_remove */
/* net_forward_ignore_remove: Pass the ignore remove reply to menu slot 51 (func_L39_006D6500)
 * when installed. Replace context with null. */
void net_forward_ignore_remove(void *reply, void *context) {
    if (net_menu_callbacks[51]) {
        net_menu_callbacks[51](reply, 0);
    }
}
/* localdecomp:end net_forward_ignore_remove */

/* localdecomp:start net_forward_ladder_page */
/* net_forward_ladder_page: Pass the ladder page reply to menu slot 52 (func_L39_006D68C0) when
 * installed. Replace context with null. */
void net_forward_ladder_page(void *reply, void *context) {
    if (net_menu_callbacks[52]) {
        net_menu_callbacks[52](reply, 0);
    }
}
/* localdecomp:end net_forward_ladder_page */

/* localdecomp:start net_forward_city_list */
/* net_forward_city_list: Pass the city list reply to menu slot 53 (func_L39_006D7138) when
 * installed. Replace context with null. */
void net_forward_city_list(void *reply, void *context) {
    if (net_menu_callbacks[53]) {
        net_menu_callbacks[53](reply, 0);
    }
}
/* localdecomp:end net_forward_city_list */

/* localdecomp:start net_forward_account_info */
/* net_forward_account_info: Pass the account info reply to menu slot 56 (func_L39_006D9808) when
 * installed. Replace context with null. */
void net_forward_account_info(void *reply, void *context) {
    if (net_menu_callbacks[56]) {
        net_menu_callbacks[56](reply, 0);
    }
}
/* localdecomp:end net_forward_account_info */

/* localdecomp:start net_forward_player_find */
/* net_forward_player_find: Pass the player find reply to menu slot 57 (func_L39_006D9BC0) when
 * installed. Replace context with null. */
void net_forward_player_find(void *reply, void *context) {
    if (net_menu_callbacks[57]) {
        net_menu_callbacks[57](reply, 0);
    }
}
/* localdecomp:end net_forward_player_find */

/* localdecomp:start net_forward_channel_filter_58 */
/* net_forward_channel_filter_58: Pass the channel filter reply to menu slot 58
 * (func_L39_006DB730) when installed. Replace context with null. */
void net_forward_channel_filter_58(void *reply, void *context) {
    if (net_menu_callbacks[58]) {
        net_menu_callbacks[58](reply, 0);
    }
}
/* localdecomp:end net_forward_channel_filter_58 */

/* localdecomp:start net_forward_channel_create */
/* net_forward_channel_create: Pass the channel create reply to menu slot 59 (func_L39_006DA628)
 * when installed. Replace context with null. */
void net_forward_channel_create(void *reply, void *context) {
    if (net_menu_callbacks[59]) {
        net_menu_callbacks[59](reply, 0);
    }
}
/* localdecomp:end net_forward_channel_create */

/* localdecomp:start net_forward_channel_info */
/* net_forward_channel_info: Pass the channel info reply to menu slot 60 (func_L39_006DB890) when
 * installed. Replace context with null. */
void net_forward_channel_info(void *reply, void *context) {
    if (net_menu_callbacks[60]) {
        net_menu_callbacks[60](reply, 0);
    }
}
/* localdecomp:end net_forward_channel_info */

/* localdecomp:start net_forward_channel_join */
/* net_forward_channel_join: Pass the channel join reply to menu slot 61 (func_L39_006DA878) when
 * installed. Replace context with null. */
void net_forward_channel_join(void *reply, void *context) {
    if (net_menu_callbacks[61]) {
        net_menu_callbacks[61](reply, 0);
    }
}
/* localdecomp:end net_forward_channel_join */

/* localdecomp:start net_forward_channel_player_list */
/* net_forward_channel_player_list: Pass the channel player list reply to menu slot 62
 * (func_L39_006DABF0) when installed. Replace context with null. */
void net_forward_channel_player_list(void *reply, void *context) {
    if (net_menu_callbacks[62]) {
        net_menu_callbacks[62](reply, 0);
    }
}
/* localdecomp:end net_forward_channel_player_list */

/* localdecomp:start net_forward_channel_list */
/* net_forward_channel_list: Pass the channel list reply to menu slot 63 (func_L39_006DB098) when
 * installed. Replace context with null. */
void net_forward_channel_list(void *reply, void *context) {
    if (net_menu_callbacks[63]) {
        net_menu_callbacks[63](reply, 0);
    }
}
/* localdecomp:end net_forward_channel_list */

/* localdecomp:start net_forward_channel_filter_64 */
/* net_forward_channel_filter_64: Pass the channel filter reply to menu slot 64
 * (func_L39_006DB5B0) when installed. Replace context with null. */
void net_forward_channel_filter_64(void *reply, void *context) {
    if (net_menu_callbacks[64]) {
        net_menu_callbacks[64](reply, 0);
    }
}
/* localdecomp:end net_forward_channel_filter_64 */

/* localdecomp:start net_forward_session_open */
/* net_forward_session_open: Pass the session open reply to menu slot 65 (func_L39_006DCD38) when
 * installed. Replace context with null. */
void net_forward_session_open(void *reply, void *context) {
    if (net_menu_callbacks[65]) {
        net_menu_callbacks[65](reply, 0);
    }
}
/* localdecomp:end net_forward_session_open */

/* localdecomp:start net_forward_session_close */
/* net_forward_session_close: Pass the session close reply to menu slot 66 (func_L39_006DCCE0)
 * when installed. Replace context with null. */
void net_forward_session_close(void *reply, void *context) {
    if (net_menu_callbacks[66]) {
        net_menu_callbacks[66](reply, 0);
    }
}
/* localdecomp:end net_forward_session_close */

/* localdecomp:start net_forward_chat_toggle */
/* net_forward_chat_toggle: Pass the chat toggle reply to menu slot 67 (func_L39_006DE2D0) when
 * installed. Replace context with null. */
void net_forward_chat_toggle(void *reply, void *context) {
    if (net_menu_callbacks[67]) {
        net_menu_callbacks[67](reply, 0);
    }
}
/* localdecomp:end net_forward_chat_toggle */

/* localdecomp:start net_forward_world_security */
/* net_forward_world_security: Pass the world security reply to menu slot 68 (func_L39_006DE4E0)
 * when installed. Replace context with null. */
void net_forward_world_security(void *reply, void *context) {
    if (net_menu_callbacks[68]) {
        net_menu_callbacks[68](reply, 0);
    }
}
/* localdecomp:end net_forward_world_security */

/* localdecomp:start net_forward_chat_text_check */
/* net_forward_chat_text_check: Pass the chat text check reply to menu slot 69 (func_L39_006DD770)
 * when installed. Replace context with null. */
void net_forward_chat_text_check(void *reply, void *context) {
    if (net_menu_callbacks[69]) {
        net_menu_callbacks[69](reply, 0);
    }
}
/* localdecomp:end net_forward_chat_text_check */

/* localdecomp:start net_forward_news */
/* net_forward_news: Pass the news reply to menu slot 70 (func_L39_006DD9B0) when installed.
 * Replace context with null. */
void net_forward_news(void *reply, void *context) {
    if (net_menu_callbacks[70]) {
        net_menu_callbacks[70](reply, 0);
    }
}
/* localdecomp:end net_forward_news */

/* localdecomp:start net_forward_licence_text */
/* net_forward_licence_text: Pass the licence text reply to menu slot 71 (func_L39_006DDF78) when
 * installed. Replace context with null. */
void net_forward_licence_text(void *reply, void *context) {
    if (net_menu_callbacks[71]) {
        net_menu_callbacks[71](reply, 0);
    }
}
/* localdecomp:end net_forward_licence_text */

/* localdecomp:start func_00197F88 */
/* net_forward_file_header: Pass reply with null context to menu slot 73 if installed.
 * func_L39_006DE948 copies 0xAC bytes and saves the status. */
void func_00197F88(void *reply, void *context) {
    if (net_menu_callbacks[73]) {
        net_menu_callbacks[73](reply, 0);
    }
}
/* localdecomp:end func_00197F88 */

/* localdecomp:start func_00197FB0 */
/* net_forward_file_transfer_status: Pass reply with null context to menu slot 74 if installed.
 * func_L39_006DEA18 checks the transfer state and error. */
void func_00197FB0(void *reply, void *context) {
    if (net_menu_callbacks[74]) {
        net_menu_callbacks[74](reply, 0);
    }
}
/* localdecomp:end func_00197FB0 */

/* localdecomp:start func_00197FD8 */
/* net_forward_file_status: Pass reply with null context to menu slot 75 if installed.
 * func_L39_006DEA58 reads the status at offset 0xAC. */
void func_00197FD8(void *reply, void *context) {
    if (net_menu_callbacks[75]) {
        net_menu_callbacks[75](reply, 0);
    }
}
/* localdecomp:end func_00197FD8 */

/* localdecomp:start func_00198000 */
/* net_forward_file_data: Pass reply with null context to menu slot 76 if installed.
 * func_L39_006DEAC0 appends bytes from the 0x1D0-byte ring. */
void func_00198000(void *reply, void *context) {
    if (net_menu_callbacks[76]) {
        net_menu_callbacks[76](reply, 0);
    }
}
/* localdecomp:end func_00198000 */

/* localdecomp:start net_forward_chat_line */
/* net_forward_chat_line: Forward the chat line notice in reply to menu slot 13
 * (func_L39_006D8E90) if installed. Pass null for context. */
void net_forward_chat_line(void *reply, void *context) {
    if (net_menu_callbacks[13]) {
        net_menu_callbacks[13](reply, 0);
    }
}
/* localdecomp:end net_forward_chat_line */

/* localdecomp:start net_forward_server_error */
/* net_forward_server_error: Forward the server error notice in reply to menu slot 40
 * (func_L39_006D8EC0) if installed. Pass null for context. */
void net_forward_server_error(void *reply, void *context) {
    if (net_menu_callbacks[40]) {
        net_menu_callbacks[40](reply, 0);
    }
}
/* localdecomp:end net_forward_server_error */

/* localdecomp:start net_world_id_changed */
extern s32 net_get_world_id(void);
extern void net_set_world_id(s32);

/* net_world_id_changed: If a world is active, replace its ID with the second word of reply on a
 * reassignment notice. context is unused. */
void net_world_id_changed(s32 *reply, void *context) {
    if (net_get_world_id() >= 0) {
        net_set_world_id(reply[1]);
    }
}
/* localdecomp:end net_world_id_changed */

/* localdecomp:start net_forward_locale_set */
/* net_forward_locale_set: Pass the locale set reply to menu slot 77 (func_L39_006DD3D0) when
 * installed. Replace context with null. */
void net_forward_locale_set(void *reply, void *context) {
    if (net_menu_callbacks[77]) {
        net_menu_callbacks[77](reply, 0);
    }
}
/* localdecomp:end net_forward_locale_set */

/* localdecomp:start net_forward_ladder_position */
/* net_forward_ladder_position: Pass the ladder position reply to menu slot 78 (func_L39_006D6808)
 * when installed. Replace context with null. */
void net_forward_ladder_position(void *reply, void *context) {
    if (net_menu_callbacks[78]) {
        net_menu_callbacks[78](reply, 0);
    }
}
/* localdecomp:end net_forward_ladder_position */
