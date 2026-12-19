#include "structs/mp_net.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00199180(void);
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
/* --- end of declarations from other files --- */

typedef struct {
    s32 interval;
    s32 policy;
    s32 flags;
    u8 reliability;
} FieldOptions;

typedef struct {
    f32 position[4];
    f32 rotation[3];
    s32 created;
    u8 pad20[0x34 - 0x20];
    s32 account;
    u32 uid;
    s32 spawnKind;
    s32 team;
    f32 maxHealth;
    s32 field48;
    s32 field4c;
    s32 field50;
    s32 slot;
    s32 invertY[3];
    s32 invertX[3];
    s32 cameraSpeed[3];
    u32 dirty;
    u16 field80;
    u16 field82;
    u16 field84;
    u16 cameraMode;
    u8 pad88[8];
} PlayerData;

extern u32 D_00235750[];
extern s32 D_0024063C[] __attribute__((section(".sdata")));
extern s32 D_00240638[] __attribute__((section(".sdata")));
extern const char D_00241678[];
extern const char D_00241688[];

extern void func_001990D8(void);
extern s32 func_0016EAF0(void);
extern s32 func_0016EB60(s32 *id, s32 offset, s32 size, s32 type, s32 count, FieldOptions *options);
extern s32 func_0016EE30(s32 *id, const char *name, s32 size);
extern s32 func_0016EEB0(s32 type, void (*create)(s32, s32), void (*update)(s32, s32, s32),
                         void (*destroy)(s32, s32));
extern void func_00199A60(s32 creator, s32 id);
extern void func_00199B00(s32 creator, s32 id, s32 field);
extern void func_00199B78(s32 creator, s32 id);
extern void func_00199968(s32 creator, s32 id);
extern void func_001999B8(s32 creator, s32 id, s32 field);
extern void func_001999E8(s32 creator, s32 id);

extern s32 D_00240648[] __attribute__((section(".sdata")));
extern s32 D_00240640[] __attribute__((section(".sdata")));
extern s32 D_0024064C[] __attribute__((section(".sdata")));
extern s32 D_00240644[] __attribute__((section(".sdata")));

extern s32 func_0019A6F8(void *connection, s32 index, s32 client, void *payload);
extern s32 func_0019A4D0(void *connection, s32 index, s32 client, void *payload);
extern s32 func_0019AE40(void *connection, s32 index, s32 client, void *payload);
extern s32 func_0019A460(void *connection, s32 index, s32 client, void *payload);
extern s32 func_0014AB38(s32 *id, s32 (*receive)(void *connection, s32 index, s32 client, void *payload));

