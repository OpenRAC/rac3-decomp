#include "structs/mp_dme.h"
#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void net_process_player_removals(void);
extern s32 net_create_game_settings(void);
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void net_player_on_create(s32 creator, s32 id);
extern void net_player_on_change(s32 creator, s32 id, s32 field);
extern void net_player_on_destroy(s32 creator, s32 id);
extern void game_settings_on_create(s32 creator, s32 id);
extern void game_settings_on_change(s32 creator, s32 id, s32 field);
extern void game_settings_on_destroy(s32 creator, s32 id);
/* --- end of declarations from other files --- */

extern s32 dme_net_object_get(NetObject **, s32);
extern s32 dme_send_object_to(s32, s32);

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
    char name[8][16];
    char clanTag[8][8];
    s16 skin[8];
    s16 team[8];
    s16 client[8];
    s16 state[8];
    s16 reservation[8];
    f32 ratingA[8];
    f32 ratingB[8];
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

extern ObjectSettings *net_game_settings;
extern ObjectSettings net_local_game_settings;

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
    s32 playerWord478;
    s32 replicatedWordA;
    s32 replicatedWordB;
    s32 slot;
    s32 invertY[3];
    s32 invertX[3];
    s32 speed[3];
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

extern s32 net_pending_removals;
extern s32 net_is_keeping_client(void);
extern s32 dme_net_object_release(s32);
extern void *func_0011D534(void *, s32, s32);
extern void net_detach_player(void *);

/* localdecomp:start game_settings_on_create */
/* game_settings_on_create: Look up the new settings object by id. Save its data pointer and ID if
 * no settings are installed. creator is unused. */
void game_settings_on_create(s32 creator, s32 id)
{
    NetObject *object = 0;

    if (!dme_net_object_get(&object, id) && !net_game_settings) {
        net_game_settings = object->data;
        net_game_settings->id = id;
    }
}
/* localdecomp:end game_settings_on_create */

/* localdecomp:start game_settings_on_change */
/* game_settings_on_change: Copy the replicated player count and map option into the session on
 * field changes. Ignore the -2 notification. */
void game_settings_on_change(s32 owner, s32 id, s32 field)
{
    if (field != -2) {
        mp_network_state.playerCount = net_game_settings->playerCount;
        mp_network_state.mapOption = net_game_settings->mapOption;
    }
}
/* localdecomp:end game_settings_on_change */

/* localdecomp:start game_settings_on_destroy */
/* game_settings_on_destroy: Clear the settings pointer unless preserving the local copy for a
 * client transition. owner and id are unused. */
void game_settings_on_destroy(s32 owner, s32 id)
{
    if (!net_is_keeping_client() || net_game_settings != &net_local_game_settings) {
        net_game_settings = 0;
    }
}
/* localdecomp:end game_settings_on_destroy */

/* localdecomp:start net_destroy_game_settings */
/* net_destroy_game_settings: Publish the final settings to all clients and remove the object when
 * online. */
void net_destroy_game_settings(void)
{
    if (!mp_network_state.offline) {
        dme_send_object_to(-1, net_game_settings->id);
        dme_net_object_release(net_game_settings->id);
    }
}
/* localdecomp:end net_destroy_game_settings */

/* localdecomp:start net_player_on_create */
/* net_player_on_create: Find the replicated player by id and attach its data to the advertised
 * slot. Initialize the remote queue, sequence and change mask on first use. creator is unused. */
void net_player_on_create(s32 creator, s32 id)
{
    NetObject *object = 0;
    PlayerData *data;
    NetPlayer *record;

    if (!dme_net_object_get(&object, id)) {
        data = object->data;
        record = &net_players[data->slot];
        if (!record->data) {
            record->client = object->creator;
            record->active = 1;
            record->local = 0;
            record->sequence = -1;
            func_0011D534(record->queue, 0, sizeof(record->queue));
            record->data = data;
            data->dirtyMask = 0;
            record->attached = 0;
        }
    }
}
/* localdecomp:end net_player_on_create */

/* localdecomp:start net_player_on_change */
/* net_player_on_change: Mark field dirty in the player record for id. Ignore the -2 notification. */
void net_player_on_change(s32 owner, s32 id, s32 field)
{
    if (field != -2) {
        NetObject *object = 0;
        if (!dme_net_object_get(&object, id)) {
            PlayerData *data = object->data;
            NetPlayer *record = &net_players[data->slot];

            ((PlayerData *)record->data)->dirtyMask |= 1U << field;
        }
    }
}
/* localdecomp:end net_player_on_change */

