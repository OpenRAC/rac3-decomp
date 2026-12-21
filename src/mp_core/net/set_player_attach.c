#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
/* --- end of declarations from other files --- */

typedef struct {
    s32 client;
    void *data;
    u8 pad08[0x100 - 8];
    void *spawn;
    u8 pad104[0x1A0 - 0x104];
    s16 local;
    s16 active;
    s16 pendingRemoval;
    s16 attached;
    u8 pad1A8[8];
    char name[0x40];
    u8 queue[0xA40];
    u8 padC30[4];
    s32 sequence;
    u8 padC38[0xC70 - 0xC38];
} NetPlayer;

extern NetPlayer net_players[8];

typedef struct {
    u8 pad0;
    u8 slot;
    u8 pad02[0x1C - 2];
    char name[16];
} PlayerName;

extern void (*net_player_attach_callback)(void *);
extern void (*net_player_detach_callback)(void *);
extern char *func_001206F4(char *, const char *);
extern s32 net_is_keeping_client(void);
extern s32 net_kept_client(void);

/* localdecomp:start net_set_player_attach */
/* net_set_player_attach: Set the callback used to attach a network player to the level. Null
 * disables it. */
void net_set_player_attach(void (*callback)(void *))
{
    net_player_attach_callback = callback;
}
/* localdecomp:end net_set_player_attach */

/* localdecomp:start net_set_player_detach */
/* net_set_player_detach: Set the callback that releases a player's level resources. Null disables
 * it. */
void net_set_player_detach(void (*callback)(void *))
{
    net_player_detach_callback = callback;
}
/* localdecomp:end net_set_player_detach */

/* localdecomp:start net_attach_player */
/* net_attach_player: Pass player to the level callback if installed and record whether it ran. */
void net_attach_player(void *player)
{
    NetPlayer *record = player;

    if (net_player_attach_callback) {
        net_player_attach_callback(record);
        record->attached = 1;
    } else {
        record->attached = 0;
    }
}
/* localdecomp:end net_attach_player */

/* localdecomp:start player_name_apply */
/* player_name_apply: Copy the name in message to the network player selected by its slot. */
void player_name_apply(void *message)
{
    PlayerName *reply = message;
    NetPlayer *record = &net_players[reply->slot];

    if (record) {
        func_001206F4(record->name, reply->name);
    }
}
/* localdecomp:end player_name_apply */

/* localdecomp:start net_detach_player */
/* net_detach_player: Notify the level about player. Clear ownership and active flags unless this
 * is the client marked for preservation. */
void net_detach_player(void *player)
{
    NetPlayer *record = player;

    if (net_player_detach_callback) {
        net_player_detach_callback(record);
    }
    if (!net_is_keeping_client() || net_kept_client() != record->client) {
        record->client = -1;
        record->local = 0;
        record->active = 0;
        record->attached = 0;
    }
}
/* localdecomp:end net_detach_player */
