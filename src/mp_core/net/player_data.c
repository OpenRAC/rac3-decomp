#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
/* --- end of declarations from other files --- */


extern s32 dme_net_object_get(NetObject **, s32);
extern s32 dme_send_object_to(s32, s32);

extern s32 dme_net_object_create(s32 *, s32, s32, s32, s32, s32, s32, void *, char *, s32);
extern void func_0011D534(void *, s32, s32);

typedef struct {
    u8 pad0[8];
    s32 client;
    s32 localCount;
    u8 pad10[4];
    s32 level;
    s32 team;
    s32 skin;
    u8 pad20[0x34 - 0x20];
    s32 account;
    u8 pad38[0x5E - 0x38];
    char name[16];
    u8 pad6E[0x80 - 0x6E];
    char clanTag[8];
    f32 ratingA[4];
    f32 ratingB[4];
    u8 padA8[0x128 - 0xA8];
    s32 time;
    u8 pad12C[4];
    s32 playerCount;
    u8 pad134[4];
    s32 publicSlots;
    s32 privateSlots;
    u8 pad140[0x170 - 0x140];
    s32 offline;
    u8 pad174[0x638 - 0x174];
    s16 mapOption;
} NetSession;

extern NetSession mp_network_state;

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
    u8 pad0[0xA4];
    u8 mode[8];
} CameraSettings;

extern CameraSettings mp_player_settings;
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
/* net_create_player_data: Create data for slot with position, rotation, spawn kind, health, team
 * and the word at player offset 0x478. Link spawn and optionally store the player in out. Return
 * 0 on success or 1 for an occupied slot or creation failure. */
s32 net_create_player_data(s32 slot, void *position, void *rotation, void *spawn,
                  s32 kind, f32 health, s32 team, s32 playerWord478, void *out)
{
    PlayerData data;
    s32 objectId;
    NetObject *object;
    NetPlayer *player = &net_players[slot];
    NetPlayer **result = out;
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
    data.cameraMode = mp_player_settings.mode[slot];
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