/* localdecomp:start net_player_on_destroy */
/* net_player_on_destroy: Count a pending removal and detach the data for id. The frame update
 * finishes releasing the player. owner is unused. */
void net_player_on_destroy(s32 owner, s32 id)
{
    NetObject *object = 0;

    net_pending_removals++;
    if (!dme_net_object_get(&object, id)) {
        PlayerData *data = object->data;
        NetPlayer *record = &net_players[data->slot];

        if (record) {
            record->pendingRemoval = 1;
            if (record->data) {
                record->data = 0;
            }
        }
    }
}
/* localdecomp:end net_player_on_destroy */

/* localdecomp:start net_process_player_removals */
/* net_process_player_removals: Visit the eight player slots and run deferred detach callbacks.
 * Clear each processed flag and decrement the removal count. */
void net_process_player_removals(void)
{
    s32 slot;

    for (slot = 0; slot < 8; slot++) {
        NetPlayer *record = &net_players[slot];
        if (record->pendingRemoval) {
            net_pending_removals--;
            net_detach_player(record);
            record->pendingRemoval = 0;
        }
    }
}
/* localdecomp:end net_process_player_removals */

/* localdecomp:start net_choose_team */
/* net_choose_team: Return the team for slot. Mode 2 uses the slot when teamPlay is off. Modes 0
 * and 1 replace team numbers outside 0 and 1 with 0. */
s32 net_choose_team(s32 mode, s32 teamPlay, s32 team, s32 slot)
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
/* localdecomp:end net_choose_team */

/* localdecomp:start net_create_game_settings */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 245 diffs:
 * the same code and 0x240 frame, but the slot loop's registers: retail keeps
 * &settings.names (sp+0x10) in $s5 and builds each -1 in a temporary, where this keeps -1 in $s4
 * and recomputes the name address, and the scheduling follows.
 * Retail's instructions, with symbol names. */
#if 0 /* C version (245 diffs) */
#include "structs/mp_net.h"
#include "structs/mp_dme.h"

/* The local player's session as func_00199C80 reads it (see NetSession in 19A180.c). */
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
} CreateSession;

/* The 22 option bytes of the game, copied in one block as func_0019AE60 does. */
typedef struct {
    s8 first;
    s8 remaining[21];
} CreateOptions __attribute__((aligned(8)));

typedef struct {
    u8 pad00[0xDC];
    f32 guestRatingB;
    f32 maxGuestRatingA;
} CreateRatings;

/* The lobby message that announces the new game. */
typedef struct {
    u8 client;
    u8 flag;
    u8 pad02[0x15 - 2];
    char key[19];
    s32 account;
} CreateRequest;

extern CreateSession mp_network_state_00199C80;
extern MpGameSettings *net_game_settings_00199C80;
extern MpGameSettings net_local_game_settings_00199C80;
extern CreateRatings net_rating_settings;
extern s8 net_game_options;
extern u8 net_create_option_16[];
extern s32 net_game_type[] __attribute__((section(".sdata")));
extern s32 net_game_rules[];
extern s32 net_settings_type[];
extern char net_settings_type_name[];
extern const char net_player_text_format[3];
extern char net_guest_name_format[];

extern s32 net_rating_index(s32 mode);
extern void *func_0011D534(void *, s32, u32);
extern s32 func_00120048(char *dest, const char *format, ...);
extern s32 net_choose_team(s32 gameType, s32 teamsEnabled, s32 team, s32 slot);
extern s32 dme_net_object_create(s32 *, s32, s32, s32, s32, s32, s32, void *, char *, s32);
extern s32 dme_net_object_get(NetObject **, s32);
extern s32 dme_send_object_to(s32, s32);
extern s32 medius_get_session_key(char *);
extern s32 medius_send_account_info(u8 *request, void (*callback)(void *), void *context);
extern void player_name_apply(void *message);

/* net_create_game_settings: Seed the host's settings from local players, create a replicated
 * object or an offline copy, then request the account name. Return 0 on success or 1 for existing
 * settings or a creation error. */
