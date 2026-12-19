/* Host exercise of the lobby messages. No transport or game data. */
#include <assert.h>
#include <stddef.h>
#include <stdarg.h>
#include <string.h>
#include "src/mp_core/19A460.c"

MpNetworkState D_001A5CD0;
MpGameSettings *D_00241640;
RatingSettings D_001A6950;
const char D_002416A0[3] = "%s";
s32 D_00240628[1] = {0};
s32 D_0024064C[1] = {18};

static int response, published;

s32 func_001974E0(s32 account) { return 0; }
s32 func_00197550(s32 mode) { return 0; }
s32 func_00199C48(s32 type, s32 teams, s32 team, s32 slot) { return team; }
void func_00196468(void) {}
s32 func_0016EF40(s32 target, s32 id) {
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
    assert(format == D_002416A0 && strlen(s) < 8);
    memcpy(dest, s, strlen(s) + 1);
    va_end(args);
    return (s32)strlen(s);
}
void func_0014AD08(s32 kind, s32 conn, s32 client, s32 id, s32 size, void *data) {
    assert(kind == 0x50 && conn == 23 && client == 3 && id == 18 && size == 4);
    response = *(s32 *)data;
}

int main(void) {
    MpNetworkState *net = &D_001A5CD0;
    MpGameSettings settings = {0};
    SlotUpdate change = {0};
    JoinRequest request = {0};
    s32 voice = 1;
    assert(sizeof(request) == 0x58 && sizeof(change) == 0x20);
    assert(offsetof(MpNetworkState, updatePending) == 0x680);
    assert(offsetof(MpGameSettings, clients) == 0xE0);
    assert(offsetof(MpGameSettings, talking) == 0x19E);
    D_00241640 = &settings;
    settings.objectId = 7;
    memset(settings.clients, -1, sizeof(settings.clients));
    request.count = 2;
    request.account = 9;
    memcpy(request.names[0], "First", 6);
    memcpy(request.names[1], "Second", 7);
    request.ratingA[0] = 2.5f;
    D_001A6950.maxGuestRatingA = 1.0f;
    net->connection = 23;
    net->maxPlayers = 8;
    net->clients[0] = 3;
    net->clientCount = 1;

    /* Only the host admits a client. Each split-screen player gets a slot. */
    response = -1;
    assert(func_0019A6F8(NULL, 0, 3, &request) == 0x58);
    assert(response == -1 && published == 0);
    net->host = 1;
    assert(func_0019A6F8(NULL, 0, 3, &request) == 0x58);
    assert(response == JOIN_OK && published == 1);
    assert(net->playerCount == 2 && settings.playerCount == 2);
    assert(settings.clients[0] == 3 && settings.clients[1] == 3);
    assert(settings.ratingA[0] == 2.5f && settings.ratingA[1] == 1.0f);

    change.localIndex = 1;
    change.skin = 5;
    change.team = 1;
    change.state = 6;
    memcpy(change.name, "Ready", 6);
    assert(func_0019A4D0(NULL, 0, 3, &change) == 0x20);
    assert(strcmp(settings.names[0], "First") == 0 && strcmp(settings.names[1], "Ready") == 0);
    assert(settings.skins[1] == 5 && settings.teams[1] == 1 && settings.states[1] == 6);
    assert(func_0019A460(NULL, 0, 3, &voice) == 4 && settings.talking == 8);
    voice = 0;
    assert(func_0019A460(NULL, 0, 3, &voice) == 4 && settings.talking == 0);
    assert(func_0019A6F8(NULL, 0, 3, &request) == 0x58);
    assert(response == JOIN_REFUSED && published == 1);
    net->host = 0;
    net->waitingForAnswer = 1;
    assert(func_0019AE40(NULL, 0, 3, &response) == 4);
    assert(net->joinResult == JOIN_REFUSED && net->waitingForAnswer == 0);
    assert(func_0019A4D0(NULL, 0, 3, &change) == 0x20);
    assert(net->updatePending == 1 && net->updateState == 6 && net->updateIndex == 1);
    return 0;
}
