#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
/* --- end of declarations from other files --- */


extern s32 func_0016ED00(NetObject **, s32);
extern s32 func_0016EF40(s32, s32);

extern s32 func_0016EC18(s32 *, s32, s32, s32, s32, s32, s32, void *, char *, s32);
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
    char tag[8];
    f32 rating[4];
    f32 value[4];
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

extern NetSession D_001A5CD0;

typedef struct {
    f32 pos[4];
    f32 rot[3];
    s32 time;
    u8 pad20[0x34 - 0x20];
    s32 account;
    s32 uid;
    s32 kind;
    s32 team;
    f32 health;
    s32 field48;
    s32 field4C;
    s32 field50;
    s32 slot;
    s32 invertY[3];
    s32 invertX[3];
    s32 speed[3];
    u32 dirty;
    s16 field80;
    s16 field82;
    s16 field84;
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

extern NetPlayer D_0022F3D0[8];

typedef struct {
    u8 pad0[0xA4];
    u8 mode[8];
} CameraSettings;

extern CameraSettings D_001A5810;
extern s32 D_001A58D0[][8];
extern s32 D_001A5930[][8];
extern s32 D_001A5990[][8];
extern PlayerData D_002357A0[];
extern s32 D_0024063C;
extern char D_00241678[];
extern s32 func_00197498(s32);
extern s32 func_0016ED68(s32);

/* EE EABI passes health in f12 independently of kind (t0) and team (t1). */
/* localdecomp:start func_0019A180 */
s32 func_0019A180(s32 slot, void *position, void *rotation, void *spawn,
                  s32 kind, f32 health, s32 team, s32 field48, void *out)
{
    PlayerData data;
    s32 id;
    NetObject *object;
    NetPlayer *p = &D_0022F3D0[slot];
    NetPlayer **result = out;
    f32 *pos = position;
    f32 *rot = rotation;
    s32 i;

    p->local = 1;
    p->active = 1;
    if (result) {
        *result = 0;
    }
    if (p->data) {
        return 1;
    }

    func_0011D534(&data, 0, sizeof(data));
    data.account = D_001A5CD0.account;
    data.uid = func_00197498(0);
    data.kind = kind;
    data.team = team;
    data.health = health;
    data.field48 = field48;
    data.time = D_001A5CD0.time;
    data.pos[0] = pos[0];
    data.pos[1] = pos[1];
    data.pos[2] = pos[2];
    data.cameraMode = D_001A5810.mode[slot];
    data.field4C = 0;
    data.field50 = 0;
    data.field80 = 0;
    data.field82 = 0;
    data.field84 = 0;
    for (i = 0; i < 3; i++) {
        data.invertY[i] = D_001A58D0[i][slot];
        data.invertX[i] = D_001A5930[i][slot];
        data.speed[i] = D_001A5990[i][slot];
    }
    data.rot[0] = rot[0];
    data.rot[1] = rot[1];
    data.rot[2] = rot[2];
    data.slot = slot;

    if (!D_001A5CD0.offline) {
        if (func_0016EC18(&id, 1, 2, 0, 0, 0, 0, &data, D_00241678, D_0024063C)) {
            return 1;
        }
        if (func_0016ED00(&object, id)) {
            return 1;
        }
        if (!object) {
            return 1;
        }
        p->data = object->data;
    } else {
        D_002357A0[slot] = data;
        p->data = &D_002357A0[slot];
    }
    p->spawn = spawn;
    /* PAL still forwards the ID slot offline, when creation was skipped. */
    func_0016EF40(-1, id);
    func_0016ED68(id);
    p->client = D_001A5CD0.client;
    if (result) {
        *result = p;
    }
    return 0;
}
/* localdecomp:end func_0019A180 */
