#include "structs/mp_net.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 net_register_objects(void);
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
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
    s32 playerWord478;
    s32 replicatedWordA;
    s32 replicatedWordB;
    s32 slot;
    s32 invertY[3];
    s32 invertX[3];
    s32 cameraSpeed[3];
    u32 dirty;
    u16 replicatedShortA;
    u16 replicatedShortB;
    u16 replicatedShortC;
    u16 cameraMode;
    u8 pad88[8];
} PlayerData;

extern u32 net_player_field_masks[];
extern s32 net_player_type[] __attribute__((section(".sdata")));
extern s32 net_settings_type[] __attribute__((section(".sdata")));
extern const char net_player_type_name[];
extern const char net_settings_type_name[];

extern void net_reset_player_slots(void);
extern s32 dme_begin_object_type(void);
extern s32 dme_add_object_field(s32 *id, s32 offset, s32 size, s32 type, s32 count, FieldOptions *options);
extern s32 dme_finish_object_type(s32 *id, const char *name, s32 size);
extern s32 dme_set_object_callbacks(s32 type, void (*create)(s32, s32), void (*update)(s32, s32, s32),
                         void (*destroy)(s32, s32));
extern void net_player_on_create(s32 creator, s32 id);
extern void net_player_on_change(s32 creator, s32 id, s32 field);
extern void net_player_on_destroy(s32 creator, s32 id);
extern void game_settings_on_create(s32 creator, s32 id);
extern void game_settings_on_change(s32 creator, s32 id, s32 field);
extern void game_settings_on_destroy(s32 creator, s32 id);

extern s32 net_join_request_channel[] __attribute__((section(".sdata")));
extern s32 net_slot_update_channel[] __attribute__((section(".sdata")));
extern s32 net_join_reply_channel[] __attribute__((section(".sdata")));
extern s32 net_talking_channel[] __attribute__((section(".sdata")));

extern s32 net_handle_join_request(void *connection, s32 index, s32 client, void *payload);
extern s32 net_handle_slot_update(void *connection, s32 index, s32 client, void *payload);
extern s32 net_handle_join_reply(void *connection, s32 index, s32 client, void *payload);
extern s32 net_handle_talking(void *connection, s32 index, s32 client, void *payload);
extern s32 dme_register_app_handler(s32 *id, s32 (*receive)(void *connection, s32 index, s32 client, void *payload));

/* localdecomp:start net_register_objects */
/* net_register_objects: Register the replicated player and game settings fields, their lifecycle
 * callbacks and the four room message handlers. Build the player dirty masks. Return 0. */