s32 net_create_game_settings(void) {
    union {
        MpGameSettings game;
        CreateRequest request;
    } work;
    s32 objectId;
    NetObject *object;
    s32 ratingIndex;
    s32 slot;

    if (net_game_settings_00199C80 != 0) {
        return 1;
    }
    ratingIndex = net_rating_index(net_game_type[0]);
    func_0011D534(&work.game, 0, sizeof(work.game));
    work.game.playerCount = mp_network_state_00199C80.localCount;
    work.game.matchStart = -1;
    work.game.map = mp_network_state_00199C80.level;
    work.game.field17e = mp_network_state_00199C80.mapOption;
    work.game.gameType = net_game_type[0];
    work.game.rules = net_game_rules[0];
    work.game.option16 = net_create_option_16[0];
    *(CreateOptions *)work.game.options = *(CreateOptions *)&net_game_options;
    work.game.mapStart = -1;
    work.game.talking = 0;
    for (slot = 0; slot < 8; slot++) {
        if (slot < mp_network_state_00199C80.localCount) {
            if (slot == 0) {
                func_00120048(work.game.names[0], net_player_text_format, mp_network_state_00199C80.name);
                func_00120048(work.game.clanTags[0], net_player_text_format, mp_network_state_00199C80.clanTag);
                work.game.ratingA[0] = mp_network_state_00199C80.ratingA[ratingIndex];
                work.game.ratingB[0] = mp_network_state_00199C80.ratingB[ratingIndex];
                work.game.accounts[0] = mp_network_state_00199C80.account;
            } else {
                func_00120048(work.game.names[slot], net_guest_name_format, mp_network_state_00199C80.name, slot + 1);
                work.game.ratingA[slot] = mp_network_state_00199C80.ratingA[ratingIndex] > net_rating_settings.maxGuestRatingA ?
                    net_rating_settings.maxGuestRatingA : mp_network_state_00199C80.ratingA[ratingIndex];
                work.game.ratingB[slot] = net_rating_settings.guestRatingB;
                work.game.accounts[slot] = -1;
            }
            work.game.states[slot] = 0;
            work.game.clients[slot] = mp_network_state_00199C80.client;
            work.game.teams[slot] = net_choose_team(work.game.gameType, work.game.teamsEnabled != 0, mp_network_state_00199C80.team, slot);
            work.game.skins[slot] = mp_network_state_00199C80.skin;
            work.game.reservations[slot] = 3;
        } else {
            work.game.names[slot][0] = 0;
            work.game.clanTags[slot][0] = 0;
            work.game.states[slot] = 0;
            work.game.clients[slot] = -1;
            work.game.teams[slot] = -1;
            work.game.skins[slot] = -1;
            work.game.reservations[slot] = 0;
            work.game.accounts[slot] = -1;
            work.game.ratingA[slot] = -1.0f;
            work.game.ratingB[slot] = -1.0f;
        }
    }
    if (!mp_network_state_00199C80.offline) {
        if (dme_net_object_create(&objectId, 1, 4, 0, 0, 0, 0, &work.game, net_settings_type_name, net_settings_type[0])) {
            return 1;
        }
        if (dme_net_object_get(&object, objectId)) {
            return 1;
        }
        if (!object) {
            return 1;
        }
        net_game_settings_00199C80 = object->data;
        net_game_settings_00199C80->objectId = objectId;
    } else {
        net_game_settings_00199C80 = &net_local_game_settings_00199C80;
        *net_game_settings_00199C80 = work.game;
        net_game_settings_00199C80->objectId = -1;
    }
    mp_network_state_00199C80.playerCount = net_game_settings_00199C80->playerCount;
    /* Use a private slot for the host first when available. */
    if (mp_network_state_00199C80.privateSlots > 0) {
        mp_network_state_00199C80.privateSlots--;
    } else if (mp_network_state_00199C80.publicSlots > 0) {
        mp_network_state_00199C80.publicSlots--;
    }
    dme_send_object_to(-1, objectId);
    work.request.client = mp_network_state_00199C80.client;
    work.request.account = mp_network_state_00199C80.account;
    work.request.flag = 0;
    medius_get_session_key(work.request.key);
    medius_send_account_info((u8 *)&work.request, player_name_apply, 0);
    return 0;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl net_create_game_settings\n"
    ".ent net_create_game_settings\n"
    "net_create_game_settings:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0x240\n"
    "	lw $2, -0x6980($gp)\n"
    "	sd $16, 0x1E0($sp)\n"
    "	sd $17, 0x1E8($sp)\n"
    "	sd $18, 0x1F0($sp)\n"
    "	sd $19, 0x1F8($sp)\n"
    "	sd $20, 0x200($sp)\n"
    "	sd $21, 0x208($sp)\n"
    "	sd $22, 0x210($sp)\n"
    "	sd $23, 0x218($sp)\n"
    "	sd $fp, 0x220($sp)\n"
    "	sd $31, 0x228($sp)\n"
    "	bnez $2, .L00199FE0\n"
    "	swc1 $f20, 0x230($sp)\n"
    "	lui $4, %hi(net_game_type_short)\n"
    "	lw $4, %lo(net_game_type_short)($4)\n"
    "	lui $at, (0xBF800000 >> 16)\n"
    "	mtc1 $at, $f20\n"
    "	jal net_rating_index\n"
    "	daddu $17, $0, $0\n"
    "	daddu $16, $2, $0\n"
    "	addiu $4, $sp, 0x10\n"
    "	daddu $5, $0, $0\n"
    "	jal func_0011D534\n"
    "	addiu $6, $0, 0x1A4\n"
    "	addiu $2, $sp, 0x100\n"
    "	addiu $3, $sp, 0xF0\n"
    "	sw $2, 0x1D8($sp)\n"
    "	addiu $4, $sp, 0xE0\n"
    "	addiu $5, $sp, 0xD0\n"
    "	addiu $6, $sp, 0x110\n"
    "	sw $4, 0x1D0($sp)\n"
    "	lui $2, %hi(mp_network_state_00199C80)\n"
    "	sw $6, 0x1DC($sp)\n"
    "	addiu $2, $2, %lo(mp_network_state_00199C80)\n"
    "	sw $3, 0x1D4($sp)\n"
    "	daddu $18, $2, $0\n"
    "	sw $5, 0x1CC($sp)\n"
    "	sll $16, $16, 2\n"
    "	addiu $4, $gp, -0x6978\n"
    "	lui $9, %hi(net_game_type_short)\n"
    "	lw $9, %lo(net_game_type_short)($9)\n"
    "	lw $11, 0xC($2)\n"
    "	addiu $13, $0, -0x1\n"
    "	lhu $12, 0x14($2)\n"
    "	addiu $21, $sp, 0x10\n"
    "	lhu $10, 0x638($2)\n"
    "	addiu $fp, $sp, 0x120\n"
    "	addiu $2, $18, 0x88\n"
    "	lhu $14, 0x14($4)\n"
    "	addu $20, $16, $2\n"
    "	lui $8, %hi(net_game_rules_short)\n"
    "	lw $8, %lo(net_game_rules_short)($8)\n"
    "	addiu $2, $18, 0x98\n"
    "	lui $7, %hi(net_create_option_16)\n"
    "	lbu $7, %lo(net_create_option_16)($7)\n"
    "	addu $16, $16, $2\n"
    "	ld $6, -0x6978($gp)\n"
    "	sw $16, 0x1C8($sp)\n"
    "	addiu $23, $sp, 0x140\n"
    "	addiu $22, $sp, 0x160\n"
    "	ld $5, 0x8($4)\n"
    "	lw $3, 0x10($4)\n"
    "	sw $11, 0x188($sp)\n"
    "	sw $13, 0x184($sp)\n"
    "	sh $12, 0x18C($sp)\n"
    "	sh $10, 0x18E($sp)\n"
    "	sw $9, 0x190($sp)\n"
    "	sw $8, 0x194($sp)\n"
    "	sb $7, 0x1AF($sp)\n"
    "	sd $6, 0x198($sp)\n"
    "	sd $5, 0x1A0($sp)\n"
    "	sw $3, 0x1A8($sp)\n"
    "	sh $14, 0x1AC($sp)\n"
    "	sw $13, 0x180($sp)\n"
    "	sb $0, 0x1AE($sp)\n"
    "	lw $2, 0xC($18)\n"
    "	nop\n"
    ".L00199DB8:\n"
    "	slt $2, $17, $2\n"
    "	beqz $2, .L00199EE8\n"
    "	sll $2, $17, 4\n"
    "	bnez $17, .L00199E10\n"
    "	addiu $16, $17, 0x1\n"
    "	daddu $4, $21, $0\n"
    "	addiu $5, $gp, -0x6920\n"
    "	addiu $6, $18, 0x5E\n"
    "	jal func_00120048\n"
    "	addiu $19, $0, 0x1\n"
    "	addiu $4, $sp, 0x90\n"
    "	addiu $5, $gp, -0x6920\n"
    "	jal func_00120048\n"
    "	addiu $6, $18, 0x80\n"
    "	lw $7, 0x1C8($sp)\n"
    "	lwc1 $f0, 0x0($20)\n"
    "	lwc1 $f1, 0x0($7)\n"
    "	lw $2, 0x34($18)\n"
    "	swc1 $f0, 0x120($sp)\n"
    "	swc1 $f1, 0x140($sp)\n"
    "	b .L00199E80\n"
    "	sw $2, 0x160($sp)\n"
    ".L00199E10:\n"
    "	lui $8, %hi(net_guest_name_format)\n"
    "	sll $4, $17, 4\n"
    "	addiu $5, $8, %lo(net_guest_name_format)\n"
    "	addu $4, $21, $4\n"
    "	addiu $6, $18, 0x5E\n"
    "	daddu $7, $16, $0\n"
    "	jal func_00120048\n"
    "	daddu $19, $16, $0\n"
    "	lui $9, %hi(net_rating_settings_short)\n"
    "	lwc1 $f0, 0x0($20)\n"
    "	addiu $9, $9, %lo(net_rating_settings_short)\n"
    "	sll $2, $17, 2\n"
    "	lwc1 $f2, 0xE0($9)\n"
    "	addu $4, $fp, $2\n"
    "	c.lt.s $f2, $f0\n"
    "	nop\n"
    "	bc1f .L00199E5C\n"
    "	mov.s $f1, $f0\n"
    "	mov.s $f1, $f2\n"
    ".L00199E5C:\n"
    "	lui $3, %hi(net_rating_settings_short)\n"
    "	addiu $3, $3, %lo(net_rating_settings_short)\n"
    "	lwc1 $f0, 0xDC($3)\n"
    "	swc1 $f1, 0x0($4)\n"
    "	addu $3, $23, $2\n"
    "	addu $2, $22, $2\n"
    "	swc1 $f0, 0x0($3)\n"
    "	addiu $4, $0, -0x1\n"
    "	sw $4, 0x0($2)\n"
    ".L00199E80:\n"
    "	lw $5, 0x1D8($sp)\n"
    "	sll $16, $17, 1\n"
    "	lw $6, 0x1D4($sp)\n"
    "	daddu $7, $17, $0\n"
    "	lhu $4, 0x8($18)\n"
    "	addu $2, $5, $16\n"
    "	addu $3, $6, $16\n"
    "	sh $0, 0x0($2)\n"
    "	sh $4, 0x0($3)\n"
    "	lb $5, 0x1AD($sp)\n"
    "	lw $4, 0x190($sp)\n"
    "	lw $6, 0x18($18)\n"
    "	jal net_choose_team\n"
    "	sltu $5, $0, $5\n"
    "	lw $7, 0x1D0($sp)\n"
    "	lhu $4, 0x1C($18)\n"
    "	addu $3, $7, $16\n"
    "	sh $2, 0x0($3)\n"
    "	lw $8, 0x1CC($sp)\n"
    "	addu $2, $8, $16\n"
    "	sh $4, 0x0($2)\n"
    "	addiu $2, $0, 0x3\n"
    "	lw $9, 0x1DC($sp)\n"
    "	addu $16, $9, $16\n"
    "	b .L00199F64\n"
    "	sh $2, 0x0($16)\n"
    ".L00199EE8:\n"
    "	sll $3, $17, 3\n"
    "	addu $2, $21, $2\n"
    "	addu $5, $sp, $3\n"
    "	sb $0, 0x0($2)\n"
    "	sll $4, $17, 1\n"
    "	sb $0, 0x90($5)\n"
    "	addiu $6, $0, -0x1\n"
    "	addiu $19, $17, 0x1\n"
    "	lw $3, 0x1D8($sp)\n"
    "	addu $2, $3, $4\n"
    "	sh $0, 0x0($2)\n"
    "	lw $5, 0x1D4($sp)\n"
    "	addu $3, $5, $4\n"
    "	sh $6, 0x0($3)\n"
    "	addiu $5, $0, -0x1\n"
    "	lw $7, 0x1D0($sp)\n"
    "	addu $2, $7, $4\n"
    "	sh $6, 0x0($2)\n"
    "	sll $2, $17, 2\n"
    "	lw $8, 0x1CC($sp)\n"
    "	addu $3, $8, $4\n"
    "	sh $6, 0x0($3)\n"
    "	addu $3, $22, $2\n"
    "	lw $9, 0x1DC($sp)\n"
    "	addu $4, $9, $4\n"
    "	sh $0, 0x0($4)\n"
    "	addu $4, $fp, $2\n"
    "	sw $5, 0x0($3)\n"
    "	addu $2, $23, $2\n"
    "	swc1 $f20, 0x0($4)\n"
    "	swc1 $f20, 0x0($2)\n"
    ".L00199F64:\n"
    "	daddu $17, $19, $0\n"
    "	slti $2, $17, 0x8\n"
    "	bnel $2, $0, .L00199DB8\n"
    "	lw $2, 0xC($18)\n"
    "	lui $6, %hi(mp_network_state_00199C80)\n"
    "	addiu $2, $6, %lo(mp_network_state_00199C80)\n"
    "	lw $3, 0x170($2)\n"
    "	bnez $3, .L0019A00C\n"
    "	lui $2, %hi(net_local_game_settings_short)\n"
    "	lui $2, %hi(net_settings_type_name_short)\n"
    "	lui $3, %hi(net_settings_type_short)\n"
    "	lw $3, %lo(net_settings_type_short)($3)\n"
    "	addiu $2, $2, %lo(net_settings_type_name_short)\n"
    "	addiu $4, $sp, 0x1C0\n"
    "	sw $2, 0x0($sp)\n"
    "	addiu $5, $0, 0x1\n"
    "	sw $3, 0x8($sp)\n"
    "	addiu $6, $0, 0x4\n"
    "	daddu $7, $0, $0\n"
    "	daddu $8, $0, $0\n"
    "	daddu $9, $0, $0\n"
    "	daddu $10, $0, $0\n"
    "	jal dme_net_object_create\n"
    "	addiu $11, $sp, 0x10\n"
    "	bnez $2, .L0019A14C\n"
    "	addiu $2, $0, 0x1\n"
    "	lw $5, 0x1C0($sp)\n"
    "	jal dme_net_object_get\n"
    "	addiu $4, $sp, 0x1C4\n"
    "	beqz $2, .L00199FE8\n"
    "	lw $2, 0x1C4($sp)\n"
    ".L00199FE0:\n"
    "	b .L0019A14C\n"
    "	addiu $2, $0, 0x1\n"
    ".L00199FE8:\n"
    "	nop\n"
    "	nop\n"
    "	.word 0x1040FFFB\n" /* beqz $2, .L00199FE0 -- raw so ee-as can't pad the short loop */
    "	addiu $16, $sp, 0x25\n"
    "	lw $3, 0x1C($2)\n"
    "	lw $2, 0x1C0($sp)\n"
    "	lui $17, (0x1A0000 >> 16)\n"
    "	b .L0019A0CC\n"
    "	sw $3, -0x6980($gp)\n"
    ".L0019A00C:\n"
    "	daddu $4, $21, $0\n"
    "	addiu $2, $2, %lo(net_local_game_settings_short)\n"
    "	daddu $5, $2, $0\n"
    "	andi $3, $5, 0x7\n"
    "	beqz $3, .L0019A084\n"
    "	sw $2, -0x6980($gp)\n"
    "	addiu $2, $sp, 0x1B0\n"
    "	addiu $16, $sp, 0x25\n"
    "	lui $17, (0x1A0000 >> 16)\n"
    ".L0019A030:\n"
    "	ldl $7, 0x7($4)\n"
    "	ldr $7, 0x0($4)\n"
    "	ldl $8, 0xF($4)\n"
    "	ldr $8, 0x8($4)\n"
    "	ldl $9, 0x17($4)\n"
    "	ldr $9, 0x10($4)\n"
    "	ldl $3, 0x1F($4)\n"
    "	ldr $3, 0x18($4)\n"
    "	sdl $7, 0x7($5)\n"
    "	sdr $7, 0x0($5)\n"
    "	sdl $8, 0xF($5)\n"
    "	sdr $8, 0x8($5)\n"
    "	sdl $9, 0x17($5)\n"
    "	sdr $9, 0x10($5)\n"
    "	sdl $3, 0x1F($5)\n"
    "	sdr $3, 0x18($5)\n"
    "	addiu $4, $4, 0x20\n"
    "	bne $4, $2, .L0019A030\n"
    "	addiu $5, $5, 0x20\n"
    "	b .L0019A0C0\n"
    "	lw $3, -0x6980($gp)\n"
    ".L0019A084:\n"
    "	addiu $2, $sp, 0x1B0\n"
    "	addiu $16, $sp, 0x25\n"
    "	lui $17, %hi(player_name_apply)\n"
    ".L0019A090:\n"
    "	ld $6, 0x0($4)\n"
    "	ld $7, 0x8($4)\n"
    "	ld $8, 0x10($4)\n"
    "	ld $9, 0x18($4)\n"
    "	sd $6, 0x0($5)\n"
    "	sd $7, 0x8($5)\n"
    "	sd $8, 0x10($5)\n"
    "	sd $9, 0x18($5)\n"
    "	addiu $4, $4, 0x20\n"
    "	.word 0x1482FFF6\n" /* bne $4, $2, .L0019A090 -- raw so ee-as can't pad the short loop */
    "	addiu $5, $5, 0x20\n"
    "	lw $3, -0x6980($gp)\n"
    ".L0019A0C0:\n"
    "	addiu $2, $0, -0x1\n"
    "	lw $6, 0x0($4)\n"
    "	sw $6, 0x0($5)\n"
    ".L0019A0CC:\n"
    "	sw $2, 0x1A0($3)\n"
    "	lw $3, -0x6980($gp)\n"
    "	lui $2, %hi(mp_network_state_00199C80)\n"
    "	addiu $5, $2, %lo(mp_network_state_00199C80)\n"
    "	lw $2, 0x178($3)\n"
    "	lw $4, 0x13C($5)\n"
    "	blez $4, .L0019A0F8\n"
    "	sw $2, 0x130($5)\n"
    "	addiu $2, $4, -0x1\n"
    "	b .L0019A108\n"
    "	sw $2, 0x13C($5)\n"
    ".L0019A0F8:\n"
    "	lw $2, 0x138($5)\n"
    "	blez $2, .L0019A108\n"
    "	addiu $2, $2, -0x1\n"
    "	sw $2, 0x138($5)\n"
    ".L0019A108:\n"
    "	lw $5, 0x1C0($sp)\n"
    "	jal dme_send_object_to\n"
    "	addiu $4, $0, -0x1\n"
    "	lui $3, %hi(mp_network_state_00199C80)\n"
    "	daddu $4, $16, $0\n"
    "	addiu $2, $3, %lo(mp_network_state_00199C80)\n"
    "	lbu $3, 0x8($2)\n"
    "	lw $5, 0x34($2)\n"
    "	sb $3, 0x10($sp)\n"
    "	sw $5, 0x38($sp)\n"
    "	jal medius_get_session_key\n"
    "	sb $0, 0x11($sp)\n"
    "	addiu $5, $17, %lo(player_name_apply)\n"
    "	addiu $4, $sp, 0x10\n"
    "	jal medius_send_account_info\n"
    "	daddu $6, $0, $0\n"
    "	daddu $2, $0, $0\n"
    ".L0019A14C:\n"
    "	ld $16, 0x1E0($sp)\n"
    "	ld $17, 0x1E8($sp)\n"
    "	ld $18, 0x1F0($sp)\n"
    "	ld $19, 0x1F8($sp)\n"
    "	ld $20, 0x200($sp)\n"
    "	ld $21, 0x208($sp)\n"
    "	ld $22, 0x210($sp)\n"
    "	ld $23, 0x218($sp)\n"
    "	ld $fp, 0x220($sp)\n"
    "	ld $31, 0x228($sp)\n"
    "	lwc1 $f20, 0x230($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0x240\n"
    ".set at\n"
    ".set reorder\n"
    ".end net_create_game_settings\n"
);
#endif
/* localdecomp:end net_create_game_settings */