/* localdecomp:start func_00199180 */
s32 func_00199180(void) {
    PlayerData player;
    FieldOptions slow;
    FieldOptions fast;
    MpGameSettings game;
    s32 id;

    id = 0;
    slow.interval = 30000;
    slow.policy = 2;
    slow.flags = 0;
    slow.reliability = 0x40;
    fast.interval = 50;
    fast.policy = 2;
    fast.flags = 0;
    fast.reliability = 0x50;

    func_001990D8();
    func_0016EAF0();
    func_0016EB60(&id, (u8 *)&player.position - (u8 *)&player, 16, 6, 4, &slow);
    D_00235750[0] = 1u << id;
    func_0016EB60(&id, (u8 *)&player.rotation - (u8 *)&player, 12, 13, 1, &slow);
    D_00235750[1] = 1u << id;
    func_0016EB60(&id, (u8 *)&player.created - (u8 *)&player, 4, 4, 1, &slow);
    D_00235750[2] = 1u << id;
    /* The mask table reserves bit 3 without an add-field call. */
    D_00235750[3] = 1u << ++id;
    func_0016EB60(&id, (u8 *)&player.account - (u8 *)&player, 4, 4, 1, &fast);
    D_00235750[4] = 1u << id;
    func_0016EB60(&id, (u8 *)&player.uid - (u8 *)&player, 4, 5, 1, &fast);
    D_00235750[5] = 1u << id;
    func_0016EB60(&id, (u8 *)&player.spawnKind - (u8 *)&player, 4, 4, 1, &fast);
    D_00235750[6] = 1u << id;
    func_0016EB60(&id, (u8 *)&player.team - (u8 *)&player, 4, 4, 1, &fast);
    D_00235750[7] = 1u << id;
    func_0016EB60(&id, (u8 *)&player.maxHealth - (u8 *)&player, 4, 6, 1, &fast);
    D_00235750[8] = 1u << id;
    func_0016EB60(&id, (u8 *)&player.field48 - (u8 *)&player, 4, 4, 1, &fast);
    D_00235750[9] = 1u << id;
    func_0016EB60(&id, (u8 *)&player.field4c - (u8 *)&player, 4, 4, 1, &fast);
    D_00235750[10] = 1u << id;
    func_0016EB60(&id, (u8 *)&player.field80 - (u8 *)&player, 2, 3, 1, &fast);
    D_00235750[11] = 1u << id;
    func_0016EB60(&id, (u8 *)&player.field82 - (u8 *)&player, 2, 3, 1, &fast);
    D_00235750[12] = 1u << id;
    func_0016EB60(&id, (u8 *)&player.field84 - (u8 *)&player, 2, 3, 1, &fast);
    D_00235750[13] = 1u << id;
    func_0016EB60(&id, (u8 *)&player.field50 - (u8 *)&player, 4, 4, 1, &fast);
    D_00235750[14] = 1u << id;
    func_0016EB60(&id, (u8 *)&player.slot - (u8 *)&player, 4, 4, 1, &fast);
    D_00235750[15] = 1u << id;
    func_0016EB60(&id, (u8 *)&player.invertY - (u8 *)&player, 4, 4, 3, &fast);
    D_00235750[16] = 1u << id;
    func_0016EB60(&id, (u8 *)&player.invertX - (u8 *)&player, 4, 4, 3, &fast);
    D_00235750[17] = 1u << id;
    func_0016EB60(&id, (u8 *)&player.cameraSpeed - (u8 *)&player, 4, 4, 3, &fast);
    D_00235750[18] = 1u << id;
    func_0016EB60(&id, (u8 *)&player.cameraMode - (u8 *)&player, 2, 3, 1, &fast);
    D_00235750[19] = 1u << id;

    func_0016EE30(D_0024063C, D_00241678, sizeof(player));
    func_0016EEB0(D_0024063C[0], func_00199A60, func_00199B00, func_00199B78);

    id = 0;
    func_0016EAF0();
    func_0016EB60(&id, (u8 *)&game.names - (u8 *)&game, 16, 0, 8, &fast);
    func_0016EB60(&id, (u8 *)&game.clanTags - (u8 *)&game, 8, 0, 8, &fast);
    func_0016EB60(&id, (u8 *)&game.skins - (u8 *)&game, 2, 2, 8, &fast);
    func_0016EB60(&id, (u8 *)&game.teams - (u8 *)&game, 2, 2, 8, &fast);
    func_0016EB60(&id, (u8 *)&game.clients - (u8 *)&game, 2, 2, 8, &fast);
    func_0016EB60(&id, (u8 *)&game.states - (u8 *)&game, 2, 2, 8, &fast);
    func_0016EB60(&id, (u8 *)&game.playerCount - (u8 *)&game, 4, 4, 1, &fast);
    func_0016EB60(&id, (u8 *)&game.mapStart - (u8 *)&game, 4, 4, 1, &fast);
    func_0016EB60(&id, (u8 *)&game.matchStart - (u8 *)&game, 4, 4, 1, &fast);
    func_0016EB60(&id, (u8 *)&game.map - (u8 *)&game, 2, 2, 1, &fast);
    func_0016EB60(&id, (u8 *)&game.field17e - (u8 *)&game, 2, 2, 1, &fast);
    func_0016EB60(&id, (u8 *)&game.gameType - (u8 *)&game, 4, 4, 1, &fast);
    func_0016EB60(&id, (u8 *)&game.rules - (u8 *)&game, 4, 4, 1, &fast);
    func_0016EB60(&id, (u8 *)&game.options - (u8 *)&game, 1, 0, 22, &fast);
    func_0016EB60(&id, (u8 *)&game.talking - (u8 *)&game, 1, 1, 1, &fast);
    func_0016EB60(&id, (u8 *)&game.option16 - (u8 *)&game, 1, 0, 1, &fast);
    func_0016EB60(&id, (u8 *)&game.accounts - (u8 *)&game, 4, 4, 8, &fast);
    func_0016EB60(&id, (u8 *)&game.ratingA - (u8 *)&game, 4, 6, 8, &fast);
    func_0016EB60(&id, (u8 *)&game.ratingB - (u8 *)&game, 4, 6, 8, &fast);

    func_0016EE30(D_00240638, D_00241688, sizeof(game));
    func_0016EEB0(D_00240638[0], func_00199968, func_001999B8, func_001999E8);

    /* Room join, slot update, join answer and talking state, in that order. */
    func_0014AB38(D_00240648, func_0019A6F8);
    func_0014AB38(D_00240640, func_0019A4D0);
    func_0014AB38(D_0024064C, func_0019AE40);
    func_0014AB38(D_00240644, func_0019A460);
    return 0;
}
/* localdecomp:end func_00199180 */