s32 net_register_objects(void) {
    PlayerData player;
    FieldOptions spawnOptions;
    FieldOptions updateOptions;
    MpGameSettings game;
    s32 fieldId;

    fieldId = 0;
    /* Spawn transforms use the long interval. The remaining fields use 50 ms. */
    spawnOptions.interval = 30000;
    spawnOptions.policy = 2;
    spawnOptions.flags = 0;
    spawnOptions.reliability = 0x40;
    updateOptions.interval = 50;
    updateOptions.policy = 2;
    updateOptions.flags = 0;
    updateOptions.reliability = 0x50;

    net_reset_player_slots();
    dme_begin_object_type();
    dme_add_object_field(&fieldId, (u8 *)&player.position - (u8 *)&player, 16, 6, 4, &spawnOptions);
    net_player_field_masks[0] = 1u << fieldId;
    dme_add_object_field(&fieldId, (u8 *)&player.rotation - (u8 *)&player, 12, 13, 1, &spawnOptions);
    net_player_field_masks[1] = 1u << fieldId;
    dme_add_object_field(&fieldId, (u8 *)&player.created - (u8 *)&player, 4, 4, 1, &spawnOptions);
    net_player_field_masks[2] = 1u << fieldId;
    /* The mask table reserves bit 3 without an add-field call. */
    net_player_field_masks[3] = 1u << ++fieldId;
    dme_add_object_field(&fieldId, (u8 *)&player.account - (u8 *)&player, 4, 4, 1, &updateOptions);
    net_player_field_masks[4] = 1u << fieldId;
    dme_add_object_field(&fieldId, (u8 *)&player.uid - (u8 *)&player, 4, 5, 1, &updateOptions);
    net_player_field_masks[5] = 1u << fieldId;
    dme_add_object_field(&fieldId, (u8 *)&player.spawnKind - (u8 *)&player, 4, 4, 1, &updateOptions);
    net_player_field_masks[6] = 1u << fieldId;
    dme_add_object_field(&fieldId, (u8 *)&player.team - (u8 *)&player, 4, 4, 1, &updateOptions);
    net_player_field_masks[7] = 1u << fieldId;
    dme_add_object_field(&fieldId, (u8 *)&player.maxHealth - (u8 *)&player, 4, 6, 1, &updateOptions);
    net_player_field_masks[8] = 1u << fieldId;
    dme_add_object_field(&fieldId, (u8 *)&player.playerWord478 - (u8 *)&player, 4, 4, 1, &updateOptions);
    net_player_field_masks[9] = 1u << fieldId;
    dme_add_object_field(&fieldId, (u8 *)&player.replicatedWordA - (u8 *)&player, 4, 4, 1, &updateOptions);
    net_player_field_masks[10] = 1u << fieldId;
    dme_add_object_field(&fieldId, (u8 *)&player.replicatedShortA - (u8 *)&player, 2, 3, 1, &updateOptions);
    net_player_field_masks[11] = 1u << fieldId;
    dme_add_object_field(&fieldId, (u8 *)&player.replicatedShortB - (u8 *)&player, 2, 3, 1, &updateOptions);
    net_player_field_masks[12] = 1u << fieldId;
    dme_add_object_field(&fieldId, (u8 *)&player.replicatedShortC - (u8 *)&player, 2, 3, 1, &updateOptions);
    net_player_field_masks[13] = 1u << fieldId;
    dme_add_object_field(&fieldId, (u8 *)&player.replicatedWordB - (u8 *)&player, 4, 4, 1, &updateOptions);
    net_player_field_masks[14] = 1u << fieldId;
    dme_add_object_field(&fieldId, (u8 *)&player.slot - (u8 *)&player, 4, 4, 1, &updateOptions);
    net_player_field_masks[15] = 1u << fieldId;
    dme_add_object_field(&fieldId, (u8 *)&player.invertY - (u8 *)&player, 4, 4, 3, &updateOptions);
    net_player_field_masks[16] = 1u << fieldId;
    dme_add_object_field(&fieldId, (u8 *)&player.invertX - (u8 *)&player, 4, 4, 3, &updateOptions);
    net_player_field_masks[17] = 1u << fieldId;
    dme_add_object_field(&fieldId, (u8 *)&player.cameraSpeed - (u8 *)&player, 4, 4, 3, &updateOptions);
    net_player_field_masks[18] = 1u << fieldId;
    dme_add_object_field(&fieldId, (u8 *)&player.cameraMode - (u8 *)&player, 2, 3, 1, &updateOptions);
    net_player_field_masks[19] = 1u << fieldId;

    dme_finish_object_type(net_player_type, net_player_type_name, sizeof(player));
    dme_set_object_callbacks(net_player_type[0], net_player_on_create, net_player_on_change, net_player_on_destroy);

    fieldId = 0;
    dme_begin_object_type();
    dme_add_object_field(&fieldId, (u8 *)&game.names - (u8 *)&game, 16, 0, 8, &updateOptions);
    dme_add_object_field(&fieldId, (u8 *)&game.clanTags - (u8 *)&game, 8, 0, 8, &updateOptions);
    dme_add_object_field(&fieldId, (u8 *)&game.skins - (u8 *)&game, 2, 2, 8, &updateOptions);
    dme_add_object_field(&fieldId, (u8 *)&game.teams - (u8 *)&game, 2, 2, 8, &updateOptions);
    dme_add_object_field(&fieldId, (u8 *)&game.clients - (u8 *)&game, 2, 2, 8, &updateOptions);
    dme_add_object_field(&fieldId, (u8 *)&game.states - (u8 *)&game, 2, 2, 8, &updateOptions);
    dme_add_object_field(&fieldId, (u8 *)&game.playerCount - (u8 *)&game, 4, 4, 1, &updateOptions);
    dme_add_object_field(&fieldId, (u8 *)&game.mapStart - (u8 *)&game, 4, 4, 1, &updateOptions);
    dme_add_object_field(&fieldId, (u8 *)&game.matchStart - (u8 *)&game, 4, 4, 1, &updateOptions);
    dme_add_object_field(&fieldId, (u8 *)&game.map - (u8 *)&game, 2, 2, 1, &updateOptions);
    dme_add_object_field(&fieldId, (u8 *)&game.field17e - (u8 *)&game, 2, 2, 1, &updateOptions);
    dme_add_object_field(&fieldId, (u8 *)&game.gameType - (u8 *)&game, 4, 4, 1, &updateOptions);
    dme_add_object_field(&fieldId, (u8 *)&game.rules - (u8 *)&game, 4, 4, 1, &updateOptions);
    dme_add_object_field(&fieldId, (u8 *)&game.options - (u8 *)&game, 1, 0, 22, &updateOptions);
    dme_add_object_field(&fieldId, (u8 *)&game.talking - (u8 *)&game, 1, 1, 1, &updateOptions);
    dme_add_object_field(&fieldId, (u8 *)&game.option16 - (u8 *)&game, 1, 0, 1, &updateOptions);
    dme_add_object_field(&fieldId, (u8 *)&game.accounts - (u8 *)&game, 4, 4, 8, &updateOptions);
    dme_add_object_field(&fieldId, (u8 *)&game.ratingA - (u8 *)&game, 4, 6, 8, &updateOptions);
    dme_add_object_field(&fieldId, (u8 *)&game.ratingB - (u8 *)&game, 4, 6, 8, &updateOptions);

    dme_finish_object_type(net_settings_type, net_settings_type_name, sizeof(game));
    dme_set_object_callbacks(net_settings_type[0], game_settings_on_create, game_settings_on_change, game_settings_on_destroy);

    /* Room join, slot update, join answer and talking state, in that order. */
    dme_register_app_handler(net_join_request_channel, net_handle_join_request);
    dme_register_app_handler(net_slot_update_channel, net_handle_slot_update);
    dme_register_app_handler(net_join_reply_channel, net_handle_join_reply);
    dme_register_app_handler(net_talking_channel, net_handle_talking);
    return 0;
}
/* localdecomp:end net_register_objects */
