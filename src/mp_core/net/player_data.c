#include "structs/mp_dme.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_movie.h"
#include "structs/globals_network.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */


extern s32 dme_net_object_get(NetObject **, s32);
extern s32 dme_send_object_to(s32, s32);

extern s32 dme_net_object_create(s32 *, s32, s32, s32, s32, s32, s32, void *, char *, s32);
extern void func_0011D534(void *, s32, s32);


extern struct MpNetworkState mp_network_state;

typedef struct {
    f32 position[4];
    f32 rotation[3];
    s32 time;
    u8 pad20[0x34 - 0x20];
    s32 account;
    s32 uid;
    s32 kind;
    s32 team;
    f32 health;
    s32 playerWord478;
    s32 replicatedWordA;
    s32 replicatedWordB;
    s32 slot;
    s32 invertY[3];
    s32 invertX[3];
    s32 cameraSpeed[3];
    u32 dirtyMask;
    s16 replicatedShortA;
    s16 replicatedShortB;
    s16 replicatedShortC;
    s16 cameraMode;
    u8 pad88[8];
} PlayerData __attribute__((aligned(16)));


extern struct NetPlayers net_players[8];


extern struct MpPlayerSettings mp_player_settings;
extern s32 net_camera_invert_y[][8];
extern s32 net_camera_invert_x[][8];
extern s32 net_camera_speeds[][8];
extern PlayerData net_local_player_data[];
extern s32 net_player_type;
extern char net_player_type_name[];
extern s32 net_next_object_id(s32);
extern s32 dme_set_player_object(s32);

/* EE EABI passes health in f12 independently of kind (t0) and team (t1). */
/* localdecomp:start net_create_player_data */
/*
 * Create data for slot with position, rotation, spawn kind, health, team and the word at player
 * offset 0x478. Link spawn and optionally store the player in out. Return 0 on success or 1 for an
 * occupied slot or creation failure.
 */
s32 net_create_player_data(s32 slot, void *position, void *rotation, void *spawn,
                  s32 kind, f32 health, s32 team, s32 playerWord478, void *out)
{
    PlayerData data;
    s32 objectId;
    NetObject *object;
    struct NetPlayers *player = &net_players[slot];
    struct NetPlayers **result = out;
    f32 *coordinates = position;
    f32 *angles = rotation;
    s32 camera;

    player->local = 1;
    player->active = 1;
    if (result) {
        *result = 0;
    }
    if (player->data) {
        return 1;
    }

    func_0011D534(&data, 0, sizeof(data));
    data.account = mp_network_state.account;
    data.uid = net_next_object_id(0);
    data.kind = kind;
    data.team = team;
    data.health = health;
    data.playerWord478 = playerWord478;
    data.time = mp_network_state.time;
    data.position[0] = coordinates[0];
    data.position[1] = coordinates[1];
    data.position[2] = coordinates[2];
    data.cameraMode = mp_player_settings.time[slot];
    data.replicatedWordA = 0;
    data.replicatedWordB = 0;
    data.replicatedShortA = 0;
    data.replicatedShortB = 0;
    data.replicatedShortC = 0;
    /* Copy all three camera configurations for this local player. */
    for (camera = 0; camera < 3; camera++) {
        data.invertY[camera] = net_camera_invert_y[camera][slot];
        data.invertX[camera] = net_camera_invert_x[camera][slot];
        data.cameraSpeed[camera] = net_camera_speeds[camera][slot];
    }
    data.rotation[0] = angles[0];
    data.rotation[1] = angles[1];
    data.rotation[2] = angles[2];
    data.slot = slot;

    if (!mp_network_state.offline) {
        if (dme_net_object_create(&objectId, 1, 2, 0, 0, 0, 0, &data, net_player_type_name, net_player_type)) {
            return 1;
        }
        if (dme_net_object_get(&object, objectId)) {
            return 1;
        }
        if (!object) {
            return 1;
        }
        player->data = object->data;
    } else {
        net_local_player_data[slot] = data;
        player->data = &net_local_player_data[slot];
    }
    player->spawn = spawn;
    /* PAL still forwards the ID slot offline, when creation was skipped. */
    dme_send_object_to(-1, objectId);
    dme_set_player_object(objectId);
    player->client = mp_network_state.client;
    if (result) {
        *result = player;
    }
    return 0;
}
/* localdecomp:end net_create_player_data */
