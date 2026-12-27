/* Host exercise of the lobby messages. No transport or game data. */
#include <assert.h>
#include <stddef.h>
#include <stdarg.h>
#include <string.h>
#include "src/mp_core/net/room_callbacks.c"

struct MpNetworkState mp_network_state;
struct MpMatchSettings *net_game_settings;
struct NetRatingSettings net_rating_settings;
const char net_player_text_format[3] = "%s";
s32 net_game_type[1] = {0};
s32 net_join_reply_channel[1] = {18};

static int response, published;

s32 net_account_reservation(s32 account) { return 0; }
s32 net_rating_index(s32 mode) { return 0; }
s32 net_choose_team(s32 type, s32 teams, s32 team, s32 slot) { return team; }
void net_request_world_report(void) {}
s32 dme_send_object_to(s32 target, s32 id) {
    assert(target == -1 && id == 7);
    published++;
    return 0;
}
char *func_00120D28(char *dest, const char *src, u32 size) {
    memcpy(dest, src, size);
    return dest;
}
s32 func_00120048(char *dest, const char *format, ...) {
    va_list args;
    va_start(args, format);
    const char *s = va_arg(args, char *);
    assert(format == net_player_text_format && strlen(s) < 8);
    memcpy(dest, s, strlen(s) + 1);
    va_end(args);
    return (s32)strlen(s);
}
void dme_send_app(s32 kind, s32 conn, s32 client, s32 id, s32 size, void *data) {
    assert(kind == 0x50 && conn == 23 && client == 3 && id == 18 && size == 4);
    response = *(s32 *)data;
}

int main(void) {
    struct MpNetworkState *net = &mp_network_state;
    struct MpMatchSettings settings = {0};
    SlotUpdate change = {0};
    JoinRequest request = {0};
    s32 voice = 1;
    assert(sizeof(request) == 0x58 && sizeof(change) == 0x20);
    assert(offsetof(struct MpMatchSettings, clients) == 0xE0);
    assert(offsetof(struct MpMatchSettings, talking) == 0x19E);
    net_game_settings = &settings;
    settings.object_id = 7;
    memset(settings.clients, -1, sizeof(settings.clients));
    request.count = 2;
    request.account = 9;
    memcpy(request.names[0], "First", 6);
    memcpy(request.names[1], "Second", 7);
    request.ratingA[0] = 2.5f;
    net_rating_settings.max_guest_rating_a = 1.0f;
    net->connection = 23;
    net->max_players = 8;
    net->clients[0] = 3;
    net->client_count = 1;

    /* Only the host admits a client. Each split-screen player gets a slot. */
    response = -1;
    assert(net_handle_join_request(NULL, 0, 3, &request) == 0x58);
    assert(response == -1 && published == 0);
    net->host = 1;
    assert(net_handle_join_request(NULL, 0, 3, &request) == 0x58);
    assert(response == JOIN_OK && published == 1);
    assert(net->player_count == 2 && settings.player_count == 2);
    assert(settings.clients[0] == 3 && settings.clients[1] == 3);
    assert(settings.ratings[0] == 2.5f && settings.ratings[1] == 1.0f);

    change.localIndex = 1;
    change.skin = 5;
    change.team = 1;
    change.state = 6;
    memcpy(change.name, "Ready", 6);
    assert(net_handle_slot_update(NULL, 0, 3, &change) == 0x20);
    assert(strcmp((char *)settings.names[0], "First") == 0 && strcmp((char *)settings.names[1], "Ready") == 0);
    assert(settings.skins[1] == 5 && settings.teams[1] == 1 && settings.slot_states[1] == 6);
    assert(net_handle_talking(NULL, 0, 3, &voice) == 4 && settings.talking == 8);
    voice = 0;
    assert(net_handle_talking(NULL, 0, 3, &voice) == 4 && settings.talking == 0);
    assert(net_handle_join_request(NULL, 0, 3, &request) == 0x58);
    assert(response == JOIN_REFUSED && published == 1);
    net->host = 0;
    net->waiting_for_answer = 1;
    assert(net_handle_join_reply(NULL, 0, 3, &response) == 4);
    assert(net->join_error == JOIN_REFUSED && net->waiting_for_answer == 0);
    assert(net_handle_slot_update(NULL, 0, 3, &change) == 0x20);
    assert(net->update_pending == 1 && net->update_state == 6 && net->update_index == 1);
    return 0;
}
