#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00199BE8(void);
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void func_00199A60(s32 creator, s32 id);
extern void func_00199B00(s32 creator, s32 id, s32 field);
extern void func_00199B78(s32 creator, s32 id);
extern void func_00199968(s32 creator, s32 id);
extern void func_001999B8(s32 creator, s32 id, s32 field);
extern void func_001999E8(s32 creator, s32 id);
/* --- end of declarations from other files --- */


extern s32 func_0016ED00(NetObject **, s32);
extern s32 func_0016EF40(s32, s32);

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
    char name[8][16];
    char tag[8][8];
    s16 skin[8];
    s16 team[8];
    s16 client[8];
    s16 state[8];
    s16 reserved[8];
    f32 rating[8];
    f32 value[8];
    s32 account[8];
    s32 mapStart;
    s32 matchStart;
    s32 playerCount;
    s16 level;
    s16 mapOption;
    s32 mode;
    s32 rules;
    s8 options[22];
    u8 talking;
    u8 option16;
    s32 id;
} ObjectSettings;

extern ObjectSettings *D_00241640;
extern ObjectSettings D_002359E0;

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

extern s32 D_00241644;
extern s32 func_00197548(void);
extern s32 func_0016EDD0(s32);
extern void *func_0011D534(void *, s32, s32);
extern void func_00199900(void *);

/* localdecomp:start func_00199968 */
void func_00199968(s32 creator, s32 id)
{
    NetObject *object = 0;

    if (!func_0016ED00(&object, id) && !D_00241640) {
        D_00241640 = object->data;
        D_00241640->id = id;
    }
}
/* localdecomp:end func_00199968 */

/* localdecomp:start func_001999B8 */
void func_001999B8(s32 owner, s32 id, s32 field)
{
    if (field != -2) {
        D_001A5CD0.playerCount = D_00241640->playerCount;
        D_001A5CD0.mapOption = D_00241640->mapOption;
    }
}
/* localdecomp:end func_001999B8 */

/* localdecomp:start func_001999E8 */
void func_001999E8(s32 owner, s32 id)
{
    if (!func_00197548() || D_00241640 != &D_002359E0) {
        D_00241640 = 0;
    }
}
/* localdecomp:end func_001999E8 */

/* localdecomp:start func_00199A20 */
void func_00199A20(void)
{
    if (!D_001A5CD0.offline) {
        func_0016EF40(-1, D_00241640->id);
        func_0016EDD0(D_00241640->id);
    }
}
/* localdecomp:end func_00199A20 */

/* localdecomp:start func_00199A60 */
void func_00199A60(s32 creator, s32 id)
{
    NetObject *object = 0;
    PlayerData *data;
    NetPlayer *p;

    if (!func_0016ED00(&object, id)) {
        data = object->data;
        p = &D_0022F3D0[data->slot];
        if (!p->data) {
            p->client = object->creator;
            p->active = 1;
            p->local = 0;
            p->sequence = -1;
            func_0011D534(p->queue, 0, sizeof(p->queue));
            p->data = data;
            data->dirty = 0;
            p->attached = 0;
        }
    }
}
/* localdecomp:end func_00199A60 */

/* localdecomp:start func_00199B00 */
void func_00199B00(s32 owner, s32 id, s32 field)
{
    if (field != -2) {
        NetObject *object = 0;
        if (!func_0016ED00(&object, id)) {
            PlayerData *data = object->data;
            NetPlayer *p = &D_0022F3D0[data->slot];

            ((PlayerData *)p->data)->dirty |= 1U << field;
        }
    }
}
/* localdecomp:end func_00199B00 */

/* localdecomp:start func_00199B78 */
void func_00199B78(s32 owner, s32 id)
{
    NetObject *object = 0;

    D_00241644++;
    if (!func_0016ED00(&object, id)) {
        PlayerData *data = object->data;
        NetPlayer *p = &D_0022F3D0[data->slot];

        if (p) {
            p->pendingRemoval = 1;
            if (p->data) {
                p->data = 0;
            }
        }
    }
}
/* localdecomp:end func_00199B78 */

/* localdecomp:start func_00199BE8 */
void func_00199BE8(void)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        NetPlayer *p = &D_0022F3D0[i];
        if (p->pendingRemoval) {
            D_00241644--;
            func_00199900(p);
            p->pendingRemoval = 0;
        }
    }
}
/* localdecomp:end func_00199BE8 */

/* localdecomp:start func_00199C48 */
s32 func_00199C48(s32 mode, s32 teamPlay, s32 team, s32 slot)
{
    s32 result = team;

    if (mode == 2 && !teamPlay) {
        result = slot;
    } else if ((u32)mode < 2) {
        if ((u32)team >= 2) {
            result = 0;
        }
    }
    return result;
}
/* localdecomp:end func_00199C48 */
